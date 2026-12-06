#include "MySqlFacultyRepository.h"

#include "../db/SqlHelpers.h"
#include "PersonRows.h"
#include "common/Exceptions.h"

#include <iomanip>
#include <sstream>

namespace uarms {
namespace data {

namespace {

std::string selectFaculty() {
    return std::string("SELECT ") + kPersonColumns +
           ", f.staff_number, f.title, f.academic_rank, f.department_id, "
           "f.specialization, f.office "
           "FROM faculty f JOIN persons p ON p.person_id = f.person_id ";
}

// counter 3 -> "FAC0003"
std::string makeStaffNumber(const std::string& prefix, int counter) {
    if (counter > 9999) {
        throw DatabaseError("The " + prefix + " counter passed 9999.");
    }
    std::ostringstream text;
    text << prefix << std::setw(4) << std::setfill('0') << counter;
    return text.str();
}

} // namespace

Faculty MySqlFacultyRepository::mapRow(sql::ResultSet& row) const {
    Faculty faculty;
    readPerson(row, faculty);
    faculty.setStaffNumber(getString(row, "staff_number"));
    faculty.setTitle(getString(row, "title"));
    faculty.setAcademicRank(getString(row, "academic_rank"));
    faculty.setDepartmentId(getInt(row, "department_id"));
    faculty.setSpecialization(getString(row, "specialization"));
    faculty.setOffice(getString(row, "office"));
    return faculty;
}

std::optional<Faculty> MySqlFacultyRepository::findById(int personId) {
    try {
        auto statement = prepare(db_, selectFaculty() + "WHERE f.person_id = ?");
        statement->setInt(1, personId);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the lecturer");
    }
}

std::optional<Faculty>
MySqlFacultyRepository::findByStaffNumber(const std::string& staffNumber) {
    try {
        auto statement =
            prepare(db_, selectFaculty() + "WHERE f.staff_number = ?");
        statement->setString(1, staffNumber);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the lecturer");
    }
}

std::vector<Faculty> MySqlFacultyRepository::search(const std::string& text,
                                                    int limit, int offset) {
    try {
        auto statement = prepare(
            db_, selectFaculty() +
                     "WHERE p.first_name LIKE ? OR p.last_name LIKE ? "
                     "OR p.preferred_name LIKE ? OR p.username LIKE ? "
                     "OR f.staff_number LIKE ? "
                     "ORDER BY p.last_name, p.first_name LIMIT ? OFFSET ?");
        std::string pattern = likePattern(text);
        for (unsigned int i = 1; i <= 5; ++i) {
            statement->setString(i, pattern);
        }
        statement->setInt(6, limit);
        statement->setInt(7, offset);

        std::vector<Faculty> result;
        auto rs = runQuery(*statement);
        while (rs->next()) {
            result.push_back(mapRow(*rs));
        }
        return result;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Searching lecturers");
    }
}

int MySqlFacultyRepository::add(Faculty& faculty) {
    try {
        sql::Connection& connection = db_.connect();
        Transaction transaction(db_);

        std::string staffNumber =
            makeStaffNumber("FAC", takeNextNumber(connection, "FAC"));
        int personId = insertPerson(connection, faculty);

        auto insert = prepare(
            connection,
            "INSERT INTO faculty (person_id, staff_number, title, "
            "academic_rank, department_id, specialization, office) "
            "VALUES (?, ?, ?, ?, ?, ?, ?)");
        insert->setInt(1, personId);
        insert->setString(2, staffNumber);
        setOptionalString(*insert, 3, faculty.title());
        insert->setString(4, faculty.academicRank());
        setOptionalInt(*insert, 5, faculty.departmentId());
        setOptionalString(*insert, 6, faculty.specialization());
        setOptionalString(*insert, 7, faculty.office());
        insert->executeUpdate();

        transaction.commit();
        faculty.setStaffNumber(staffNumber);
        return personId;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the lecturer");
    }
}

void MySqlFacultyRepository::update(const Faculty& faculty) {
    try {
        sql::Connection& connection = db_.connect();
        Transaction transaction(db_);

        updatePerson(connection, faculty);
        auto update = prepare(
            connection,
            "UPDATE faculty SET title = ?, academic_rank = ?, "
            "department_id = ?, specialization = ?, office = ? "
            "WHERE person_id = ?");
        setOptionalString(*update, 1, faculty.title());
        update->setString(2, faculty.academicRank());
        setOptionalInt(*update, 3, faculty.departmentId());
        setOptionalString(*update, 4, faculty.specialization());
        setOptionalString(*update, 5, faculty.office());
        update->setInt(6, faculty.personId());
        update->executeUpdate();

        transaction.commit();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Updating the lecturer");
    }
}

} // namespace data
} // namespace uarms
