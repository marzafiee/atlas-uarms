#include "MySqlSemesterRepository.h"

#include "../db/SqlHelpers.h"

namespace uarms {
namespace data {

namespace {

// DATE_FORMAT gives the dates as "YYYY-MM-DD" text.
const char* const kSelect = "SELECT semester_id, name, "
                            "DATE_FORMAT(start_date, '%Y-%m-%d') AS start_date, "
                            "DATE_FORMAT(end_date, '%Y-%m-%d') AS end_date, "
                            "is_current, is_active FROM semesters ";

} // namespace

Semester MySqlSemesterRepository::mapRow(sql::ResultSet& row) const {
    return Semester(getInt(row, "semester_id"), getString(row, "name"),
                    getString(row, "start_date"), getString(row, "end_date"),
                    getBool(row, "is_current"), getBool(row, "is_active"));
}

std::optional<Semester> MySqlSemesterRepository::findOne(const std::string& where,
                                                         const std::string& value) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + where);
        statement->setString(1, value);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the semester");
    }
}

std::optional<Semester> MySqlSemesterRepository::findById(int semesterId) {
    return findOne("WHERE semester_id = ?", std::to_string(semesterId));
}

std::optional<Semester> MySqlSemesterRepository::findByName(const std::string& name) {
    return findOne("WHERE name = ?", name);
}

std::optional<Semester> MySqlSemesterRepository::findCurrent() {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "WHERE is_current = TRUE");
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the current semester");
    }
}

std::vector<Semester> MySqlSemesterRepository::findAll(bool activeOnly) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) + (activeOnly ? "WHERE is_active = TRUE " : "") +
                             "ORDER BY start_date DESC");
        std::vector<Semester> semesters;
        auto rs = runQuery(*statement);
        while (rs->next()) {
            semesters.push_back(mapRow(*rs));
        }
        return semesters;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Listing semesters");
    }
}

int MySqlSemesterRepository::add(Semester& semester) {
    try {
        auto insert = prepare(db_, "INSERT INTO semesters (name, start_date, end_date, "
                                   "is_current, is_active) VALUES (?, ?, ?, ?, ?)");
        insert->setString(1, semester.name());
        insert->setString(2, semester.startDate());
        insert->setString(3, semester.endDate());
        insert->setBoolean(4, semester.isCurrent());
        insert->setBoolean(5, semester.isActive());
        insert->executeUpdate();
        semester.setSemesterId(lastInsertId(db_));
        return semester.semesterId();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the semester");
    }
}

// is_current is left out on purpose: only setCurrent() changes it, so the
// "only one current semester" rule is kept in one place.
void MySqlSemesterRepository::update(const Semester& semester) {
    try {
        auto update = prepare(db_, "UPDATE semesters SET name = ?, start_date = ?, "
                                   "end_date = ?, is_active = ? WHERE semester_id = ?");
        update->setString(1, semester.name());
        update->setString(2, semester.startDate());
        update->setString(3, semester.endDate());
        update->setBoolean(4, semester.isActive());
        update->setInt(5, semester.semesterId());
        update->executeUpdate();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Updating the semester");
    }
}

void MySqlSemesterRepository::setCurrent(int semesterId) {
    try {
        sql::Connection& connection = db_.connect();
        Transaction transaction(db_);
        // Clear the old one first: MySQL allows only one current semester
        // (uq_semesters_one_current), so setting the new one first would fail.
        auto clear =
            prepare(connection, "UPDATE semesters SET is_current = FALSE WHERE is_current = TRUE");
        clear->executeUpdate();
        if (semesterId > 0) {
            auto set =
                prepare(connection, "UPDATE semesters SET is_current = TRUE WHERE semester_id = ?");
            set->setInt(1, semesterId);
            set->executeUpdate();
        }
        transaction.commit();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Changing the current semester");
    }
}

} // namespace data
} // namespace uarms
