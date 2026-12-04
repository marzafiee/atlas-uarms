#include "RegistrationRules.h"
#include "../common/Exceptions.h"

namespace uarms {

RegistrationRules::RegistrationRules(ISemesterRepository& semesters, IOfferingRepository& offerings,
                                     IEnrollmentRepository& enrollments)
    : semesters_(semesters), offerings_(offerings), enrollments_(enrollments) {}

CourseOffering RegistrationRules::requireOpenOffering(int offeringId) {
    const std::optional<CourseOffering> offering = offerings_.findById(offeringId);
    if (!offering || !offering->isActive()) {
        throw NotFoundError("This course is not offered.");
    }
    const std::optional<Semester> current = semesters_.findCurrent();
    if (!current) {
        throw ValidationError("Registration is closed: there is no current semester.");
    }
    if (offering->semesterId() != current->semesterId()) {
        throw ValidationError("This course is not offered in the current semester (" +
                              current->name() + ").");
    }
    return *offering;
}

Enrollment RegistrationRules::registerStudent(int studentId, int offeringId) {
    if (studentId <= 0) {
        throw ValidationError("Student is required.");
    }
    const CourseOffering offering = requireOpenOffering(offeringId);

    std::optional<Enrollment> existing = enrollments_.find(studentId, offeringId);
    if (existing && existing->isEnrolled()) {
        throw ValidationError("Already registered for this course.");
    }
    if (offering.isFull(enrollments_.countFor(offeringId))) {
        throw ValidationError("This course is full.");
    }

    if (existing) {
        // Dropped earlier: reuse the row, because a student can only have
        // one row per offering (uq_enrollments_student_offering).
        existing->reEnroll();
        enrollments_.update(*existing);
        return *existing;
    }

    Enrollment enrollment(0, studentId, offeringId);
    enrollment.validate();
    enrollments_.add(enrollment);
    return enrollment;
}

Enrollment RegistrationRules::dropCourse(int studentId, int offeringId) {
    if (studentId <= 0) {
        throw ValidationError("Student is required.");
    }
    requireOpenOffering(offeringId);

    std::optional<Enrollment> existing = enrollments_.find(studentId, offeringId);
    if (!existing || !existing->isEnrolled()) {
        throw ValidationError("Not registered for this course.");
    }
    existing->drop();
    enrollments_.update(*existing);
    return *existing;
}

std::vector<Enrollment> RegistrationRules::classList(int offeringId) {
    return enrollments_.forOffering(offeringId);
}

} // namespace uarms
