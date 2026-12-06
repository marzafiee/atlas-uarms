#pragma once
// Reading DECIMAL columns for the records repositories. Owner: Favour.
// DECIMAL comes back as text ("25000.30") and is turned into a double.
// NULL comes back as 0, like Inez's getInt().

#include "../db/SqlHelpers.h"

#include <string>

namespace uarms {
namespace data {

inline double getDecimal(sql::ResultSet& row, const std::string& column) {
    const std::string text = getString(row, column);
    return text.empty() ? 0.0 : std::stod(text);
}

} // namespace data
} // namespace uarms
