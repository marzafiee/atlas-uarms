#include "CourseOffering.h"
#include "AcademicsValidation.h"

namespace uarms {

CourseOffering::CourseOffering(int offeringId, int courseId, int semesterId, int capacity,
                               std::optional<int> lecturerId, bool isActive)
    : offeringId_(offeringId), courseId_(courseId), semesterId_(semesterId),
      lecturerId_(lecturerId), capacity_(capacity), isActive_(isActive) {}

void CourseOffering::assignLecturer(int lecturerId) {
    academics_detail::requireId(lecturerId, "Lecturer");
    lecturerId_ = lecturerId;
}

void CourseOffering::validate() const {
    academics_detail::requireId(courseId_, "Offering course");
    academics_detail::requireId(semesterId_, "Offering semester");
    if (lecturerId_) {
        academics_detail::requireId(*lecturerId_, "Lecturer");
    }
    if (capacity_ <= 0) {
        throw std::invalid_argument("Offering capacity must be above 0");
    }
}

} // namespace uarms
