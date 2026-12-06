#include "Grade.h"
#include "../common/Exceptions.h"
#include "Money.h"

#include <cmath>

namespace uarms {

bool Grade::isValidScore(double score) {
    return !std::isnan(score) && score >= 0.0 && score <= 100.0 &&
           money::hasAtMostTwoDecimals(score);
}

void Grade::validate() const {
    if (enrollmentId_ <= 0) {
        throw ValidationError("A grade needs a registration (enrollment).");
    }
    if (!isValidScore(score_)) {
        throw ValidationError("A score must be between 0 and 100, with at most 2 decimals.");
    }
    if (enteredBy_ <= 0) {
        throw ValidationError("A grade needs the lecturer who entered it.");
    }
}

} // namespace uarms
