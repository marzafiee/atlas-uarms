#include "MySqlStudentRepository.h"

#include "../db/SqlHelpers.h"
#include "PersonRows.h"
#include "common/Exceptions.h"

#include <iomanip>
#include <sstream>

namespace uarms {
namespace data {

namespace {

// DATE_FORMAT gives the date as "YYYY-MM-DD" text.
// admission_year + 0 turns the YEAR type into a plain number.
std::string selectStudents() {
    return std::string("SELECT ") + kPersonColumns +
           ", s.index_number, "
           "DATE_FORMAT(s.date_of_birth, '%Y-%m-%d') AS date_of_birth, "
           "s.gender, s.nationality, s.address, s.personal_email, "
           "s.guardian_name, s.guardian_phone, s.previous_school, "
           "s.entry_qualification, s.programme_id, "
           "s.admission_year + 0 AS admission_year, s.status "
           "FROM students s JOIN persons p ON p.person_id = s.person_id ";
}

// 4-digit counter + graduation year: counter 6, admitted 2026 -> 00062030
std::string makeIndexNumber(int counter, int graduationYear) {
    if (counter > 9999) {
        throw DatabaseError("The student counter passed 9999.");
    }
    std::ostringstream text;
    text << std::setw(4) << std::setfill('0') << counter << graduationYear;
    return text.str();
}

// Binds the students columns (everything except person_id and
// index_number) starting at parameter `first`. Used by add and update.
void bindStudentColumns(sql::PreparedStatement& s, unsigned int first,
                        const Student& student) {
    s.setString(first, student.dateOfBirth());
    s.setString(first + 1, toString(student.gender()));
    s.setString(first + 2, student.nationality());
    setOptionalString(s, first + 3, student.address());
    setOptionalString(s, first + 4, student.personalEmail());
    setOptionalString(s, first + 5, student.guardianName());
    setOptionalString(s, first + 6, student.guardianPhone());
    setOptionalString(s, first + 7, student.previousSchool());
    setOptionalString(s, first + 8, student.entryQualification());
    setOptionalInt(s, first + 9, student.programmeId());
    s.setInt(first + 10, student.admissionYear());
    s.setString(first + 11, toString(student.status()));
}

} // namespace

Student MySqlStudentRepository::mapRow(sql::ResultSet& row) const {
    Student student;
    readPerson(row, student);
    student.setIndexNumber(getString(row, "index_number"));
    student.setDateOfBirth(getString(row, "date_of_birth"));
    student.setGender(genderFromString(getString(row, "gender")));
    student.setNationality(getString(row, "nationality"));
    student.setAddress(getString(row, "address"));
    student.setPersonalEmail(getString(row, "personal_email"));
    student.setGuardianName(getString(row, "guardian_name"));
    student.setGuardianPhone(getString(row, "guardian_phone"));
    student.setPreviousSchool(getString(row, "previous_school"));
    student.setEntryQualification(getString(row, "entry_qualification"));
    student.setProgrammeId(getInt(row, "programme_id"));
    student.setAdmissionYear(getInt(row, "admission_year"));
    student.setStatus(studentStatusFromString(getString(row, "status")));
    return student;
}

std::optional<Student>
MySqlStudentRepository::findOne(const std::string& where,
                                const std::string& value) {
    try {
        auto statement = prepare(db_, selectStudents() + where);
        statement->setString(1, value);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the student");
    }
}

std::optional<Student> MySqlStudentRepository::findById(int personId) {
    return findOne("WHERE s.person_id = ?", std::to_string(personId));
}

std::optional<Student>
MySqlStudentRepository::findByIndexNumber(const std::string& indexNumber) {
    return findOne("WHERE s.index_number = ?", indexNumber);
}

std::vector<Student> MySqlStudentRepository::search(const std::string& text,
                                                    int limit, int offset) {
    try {
        auto statement = prepare(
            db_, selectStudents() +
                     "WHERE p.first_name LIKE ? OR p.last_name LIKE ? "
                     "OR p.preferred_name LIKE ? OR p.username LIKE ? "
                     "OR s.index_number LIKE ? "
                     "ORDER BY p.last_name, p.first_name LIMIT ? OFFSET ?");
        std::string pattern = likePattern(text);
        for (unsigned int i = 1; i <= 5; ++i) {
            statement->setString(i, pattern);
        }
        statement->setInt(6, limit);
        statement->setInt(7, offset);

        std::vector<Student> students;
        auto rs = runQuery(*statement);
        while (rs->next()) {
            students.push_back(mapRow(*rs));
        }
        return students;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Searching students");
    }
}

int MySqlStudentRepository::add(Student& student) {
    try {
        sql::Connection& connection = db_.connect();
        Transaction transaction(db_);

        int counter = takeNextNumber(connection, "STUDENT");
        std::string index =
            makeIndexNumber(counter, student.graduationYear());
        int personId = insertPerson(connection, student);

        auto insert = prepare(
            connection,
            "INSERT INTO students (person_id, index_number, date_of_birth, "
            "gender, nationality, address, personal_email, guardian_name, "
            "guardian_phone, previous_school, entry_qualification, "
            "programme_id, admission_year, status) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");
        insert->setInt(1, personId);
        insert->setString(2, index);
        bindStudentColumns(*insert, 3, student);
        insert->executeUpdate();

        transaction.commit();
        student.setIndexNumber(index);
        return personId;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the student");
    }
}

void MySqlStudentRepository::update(const Student& student) {
    try {
        sql::Connection& connection = db_.connect();
        Transaction transaction(db_);

        updatePerson(connection, student);

        auto update = prepare(
            connection,
            "UPDATE students SET date_of_birth = ?, gender = ?, "
            "nationality = ?, address = ?, personal_email = ?, "
            "guardian_name = ?, guardian_phone = ?, previous_school = ?, "
            "entry_qualification = ?, programme_id = ?, admission_year = ?, "
            "status = ? WHERE person_id = ?");
        bindStudentColumns(*update, 1, student);
        update->setInt(13, student.personId());
        update->executeUpdate();

        transaction.commit();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Updating the student");
    }
}

} // namespace data
} // namespace uarms
