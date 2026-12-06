#include "Programme.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"

namespace uarms {

Programme::Programme(int programmeId, std::string code, std::string name, int departmentId,
                     int durationYears, double creditsRequired, bool isActive)
    : programmeId_(programmeId), code_(std::move(code)), name_(std::move(name)),
      departmentId_(departmentId), durationYears_(durationYears), creditsRequired_(creditsRequired),
      isActive_(isActive) {}

void Programme::validate() const {
    validation::required(code_, "Programme code", 20);
    validation::required(name_, "Programme name", 100);
    if (departmentId_ <= 0) {
        throw ValidationError("Programme department is required.");
    }
    if (durationYears_ < 1 || durationYears_ > 8) {
        throw ValidationError("Programme duration must be 1 to 8 years.");
    }
    // DECIMAL(4,1): at most 999.9
    if (creditsRequired_ <= 0 || creditsRequired_ > 999.9) {
        throw ValidationError("Programme credits required must be above 0.");
    }
}

} // namespace uarms
