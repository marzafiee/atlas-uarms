#include "MySqlCourseRepository.h"

#include "../db/SqlHelpers.h"

namespace uarms {
namespace data {

namespace {

const char* const kSelect =
    "SELECT course_id, code, title, credits, department_id, is_active FROM courses ";

// Binds code ... is_active (5 values) starting at parameter 1.
void bindColumns(sql::PreparedStatement& s, const Course& c) {
    s.setString(1, c.code());
    s.setString(2, c.title());
    s.setDouble(3, c.credits());
    s.setInt(4, c.departmentId());
    s.setBoolean(5, c.isActive());
}

} // namespace

Course MySqlCourseRepository::mapRow(sql::ResultSet& row) const {
    return Course(getInt(row, "course_id"), getString(row, "code"), getString(row, "title"),
                  static_cast<double>(row.getDouble("credits")), getInt(row, "department_id"),
                  getBool(row, "is_active"));
}

std::optional<Course> MySqlCourseRepository::findById(int courseId) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "WHERE course_id = ?");
        statement->setInt(1, courseId);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the course");
    }
}

std::optional<Course> MySqlCourseRepository::findByCode(const std::string& code) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "WHERE code = ?");
        statement->setString(1, code);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the course");
    }
}

std::vector<Course> MySqlCourseRepository::findAll(bool activeOnly) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) + (activeOnly ? "WHERE is_active = TRUE " : "") +
                             "ORDER BY code");
        std::vector<Course> courses;
        auto rs = runQuery(*statement);
        while (rs->next()) {
            courses.push_back(mapRow(*rs));
        }
        return courses;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Listing courses");
    }
}

std::vector<Course> MySqlCourseRepository::forDepartment(int departmentId) {
    try {
        auto statement =
            prepare(db_, std::string(kSelect) + "WHERE department_id = ? ORDER BY code");
        statement->setInt(1, departmentId);
        std::vector<Course> courses;
        auto rs = runQuery(*statement);
        while (rs->next()) {
            courses.push_back(mapRow(*rs));
        }
        return courses;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Listing courses");
    }
}

int MySqlCourseRepository::add(Course& course) {
    try {
        auto insert = prepare(db_, "INSERT INTO courses (code, title, credits, department_id, "
                                   "is_active) VALUES (?, ?, ?, ?, ?)");
        bindColumns(*insert, course);
        insert->executeUpdate();
        course.setCourseId(lastInsertId(db_));
        return course.courseId();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the course");
    }
}

void MySqlCourseRepository::update(const Course& course) {
    try {
        auto update = prepare(db_, "UPDATE courses SET code = ?, title = ?, credits = ?, "
                                   "department_id = ?, is_active = ? WHERE course_id = ?");
        bindColumns(*update, course);
        update->setInt(6, course.courseId());
        update->executeUpdate();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Updating the course");
    }
}

} // namespace data
} // namespace uarms
