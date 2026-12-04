#pragma once
// The three roles a user account can have.
// Owner: Inez.

#include <string>

namespace uarms {

enum class Role { Student, Faculty, Admin };

// "STUDENT", "FACULTY", "ADMIN": the values stored in MySQL.
std::string toString(Role role);

// The reverse of toString. Throws ValidationError for any other text.
Role roleFromString(const std::string& text);

// "Student", "Faculty", "Admin": for showing on screen.
std::string roleLabel(Role role);

} // namespace uarms
