#include "RegistrationRules.h"
#include "AcademicsValidation.h"

namespace uarms {

RegistrationRules::RegistrationRules(ISemesterRepository& semesters, IOfferingRepository& offerings,
                                     IEnrollmentRepository& enrollments)
    : semesters_(semesters), offerings_(offerings), enrollments_(enrollments) {}

CourseOffering RegistrationRules::requireOpenOffering(int offeringId) {
    const std::optional<CourseOffering> offering = offerings_.findById(offeringId);
    if (!offering || !offering->isActive()) {
        throw std::invalid_argument("This course offering does not exist");
    }
    const std::optional<Semester> current = semesters_.findCurrent();
    if (!current) {
        throw std::invalid_argument("Registration is closed: there is no current semester");
    }
    if (offering->semesterId() != current->semesterId()) {
        throw std::invalid_argument("This course is not offered in the current semester (" +
                                    current->name() + ")");
    }
    return *offering;
}

Enrollment RegistrationRules::registerStudent(int studentId, int offeringId) {
    academics_detail::requireId(studentId, "Student");
    const CourseOffering offering = requireOpenOffering(offeringId);

    std::optional<Enrollment> existing = enrollments_.find(studentId, offeringId);
    if (existing && existing->isEnrolled()) {
        throw std::invalid_argument("Already registered for this course");
    }
    if (offering.isFull(enrollments_.countFor(offeringId))) {
        throw std::invalid_argument("This course is full");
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
    enrollment.setEnrollmentId(enrollments_.add(enrollment));
    return enrollment;
}

Enrollment RegistrationRules::dropCourse(int studentId, int offeringId) {
    academics_detail::requireId(studentId, "Student");
    requireOpenOffering(offeringId);

    std::optional<Enrollment> existing = enrollments_.find(studentId, offeringId);
    if (!existing || !existing->isEnrolled()) {
        throw std::invalid_argument("Not registered for this course");
    }
    existing->drop();
    enrollments_.update(*existing);
    return *existing;
}

std::vector<Enrollment> RegistrationRules::classList(int offeringId) {
    return enrollments_.forOffering(offeringId);
}

} // namespace uarms
