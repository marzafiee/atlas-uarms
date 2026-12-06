#include "Faculty.h"

#include "../common/Exceptions.h"
#include "../common/Validation.h"

namespace uarms {

void Faculty::validate() const {
    Person::validate();
    if (!staffNumber_.empty() &&
        (staffNumber_.size() != 7 || staffNumber_.compare(0, 3, "FAC") != 0 ||
         !validation::isDigits(staffNumber_.substr(3), 4))) {
        throw ValidationError("Staff number must look like FAC0001.");
    }
    validation::optional(title_, "Title", 20);
    validation::required(academicRank_, "Academic rank", 40);
    validation::optional(specialization_, "Specialization", 100);
    validation::optional(office_, "Office", 40);
    if (departmentId_ < 0) {
        throw ValidationError("Department id cannot be negative.");
    }
}

} // namespace uarms
