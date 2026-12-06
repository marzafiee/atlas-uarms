#include "Student.h"

#include "../common/Exceptions.h"
#include "../common/Validation.h"

namespace uarms {

std::string toString(StudentStatus status) {
    switch (status) {
    case StudentStatus::Active:
        return "ACTIVE";
    case StudentStatus::Suspended:
        return "SUSPENDED";
    case StudentStatus::Withdrawn:
        return "WITHDRAWN";
    case StudentStatus::Graduated:
        return "GRADUATED";
    }
    return "ACTIVE";
}

StudentStatus studentStatusFromString(const std::string& text) {
    if (text == "ACTIVE") {
        return StudentStatus::Active;
    }
    if (text == "SUSPENDED") {
        return StudentStatus::Suspended;
    }
    if (text == "WITHDRAWN") {
        return StudentStatus::Withdrawn;
    }
    if (text == "GRADUATED") {
        return StudentStatus::Graduated;
    }
    throw ValidationError("Unknown student status: " + text);
}

std::string toString(Gender gender) {
    return gender == Gender::Male ? "MALE" : "FEMALE";
}

Gender genderFromString(const std::string& text) {
    if (text == "MALE") {
        return Gender::Male;
    }
    if (text == "FEMALE") {
        return Gender::Female;
    }
    throw ValidationError("Unknown gender: " + text);
}

void Student::validate() const {
    Person::validate();

    if (!indexNumber_.empty() && !validation::isDigits(indexNumber_, 8)) {
        throw ValidationError("Index number must be exactly 8 digits.");
    }
    if (admissionYear_ < 2000 || admissionYear_ > currentYear() + 1) {
        throw ValidationError("Admission year must be between 2000 and " +
                              std::to_string(currentYear() + 1) + ".");
    }
    if (!validation::isDate(dateOfBirth_)) {
        throw ValidationError("Date of birth must be a real date written "
                              "as YYYY-MM-DD, e.g. 2007-05-14.");
    }
    int birthYear = std::stoi(dateOfBirth_.substr(0, 4));
    if (birthYear > admissionYear_ - 14) {
        throw ValidationError("A student must be at least 14 years old "
                              "in their admission year.");
    }
    validation::required(nationality_, "Nationality", 60);
    validation::optional(address_, "Address", 200);
    validation::optional(personalEmail_, "Personal email", 120);
    if (!personalEmail_.empty() && !validation::isEmail(personalEmail_)) {
        throw ValidationError("Personal email does not look like an email "
                              "address.");
    }
    validation::optional(guardianName_, "Guardian name", 100);
    if (!guardianPhone_.empty() && !validation::isPhone(guardianPhone_)) {
        throw ValidationError("Guardian phone must be 7 to 20 digits.");
    }
    validation::optional(previousSchool_, "Previous school", 120);
    validation::optional(entryQualification_, "Entry qualification", 60);
    if (programmeId_ < 0) {
        throw ValidationError("Programme id cannot be negative.");
    }
}

} // namespace uarms
