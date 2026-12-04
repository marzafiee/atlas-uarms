#pragma once
#include <optional>
#include <vector>
#include "CourseOffering.h"

namespace uarms {

// Reads and saves CourseOffering rows (table course_offerings). UARMSData implements it
// for MySQL; tests can use a fake. There is no remove(): rows are
// switched off, never deleted.
class IOfferingRepository {
public:
    virtual ~IOfferingRepository() = default;

    virtual std::optional<CourseOffering> findById(int offeringId) = 0;
    // There is at most one offering per course per semester.
    virtual std::optional<CourseOffering> find(int courseId, int semesterId) = 0;
    virtual std::vector<CourseOffering> forSemester(int semesterId) = 0;
    // Offerings a lecturer teaches (faculty see only these).
    virtual std::vector<CourseOffering> forLecturer(int lecturerId, int semesterId) = 0;
    // Saves a new row and fills in its id (offering_id). Returns the id.
    virtual int add(CourseOffering& offering) = 0;
    virtual void update(const CourseOffering& offering) = 0;
};

} // namespace uarms
