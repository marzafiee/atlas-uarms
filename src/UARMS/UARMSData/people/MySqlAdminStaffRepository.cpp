#include "MySqlAdminStaffRepository.h"

#include "../db/SqlHelpers.h"
#include "PersonRows.h"
#include "common/Exceptions.h"

#include <iomanip>
#include <sstream>

namespace uarms {
namespace data {

namespace {

std::string selectAdminStaff() {
    return std::string("SELECT ") + kPersonColumns +
           ", a.staff_number, a.job_title, a.unit, "
           "DATE_FORMAT(a.hire_date, '%Y-%m-%d') AS hire_date, a.office "
           "FROM admin_staff a JOIN persons p ON p.person_id = a.person_id ";
}

// counter 2 -> "ADM0002"
std::string makeStaffNumber(int counter) {
    if (counter > 9999) {
        throw DatabaseError("The ADM counter passed 9999.");
    }
    std::ostringstream text;
    text << "ADM" << std::setw(4) << std::setfill('0') << counter;
    return text.str();
}

} // namespace

AdminStaff MySqlAdminStaffRepository::mapRow(sql::ResultSet& row) const {
    AdminStaff staff;
    readPerson(row, staff);
    staff.setStaffNumber(getString(row, "staff_number"));
    staff.setJobTitle(getString(row, "job_title"));
    staff.setUnit(getString(row, "unit"));
    staff.setHireDate(getString(row, "hire_date"));
    staff.setOffice(getString(row, "office"));
    return staff;
}

std::optional<AdminStaff> MySqlAdminStaffRepository::findById(int personId) {
    try {
        auto statement =
            prepare(db_, selectAdminStaff() + "WHERE a.person_id = ?");
        statement->setInt(1, personId);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the admin staff member");
    }
}

std::optional<AdminStaff>
MySqlAdminStaffRepository::findByStaffNumber(const std::string& staffNumber) {
    try {
        auto statement =
            prepare(db_, selectAdminStaff() + "WHERE a.staff_number = ?");
        statement->setString(1, staffNumber);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the admin staff member");
    }
}

std::vector<AdminStaff>
MySqlAdminStaffRepository::search(const std::string& text, int limit,
                                  int offset) {
    try {
        auto statement = prepare(
            db_, selectAdminStaff() +
                     "WHERE p.first_name LIKE ? OR p.last_name LIKE ? "
                     "OR p.preferred_name LIKE ? OR p.username LIKE ? "
                     "OR a.staff_number LIKE ? "
                     "ORDER BY p.last_name, p.first_name LIMIT ? OFFSET ?");
        std::string pattern = likePattern(text);
        for (unsigned int i = 1; i <= 5; ++i) {
            statement->setString(i, pattern);
        }
        statement->setInt(6, limit);
        statement->setInt(7, offset);

        std::vector<AdminStaff> result;
        auto rs = runQuery(*statement);
        while (rs->next()) {
            result.push_back(mapRow(*rs));
        }
        return result;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Searching admin staff");
    }
}

int MySqlAdminStaffRepository::add(AdminStaff& staff) {
    try {
        sql::Connection& connection = db_.connect();
        Transaction transaction(db_);

        std::string staffNumber =
            makeStaffNumber(takeNextNumber(connection, "ADM"));
        int personId = insertPerson(connection, staff);

        auto insert = prepare(
            connection, "INSERT INTO admin_staff (person_id, staff_number, "
                        "job_title, unit, hire_date, office) "
                        "VALUES (?, ?, ?, ?, ?, ?)");
        insert->setInt(1, personId);
        insert->setString(2, staffNumber);
        insert->setString(3, staff.jobTitle());
        insert->setString(4, staff.unit());
        setOptionalString(*insert, 5, staff.hireDate());
        setOptionalString(*insert, 6, staff.office());
        insert->executeUpdate();

        transaction.commit();
        staff.setStaffNumber(staffNumber);
        return personId;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the admin staff member");
    }
}

void MySqlAdminStaffRepository::update(const AdminStaff& staff) {
    try {
        sql::Connection& connection = db_.connect();
        Transaction transaction(db_);

        updatePerson(connection, staff);
        auto update = prepare(
            connection, "UPDATE admin_staff SET job_title = ?, unit = ?, "
                        "hire_date = ?, office = ? WHERE person_id = ?");
        update->setString(1, staff.jobTitle());
        update->setString(2, staff.unit());
        setOptionalString(*update, 3, staff.hireDate());
        setOptionalString(*update, 4, staff.office());
        update->setInt(5, staff.personId());
        update->executeUpdate();

        transaction.commit();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Updating the admin staff member");
    }
}

} // namespace data
} // namespace uarms
