#include "MySqlOfferingRepository.h"

#include "../db/SqlHelpers.h"

namespace uarms {
namespace data {

namespace {

const char* const kSelect = "SELECT offering_id, course_id, semester_id, lecturer_id, capacity, "
                            "is_active FROM course_offerings ";

// Binds course_id ... is_active (5 values) starting at parameter 1.
// No lecturer yet = NULL.
void bindColumns(sql::PreparedStatement& s, const CourseOffering& o) {
    s.setInt(1, o.courseId());
    s.setInt(2, o.semesterId());
    setOptionalInt(s, 3, o.lecturerId().value_or(0));
    s.setInt(4, o.capacity());
    s.setBoolean(5, o.isActive());
}

} // namespace

CourseOffering MySqlOfferingRepository::mapRow(sql::ResultSet& row) const {
    std::optional<int> lecturer;
    if (!row.isNull("lecturer_id")) {
        lecturer = row.getInt("lecturer_id");
    }
    return CourseOffering(getInt(row, "offering_id"), getInt(row, "course_id"),
                          getInt(row, "semester_id"), getInt(row, "capacity"), lecturer,
                          getBool(row, "is_active"));
}

std::vector<CourseOffering> MySqlOfferingRepository::list(sql::PreparedStatement& statement) const {
    std::vector<CourseOffering> offerings;
    auto rs = runQuery(statement);
    while (rs->next()) {
        offerings.push_back(mapRow(*rs));
    }
    return offerings;
}

std::optional<CourseOffering> MySqlOfferingRepository::findById(int offeringId) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "WHERE offering_id = ?");
        statement->setInt(1, offeringId);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the course offering");
    }
}

std::optional<CourseOffering> MySqlOfferingRepository::find(int courseId, int semesterId) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) + "WHERE course_id = ? AND semester_id = ?");
        statement->setInt(1, courseId);
        statement->setInt(2, semesterId);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the course offering");
    }
}

std::vector<CourseOffering> MySqlOfferingRepository::forSemester(int semesterId) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "WHERE semester_id = ?");
        statement->setInt(1, semesterId);
        return list(*statement);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Listing course offerings");
    }
}

std::vector<CourseOffering> MySqlOfferingRepository::forLecturer(int lecturerId, int semesterId) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) + "WHERE lecturer_id = ? AND semester_id = ?");
        statement->setInt(1, lecturerId);
        statement->setInt(2, semesterId);
        return list(*statement);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Listing course offerings");
    }
}

int MySqlOfferingRepository::add(CourseOffering& offering) {
    try {
        auto insert = prepare(db_, "INSERT INTO course_offerings (course_id, semester_id, "
                                   "lecturer_id, capacity, is_active) VALUES (?, ?, ?, ?, ?)");
        bindColumns(*insert, offering);
        insert->executeUpdate();
        offering.setOfferingId(lastInsertId(db_));
        return offering.offeringId();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the course offering");
    }
}

void MySqlOfferingRepository::update(const CourseOffering& offering) {
    try {
        auto update = prepare(db_, "UPDATE course_offerings SET course_id = ?, semester_id = ?, "
                                   "lecturer_id = ?, capacity = ?, is_active = ? "
                                   "WHERE offering_id = ?");
        bindColumns(*update, offering);
        update->setInt(6, offering.offeringId());
        update->executeUpdate();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Updating the course offering");
    }
}

} // namespace data
} // namespace uarms
