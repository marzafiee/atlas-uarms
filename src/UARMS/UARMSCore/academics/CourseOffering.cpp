#include "CourseOffering.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"

namespace uarms {

CourseOffering::CourseOffering(int offeringId, int courseId, int semesterId, int capacity,
                               std::optional<int> lecturerId, bool isActive)
    : offeringId_(offeringId), courseId_(courseId), semesterId_(semesterId),
      lecturerId_(lecturerId), capacity_(capacity), isActive_(isActive) {}

void CourseOffering::assignLecturer(int lecturerId) {
    if (lecturerId <= 0) {
        throw ValidationError("Lecturer is required.");
    }
    lecturerId_ = lecturerId;
}

void CourseOffering::validate() const {
    if (courseId_ <= 0) {
        throw ValidationError("Offering course is required.");
    }
    if (semesterId_ <= 0) {
        throw ValidationError("Offering semester is required.");
    }
    if (lecturerId_ && *lecturerId_ <= 0) {
        throw ValidationError("Lecturer is required.");
    }
    if (capacity_ <= 0) {
        throw ValidationError("Offering capacity must be above 0.");
    }
}

} // namespace uarms
