#include "Department.h"
#include "AcademicsValidation.h"

namespace uarms {

Department::Department(int departmentId, std::string code, std::string name, bool isActive)
    : departmentId_(departmentId), code_(std::move(code)), name_(std::move(name)),
      isActive_(isActive) {}

void Department::validate() const {
    academics_detail::requireText(code_, "Department code", 20);
    academics_detail::requireText(name_, "Department name", 100);
}

} // namespace uarms
