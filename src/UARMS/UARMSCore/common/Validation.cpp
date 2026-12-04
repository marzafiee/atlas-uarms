#include "Validation.h"

#include "Exceptions.h"

#include <cctype>

namespace uarms {
namespace validation {

namespace {

bool isSpace(char c) {
    return std::isspace(static_cast<unsigned char>(c)) != 0;
}

bool isDigit(char c) {
    return std::isdigit(static_cast<unsigned char>(c)) != 0;
}

int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30,
                               31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    if (month == 2 && leap) {
        return 29;
    }
    return days[month - 1];
}

} // namespace

std::string trim(const std::string& text) {
    std::size_t start = 0;
    while (start < text.size() && isSpace(text[start])) {
        ++start;
    }
    std::size_t end = text.size();
    while (end > start && isSpace(text[end - 1])) {
        --end;
    }
    return text.substr(start, end - start);
}

std::string toLower(const std::string& text) {
    std::string result = text;
    for (char& c : result) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return result;
}

std::string toUpper(const std::string& text) {
    std::string result = text;
    for (char& c : result) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return result;
}

void required(const std::string& text, const std::string& field,
              std::size_t maxLength) {
    if (trim(text).empty()) {
        throw ValidationError(field + " is required.");
    }
    optional(text, field, maxLength);
}

void optional(const std::string& text, const std::string& field,
              std::size_t maxLength) {
    if (text.size() > maxLength) {
        throw ValidationError(field + " is too long (max " +
                              std::to_string(maxLength) + " characters).");
    }
}

bool isDate(const std::string& text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (i != 4 && i != 7 && !isDigit(text[i])) {
            return false;
        }
    }
    int year = std::stoi(text.substr(0, 4));
    int month = std::stoi(text.substr(5, 2));
    int day = std::stoi(text.substr(8, 2));
    if (year < 1900 || month < 1 || month > 12 || day < 1) {
        return false;
    }
    return day <= daysInMonth(year, month);
}

bool isEmail(const std::string& text) {
    std::size_t at = text.find('@');
    if (at == std::string::npos || at == 0 ||
        text.find('@', at + 1) != std::string::npos) {
        return false;
    }
    for (char c : text) {
        if (isSpace(c)) {
            return false;
        }
    }
    std::size_t dot = text.find('.', at + 2);
    return dot != std::string::npos && dot + 1 < text.size();
}

bool isPhone(const std::string& text) {
    if (text.size() < 7 || text.size() > 20) {
        return false;
    }
    int digits = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        if (isDigit(c)) {
            ++digits;
        } else if (c == '+' && i == 0) {
            // allowed at the start only
        } else if (c != ' ' && c != '-') {
            return false;
        }
    }
    return digits >= 7;
}

bool isDigits(const std::string& text, std::size_t count) {
    if (text.size() != count) {
        return false;
    }
    for (char c : text) {
        if (!isDigit(c)) {
            return false;
        }
    }
    return true;
}

bool isStaffNumber(const std::string& text, const std::string& prefix) {
    if (text.size() != prefix.size() + 4) {
        return false;
    }
    std::string start = toLower(text.substr(0, prefix.size()));
    return start == toLower(prefix) &&
           isDigits(text.substr(prefix.size()), 4);
}

} // namespace validation
} // namespace uarms
