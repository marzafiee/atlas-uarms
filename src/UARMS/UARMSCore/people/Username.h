#pragma once
// Builds login names: preferred name + "." + last name, lowercase.
// Owner: Inez.

#include <string>

namespace uarms {

// ("Ama", "Mensah") -> "ama.mensah". Keeps only a-z and 0-9, so
// "Owusu-Ansah" becomes "owusuansah". Throws ValidationError if nothing
// is left (e.g. a name with no English letters).
std::string baseUsername(const std::string& preferredName,
                         const std::string& lastName);

// ("ama.mensah", 1) -> "ama.mensah", ("ama.mensah", 2) -> "ama.mensah2"
std::string numberedUsername(const std::string& base, int number);

} // namespace uarms
