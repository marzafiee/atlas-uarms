#pragma once
// Small helpers for money, scores and units in the records module.
// MySQL stores them as DECIMAL; C++ holds them as double. These keep
// them exact: sums are done in whole pesewas / hundredths, and values
// are sent to MySQL as text like "25000.30". Owner: Favour.

#include <string>

namespace uarms {
namespace money {

// true if x has at most 2 decimal places (12.5 and 12.50 yes, 12.505 no)
bool hasAtMostTwoDecimals(double x);

// 25000 -> "25,000.00"   -15 -> "-15.00"
std::string format(double amount);

// 3.5 -> "3.50"   (also the form MySQL gets for DECIMAL columns)
std::string fixed2(double value);

// 1 -> "1.0"   (Ashesi units)
std::string fixed1(double value);

// 25000.30 -> 2500030 pesewas, so sums never pick up rounding errors
long long toCents(double amount);
double fromCents(long long cents);

} // namespace money
} // namespace uarms
