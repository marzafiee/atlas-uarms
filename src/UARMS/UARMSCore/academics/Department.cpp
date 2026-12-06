#include "Department.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"

namespace uarms {

Department::Department(int departmentId, std::string code, std::string name, bool isActive)
    : departmentId_(departmentId), code_(std::move(code)), name_(std::move(name)),
      isActive_(isActive) {}

void Department::validate() const {
    validation::required(code_, "Department code", 20);
    validation::required(name_, "Department name", 100);
}

} // namespace uarms
