#include "Role.h"

#include "Exceptions.h"

namespace uarms {

std::string toString(Role role) {
    switch (role) {
    case Role::Student:
        return "STUDENT";
    case Role::Faculty:
        return "FACULTY";
    case Role::Admin:
        return "ADMIN";
    }
    return "STUDENT";
}

Role roleFromString(const std::string& text) {
    if (text == "STUDENT") {
        return Role::Student;
    }
    if (text == "FACULTY") {
        return Role::Faculty;
    }
    if (text == "ADMIN") {
        return Role::Admin;
    }
    throw ValidationError("Unknown role: " + text);
}

std::string roleLabel(Role role) {
    switch (role) {
    case Role::Student:
        return "Student";
    case Role::Faculty:
        return "Faculty";
    case Role::Admin:
        return "Admin";
    }
    return "Student";
}

} // namespace uarms
