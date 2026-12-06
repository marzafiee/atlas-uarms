#include "Person.h"

#include "../common/Exceptions.h"
#include "../common/Validation.h"

namespace uarms {

std::string toString(PersonType type) {
    switch (type) {
    case PersonType::Student:
        return "STUDENT";
    case PersonType::Faculty:
        return "FACULTY";
    case PersonType::Admin:
        return "ADMIN";
    }
    return "STUDENT";
}

PersonType personTypeFromString(const std::string& text) {
    if (text == "STUDENT") {
        return PersonType::Student;
    }
    if (text == "FACULTY") {
        return PersonType::Faculty;
    }
    if (text == "ADMIN") {
        return PersonType::Admin;
    }
    throw ValidationError("Unknown person type: " + text);
}

Role roleFor(PersonType type) {
    switch (type) {
    case PersonType::Student:
        return Role::Student;
    case PersonType::Faculty:
        return Role::Faculty;
    case PersonType::Admin:
        return Role::Admin;
    }
    return Role::Student;
}

void Person::validate() const {
    validation::required(firstName_, "First name", 50);
    validation::optional(middleName_, "Middle name", 50);
    validation::required(lastName_, "Last name", 50);
    validation::required(preferredName_, "Preferred name", 50);
    if (!phone_.empty() && !validation::isPhone(phone_)) {
        throw ValidationError("Phone must be 7 to 20 digits, e.g. "
                              "+233 24 123 4567.");
    }
}

std::string Person::fullName() const {
    std::string name = firstName_;
    if (!middleName_.empty()) {
        name += " " + middleName_;
    }
    return name + " " + lastName_;
}

std::string Person::displayName() const {
    const std::string& first =
        preferredName_.empty() ? firstName_ : preferredName_;
    return first + " " + lastName_;
}

} // namespace uarms
