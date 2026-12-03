#include "Course.h"
#include "AcademicsValidation.h"

namespace uarms {

Course::Course(int courseId, std::string code, std::string title, double credits, int departmentId,
               bool isActive)
    : courseId_(courseId), code_(std::move(code)), title_(std::move(title)), credits_(credits),
      departmentId_(departmentId), isActive_(isActive) {}

void Course::validate() const {
    academics_detail::requireText(code_, "Course code", 20);
    academics_detail::requireText(title_, "Course title", 150);
    academics_detail::requireId(departmentId_, "Course department");
    // DECIMAL(3,1): at most 99.9
    if (credits_ <= 0 || credits_ > 99.9) {
        throw std::invalid_argument("Course credits must be above 0");
    }
}

} // namespace uarms
