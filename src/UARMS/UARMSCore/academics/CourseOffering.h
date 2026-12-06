#pragma once
#include <optional>

namespace uarms {

// One course running in one semester, e.g. CS313 in Fall 2026.
// Table: course_offerings (database/02_academics_schema.sql)
// Course "runs as" CourseOffering [1 to *]     -> courseId_
// Semester "schedules" CourseOffering [1 to *] -> semesterId_
// Faculty "teaches" CourseOffering [1 to *]    -> lecturerId_ (empty until assigned)
class CourseOffering {
public:
    CourseOffering() = default;
    CourseOffering(int offeringId, int courseId, int semesterId, int capacity,
                   std::optional<int> lecturerId = std::nullopt, bool isActive = true);

    int offeringId() const { return offeringId_; }
    int courseId() const { return courseId_; }
    int semesterId() const { return semesterId_; }
    const std::optional<int>& lecturerId() const { return lecturerId_; }
    int capacity() const { return capacity_; }
    bool isActive() const { return isActive_; }

    void setOfferingId(int id) { offeringId_ = id; }
    void setCourseId(int id) { courseId_ = id; }
    void setSemesterId(int id) { semesterId_ = id; }
    void setCapacity(int capacity) { capacity_ = capacity; }
    void setActive(bool active) { isActive_ = active; }

    bool hasLecturer() const { return lecturerId_.has_value(); }
    // lecturerId is a faculty person_id. Throws ValidationError if not above 0.
    void assignLecturer(int lecturerId);
    void removeLecturer() { lecturerId_.reset(); }
    // True if the lecturer with this person_id teaches this offering.
    bool isTaughtBy(int personId) const { return lecturerId_ == personId; }

    // enrolled comes from IEnrollmentRepository::countFor(offeringId).
    bool isFull(int enrolled) const { return enrolled >= capacity_; }
    int seatsLeft(int enrolled) const { return enrolled >= capacity_ ? 0 : capacity_ - enrolled; }

    // Throws ValidationError if a field breaks a table rule.
    void validate() const;

private:
    int offeringId_ = 0; // 0 = not saved yet
    int courseId_ = 0;
    int semesterId_ = 0;
    std::optional<int> lecturerId_; // faculty.person_id
    int capacity_ = 0;              // > 0
    bool isActive_ = true;
};

} // namespace uarms
