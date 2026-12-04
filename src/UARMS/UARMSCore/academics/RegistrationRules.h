#pragma once
#include "IEnrollmentRepository.h"
#include "IOfferingRepository.h"
#include "ISemesterRepository.h"

#include <vector>

namespace uarms {

// The rules for registering for and dropping a course. They use only the
// repository interfaces, so they can be tested with fakes and do not know
// about MySQL or who is logged in. RegistrationService checks the session
// and the student, calls these, and writes the audit log.
//
// Errors: NotFoundError for an offering that does not exist, and
// ValidationError for a broken rule. Both messages can be shown to users.
//
// Note for MySqlEnrollmentRepository: the "not full" check and the insert
// should run in one transaction that locks the offering row
// (SELECT ... FOR UPDATE), so two students cannot take the last seat.
class RegistrationRules {
public:
    RegistrationRules(ISemesterRepository& semesters, IOfferingRepository& offerings,
                      IEnrollmentRepository& enrollments);

    // Registers a student (students.person_id) for an offering.
    // Checks: the offering exists and is active, it is in the current
    // semester, the student is not already registered, and it is not full.
    // A student who dropped earlier gets their old row back (ENROLLED).
    // Returns the saved enrollment.
    Enrollment registerStudent(int studentId, int offeringId);

    // Drops a course: the row stays, its status becomes DROPPED.
    // Checks: the student is registered and the offering is in the
    // current semester (past semesters cannot be changed).
    // Returns the saved enrollment.
    Enrollment dropCourse(int studentId, int offeringId);

    // Students registered in an offering (ENROLLED only).
    std::vector<Enrollment> classList(int offeringId);

private:
    // Returns the offering if it is active and in the current semester.
    CourseOffering requireOpenOffering(int offeringId);

    ISemesterRepository& semesters_;
    IOfferingRepository& offerings_;
    IEnrollmentRepository& enrollments_;
};

} // namespace uarms
