#pragma once
#include <optional>
#include <vector>
#include "Enrollment.h"

namespace uarms {

// Reads and saves Enrollment rows (table enrollments). UARMSData implements it
// for MySQL; tests can use a fake. There is no remove(): rows are
// switched off, never deleted.
class IEnrollmentRepository {
public:
    virtual ~IEnrollmentRepository() = default;

    virtual std::optional<Enrollment> findById(int enrollmentId) = 0;
    // There is at most one row per student per offering (it may be DROPPED).
    virtual std::optional<Enrollment> find(int studentId, int offeringId) = 0;
    // All of a student's rows, ENROLLED and DROPPED.
    virtual std::vector<Enrollment> forStudent(int studentId) = 0;
    // ENROLLED rows only: the class list.
    virtual std::vector<Enrollment> forOffering(int offeringId) = 0;
    // Number of ENROLLED rows, for CourseOffering::isFull().
    virtual int countFor(int offeringId) = 0;
    // Saves a new row and fills in its id (enrollment_id). Returns the id.
    virtual int add(Enrollment& enrollment) = 0;
    // Used for drop() and reEnroll(): saves the new status.
    virtual void update(const Enrollment& enrollment) = 0;
};

} // namespace uarms
