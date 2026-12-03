#pragma once
#include <string>

namespace uarms {

// A course in the catalogue, e.g. CS313. One run of it in one semester
// is a CourseOffering.
// Table: courses (database/02_academics_schema.sql)
// Department "owns" Course [1 to *] -> departmentId_
class Course {
public:
    Course() = default;
    Course(int courseId, std::string code, std::string title, double credits, int departmentId,
           bool isActive = true);

    int courseId() const { return courseId_; }
    const std::string& code() const { return code_; }
    const std::string& title() const { return title_; }
    double credits() const { return credits_; }
    int departmentId() const { return departmentId_; }
    bool isActive() const { return isActive_; }

    void setCourseId(int id) { courseId_ = id; }
    void setCode(std::string code) { code_ = std::move(code); }
    void setTitle(std::string title) { title_ = std::move(title); }
    void setCredits(double credits) { credits_ = credits; }
    void setDepartmentId(int id) { departmentId_ = id; }
    void setActive(bool active) { isActive_ = active; }

    // Throws std::invalid_argument if a field breaks a table rule.
    void validate() const;

private:
    int courseId_ = 0;     // 0 = not saved yet
    std::string code_;     // VARCHAR(20), unique
    std::string title_;    // VARCHAR(150)
    double credits_ = 1.0; // Ashesi units, DECIMAL(3,1), > 0 (e.g. 1.0 or 0.5)
    int departmentId_ = 0;
    bool isActive_ = true;
};

} // namespace uarms
