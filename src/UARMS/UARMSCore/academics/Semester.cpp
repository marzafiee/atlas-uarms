#include "Semester.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"

namespace uarms {

Semester::Semester(int semesterId, std::string name, std::string startDate, std::string endDate,
                   bool isCurrent, bool isActive)
    : semesterId_(semesterId), name_(std::move(name)), startDate_(std::move(startDate)),
      endDate_(std::move(endDate)), isCurrent_(isCurrent), isActive_(isActive) {}

// "YYYY-MM-DD" text sorts the same way as the dates, so plain string
// comparison is enough.
bool Semester::contains(const std::string& date) const {
    return date >= startDate_ && date <= endDate_;
}

void Semester::validate() const {
    validation::required(name_, "Semester name", 40);
    if (!validation::isDate(startDate_)) {
        throw ValidationError("Semester start date must be a real date YYYY-MM-DD.");
    }
    if (!validation::isDate(endDate_)) {
        throw ValidationError("Semester end date must be a real date YYYY-MM-DD.");
    }
    if (endDate_ <= startDate_) {
        throw ValidationError("Semester end date must be after the start date.");
    }
}

} // namespace uarms
