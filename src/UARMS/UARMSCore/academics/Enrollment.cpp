#include "Enrollment.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"

namespace uarms {

std::string toString(EnrollmentStatus status) {
    return status == EnrollmentStatus::Enrolled ? "ENROLLED" : "DROPPED";
}

EnrollmentStatus enrollmentStatusFromString(const std::string& text) {
    if (text == "ENROLLED") {
        return EnrollmentStatus::Enrolled;
    }
    if (text == "DROPPED") {
        return EnrollmentStatus::Dropped;
    }
    throw ValidationError("Unknown enrollment status: " + text);
}

Enrollment::Enrollment(int enrollmentId, int studentId, int offeringId, EnrollmentStatus status,
                       std::string enrolledAt)
    : enrollmentId_(enrollmentId), studentId_(studentId), offeringId_(offeringId), status_(status),
      enrolledAt_(std::move(enrolledAt)) {}

void Enrollment::drop() {
    if (!isEnrolled()) {
        throw ValidationError("This course has already been dropped.");
    }
    status_ = EnrollmentStatus::Dropped;
}

void Enrollment::reEnroll() {
    if (isEnrolled()) {
        throw ValidationError("Already registered for this course.");
    }
    status_ = EnrollmentStatus::Enrolled;
}

void Enrollment::validate() const {
    if (studentId_ <= 0) {
        throw ValidationError("Enrollment student is required.");
    }
    if (offeringId_ <= 0) {
        throw ValidationError("Enrollment offering is required.");
    }
}

} // namespace uarms
