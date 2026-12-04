#include "Username.h"

#include "../common/Exceptions.h"

#include <cctype>

namespace uarms {

namespace {

std::string lettersAndDigits(const std::string& text) {
    std::string result;
    for (char c : text) {
        unsigned char u = static_cast<unsigned char>(c);
        if (u < 128 && std::isalnum(u)) {
            result += static_cast<char>(std::tolower(u));
        }
    }
    return result;
}

} // namespace

std::string baseUsername(const std::string& preferredName,
                         const std::string& lastName) {
    std::string first = lettersAndDigits(preferredName);
    std::string last = lettersAndDigits(lastName);
    if (first.empty() || last.empty()) {
        throw ValidationError("Cannot make a username: the preferred name "
                              "and last name need English letters.");
    }
    // persons.username is VARCHAR(80); leave room for a number.
    std::string base = first + "." + last;
    if (base.size() > 70) {
        base = base.substr(0, 70);
    }
    return base;
}

std::string numberedUsername(const std::string& base, int number) {
    if (number <= 1) {
        return base;
    }
    return base + std::to_string(number);
}

} // namespace uarms
