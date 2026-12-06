#include "Money.h"

#include <cmath>
#include <iomanip>
#include <sstream>

namespace uarms {
namespace money {

bool hasAtMostTwoDecimals(double x) {
    const double scaled = x * 100.0;
    return std::fabs(scaled - std::round(scaled)) < 1e-6;
}

long long toCents(double amount) { return std::llround(amount * 100.0); }

double fromCents(long long cents) { return static_cast<double>(cents) / 100.0; }

std::string format(double amount) {
    const long long cents = toCents(amount);
    const long long positive = cents < 0 ? -cents : cents;
    std::string whole = std::to_string(positive / 100);
    for (int i = static_cast<int>(whole.size()) - 3; i > 0; i -= 3) {
        whole.insert(static_cast<std::size_t>(i), ",");
    }
    std::ostringstream text;
    text << (cents < 0 ? "-" : "") << whole << "." << std::setw(2) << std::setfill('0')
         << (positive % 100);
    return text.str();
}

std::string fixed2(double value) {
    std::ostringstream text;
    text << std::fixed << std::setprecision(2) << value;
    return text.str();
}

std::string fixed1(double value) {
    std::ostringstream text;
    text << std::fixed << std::setprecision(1) << value;
    return text.str();
}

} // namespace money
} // namespace uarms
