#pragma once
// Small input checks shared by every module.
// Owner: Inez. Suzie and Favour can use these too.

#include <cstddef>
#include <string>

namespace uarms {
namespace validation {

// Removes spaces, tabs and newlines at both ends.
std::string trim(const std::string& text);

std::string toLower(const std::string& text);

// Throws ValidationError("<field> is required.") if text is empty after
// trimming, or if it is longer than maxLength.
void required(const std::string& text, const std::string& field,
              std::size_t maxLength);

// Empty is fine. Throws ValidationError if longer than maxLength.
void optional(const std::string& text, const std::string& field,
              std::size_t maxLength);

// "YYYY-MM-DD" and a real calendar day (knows leap years).
bool isDate(const std::string& text);

// Simple check: one @, something before it, a dot after it, no spaces.
bool isEmail(const std::string& text);

// Digits with an optional + at the start. Spaces and dashes allowed.
// Between 7 and 20 characters.
bool isPhone(const std::string& text);

// true if text is exactly `count` digits.
bool isDigits(const std::string& text, std::size_t count);

} // namespace validation
} // namespace uarms
