#pragma once
#include <stdexcept>
#include <string>

// Small checks shared by the academics classes' validate() methods.
// They throw std::invalid_argument for now.
// TODO: switch to uarms::ValidationException once it exists in common/.
namespace uarms::academics_detail {

// The value must not be empty or only spaces, and must fit the column.
inline void requireText(const std::string& value, const char* field, std::size_t maxLength) {
    if (value.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument(std::string(field) + " is required");
    }
    if (value.size() > maxLength) {
        throw std::invalid_argument(std::string(field) + " must be at most " +
                                    std::to_string(maxLength) + " characters");
    }
}

// A foreign key id must point at a saved row.
inline void requireId(int id, const char* field) {
    if (id <= 0) {
        throw std::invalid_argument(std::string(field) + " is required");
    }
}

// Dates are kept as "YYYY-MM-DD" text, the same as MySQL DATE.
inline bool isIsoDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }
    for (std::size_t i = 0; i < date.size(); ++i) {
        if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) {
            return false;
        }
    }
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

} // namespace uarms::academics_detail
