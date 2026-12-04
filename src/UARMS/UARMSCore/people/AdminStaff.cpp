#include "AdminStaff.h"

#include "../common/Exceptions.h"
#include "../common/Validation.h"

namespace uarms {

void AdminStaff::validate() const {
    Person::validate();
    if (!staffNumber_.empty() &&
        (staffNumber_.size() != 7 || staffNumber_.compare(0, 3, "ADM") != 0 ||
         !validation::isDigits(staffNumber_.substr(3), 4))) {
        throw ValidationError("Staff number must look like ADM0001.");
    }
    validation::required(jobTitle_, "Job title", 80);
    validation::required(unit_, "Unit", 80);
    if (!hireDate_.empty() && !validation::isDate(hireDate_)) {
        throw ValidationError("Hire date must be a real date written as "
                              "YYYY-MM-DD.");
    }
    validation::optional(office_, "Office", 40);
}

} // namespace uarms
