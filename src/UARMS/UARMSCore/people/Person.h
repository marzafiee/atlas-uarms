#pragma once
// Person: the shared part of every student, lecturer and admin.
// Table: persons. Abstract, so you always create a Student, Faculty or
// AdminStaff. Owner: Inez.

#include "../common/Role.h"

#include <string>

namespace uarms {

enum class PersonType { Student, Faculty, Admin };

std::string toString(PersonType type); // "STUDENT", "FACULTY", "ADMIN"
PersonType personTypeFromString(const std::string& text);
Role roleFor(PersonType type); // the account role that matches

class Person {
  public:
    virtual ~Person() = default;

    virtual PersonType personType() const = 0;

    // Throws ValidationError if a field is missing, too long or badly
    // formed. Child classes call Person::validate() first.
    virtual void validate() const;

    std::string fullName() const;    // "Ama Serwaa Mensah"
    std::string displayName() const; // "Ama Mensah" (preferred + last)

    int personId() const { return personId_; }
    const std::string& firstName() const { return firstName_; }
    const std::string& middleName() const { return middleName_; }
    const std::string& lastName() const { return lastName_; }
    const std::string& preferredName() const { return preferredName_; }
    const std::string& username() const { return username_; }
    const std::string& schoolEmail() const { return schoolEmail_; }
    const std::string& phone() const { return phone_; }
    bool isActive() const { return active_; }

    void setPersonId(int id) { personId_ = id; }
    void setFirstName(const std::string& value) { firstName_ = value; }
    void setMiddleName(const std::string& value) { middleName_ = value; }
    void setLastName(const std::string& value) { lastName_ = value; }
    void setPreferredName(const std::string& value) { preferredName_ = value; }
    // Username and school email are made by the repository when the
    // person is first saved. Only repositories should call these.
    void setUsername(const std::string& value) { username_ = value; }
    void setSchoolEmail(const std::string& value) { schoolEmail_ = value; }
    void setPhone(const std::string& value) { phone_ = value; }
    void setActive(bool value) { active_ = value; }

  private:
    int personId_ = 0;
    std::string firstName_;
    std::string middleName_;
    std::string lastName_;
    std::string preferredName_;
    std::string username_;
    std::string schoolEmail_;
    std::string phone_;
    bool active_ = true;
};

} // namespace uarms
