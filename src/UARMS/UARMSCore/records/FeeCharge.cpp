#include "FeeCharge.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"
#include "Money.h"

#include <cmath>

namespace uarms {

void validateAmount(double amount) {
    if (std::isnan(amount) || amount <= 0) {
        throw ValidationError("The amount must be more than 0.");
    }
    if (amount > FeeCharge::kMaxAmount) {
        throw ValidationError("The amount is too large.");
    }
    if (!money::hasAtMostTwoDecimals(amount)) {
        throw ValidationError("The amount can have at most 2 decimals (pesewas).");
    }
}

void FeeCharge::validate() const {
    if (studentId_ <= 0) {
        throw ValidationError("A charge needs a student.");
    }
    if (semesterId_ <= 0) {
        throw ValidationError("A charge needs a semester.");
    }
    validation::required(description_, "Description", 150);
    validateAmount(amount_);
}

} // namespace uarms
