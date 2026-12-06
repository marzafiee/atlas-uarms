#include "Course.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"

namespace uarms {

Course::Course(int courseId, std::string code, std::string title, double credits, int departmentId,
               bool isActive)
    : courseId_(courseId), code_(std::move(code)), title_(std::move(title)), credits_(credits),
      departmentId_(departmentId), isActive_(isActive) {}

void Course::validate() const {
    validation::required(code_, "Course code", 20);
    validation::required(title_, "Course title", 150);
    if (departmentId_ <= 0) {
        throw ValidationError("Course department is required.");
    }
    // DECIMAL(3,1): at most 99.9
    if (credits_ <= 0 || credits_ > 99.9) {
        throw ValidationError("Course credits must be above 0 (e.g. 1.0 or 0.5).");
    }
}

} // namespace uarms
