#pragma once
#include <string>

namespace uarms {

// Same values as enrollments.status in MySQL.
enum class EnrollmentStatus { Enrolled, Dropped };

// "ENROLLED" / "DROPPED", as stored in MySQL.
std::string toString(EnrollmentStatus status);
// Throws std::invalid_argument for any other text.
EnrollmentStatus enrollmentStatusFromString(const std::string& text);

// One student registered in one course offering. Dropping keeps the row
// and only changes the status, because we never delete rows.
// Table: enrollments (database/02_academics_schema.sql)
// Student "has" Enrollment [1 to *]        -> studentId_ (students.person_id)
// CourseOffering "has" Enrollment [1 to *] -> offeringId_
class Enrollment {
public:
    Enrollment() = default;
    Enrollment(int enrollmentId, int studentId, int offeringId,
               EnrollmentStatus status = EnrollmentStatus::Enrolled, std::string enrolledAt = "");

    int enrollmentId() const { return enrollmentId_; }
    int studentId() const { return studentId_; }
    int offeringId() const { return offeringId_; }
    EnrollmentStatus status() const { return status_; }
    const std::string& enrolledAt() const { return enrolledAt_; }

    void setEnrollmentId(int id) { enrollmentId_ = id; }
    void setStudentId(int id) { studentId_ = id; }
    void setOfferingId(int id) { offeringId_ = id; }
    void setStatus(EnrollmentStatus status) { status_ = status; }
    void setEnrolledAt(std::string when) { enrolledAt_ = std::move(when); }

    bool isEnrolled() const { return status_ == EnrollmentStatus::Enrolled; }
    // Throws std::logic_error if already dropped.
    void drop();
    // For a student who dropped and registers again (the row is reused,
    // because a student can only have one row per offering).
    // Throws std::logic_error if already enrolled.
    void reEnroll();

    // Throws std::invalid_argument if a field breaks a table rule.
    void validate() const;

private:
    int enrollmentId_ = 0; // 0 = not saved yet
    int studentId_ = 0;
    int offeringId_ = 0;
    EnrollmentStatus status_ = EnrollmentStatus::Enrolled;
    std::string enrolledAt_; // DATETIME "YYYY-MM-DD HH:MM:SS", set by MySQL on insert
};

} // namespace uarms
