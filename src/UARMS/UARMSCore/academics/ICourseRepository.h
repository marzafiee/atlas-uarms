#pragma once
#include <optional>
#include <string>
#include <vector>
#include "Course.h"

namespace uarms {

// Reads and saves Course rows (table courses). UARMSData implements it
// for MySQL; tests can use a fake. There is no remove(): rows are
// switched off, never deleted.
class ICourseRepository {
public:
    virtual ~ICourseRepository() = default;

    virtual std::optional<Course> findById(int courseId) = 0;
    virtual std::optional<Course> findByCode(const std::string& code) = 0;
    virtual std::vector<Course> findAll(bool activeOnly = true) = 0;
    virtual std::vector<Course> forDepartment(int departmentId) = 0;
    // Saves a new row and fills in its id (course_id). Returns the id.
    virtual int add(Course& course) = 0;
    virtual void update(const Course& course) = 0;
};

} // namespace uarms
