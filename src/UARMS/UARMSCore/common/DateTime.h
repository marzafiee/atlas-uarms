#pragma once
// How the app stores dates and times.
// Owner: Inez.

#include <ctime>
#include <string>

namespace uarms {

// A moment as seconds since 1 Jan 1970 (Unix time). 0 means "not set".
// MySQL converts with UNIX_TIMESTAMP() and FROM_UNIXTIME().
using DateTime = std::time_t;

// A calendar date as text "YYYY-MM-DD", the same format MySQL uses.
using Date = std::string;

inline DateTime nowSeconds() { return std::time(nullptr); }

// The current year on this computer, e.g. 2026.
inline int currentYear() {
    std::time_t now = std::time(nullptr);
    std::tm parts{};
#ifdef _WIN32
    localtime_s(&parts, &now); // MSVC blocks the older localtime()
#else
    localtime_r(&now, &parts);
#endif
    return parts.tm_year + 1900;
}

} // namespace uarms
