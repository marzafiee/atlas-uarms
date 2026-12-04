#pragma once
// Student, a kind of Person. Tables: persons + students.
// Owner: Inez.

#include "../common/DateTime.h"
#include "Person.h"

#include <string>

namespace uarms {

enum class StudentStatus { Active, Suspended, Withdrawn, Graduated };
std::string toString(StudentStatus status); // "ACTIVE"...
StudentStatus studentStatusFromString(const std::string& text);

enum class Gender { Male, Female };
std::string toString(Gender gender); // "MALE", "FEMALE"
Gender genderFromString(const std::string& text);

class Student : public Person {
  public:
    // Programme length used for the graduation year (BSc is 4 years).
    static constexpr int kProgrammeYears = 4;

    PersonType personType() const override { return PersonType::Student; }
    void validate() const override;

    // Admission year + 4. The last 4 digits of the index number.
    int graduationYear() const { return admissionYear_ + kProgrammeYears; }

    const std::string& indexNumber() const { return indexNumber_; }
    const Date& dateOfBirth() const { return dateOfBirth_; }
    Gender gender() const { return gender_; }
    const std::string& nationality() const { return nationality_; }
    const std::string& address() const { return address_; }
    const std::string& personalEmail() const { return personalEmail_; }
    const std::string& guardianName() const { return guardianName_; }
    const std::string& guardianPhone() const { return guardianPhone_; }
    const std::string& previousSchool() const { return previousSchool_; }
    const std::string& entryQualification() const {
        return entryQualification_;
    }
    int programmeId() const { return programmeId_; } // 0 = not set yet
    int admissionYear() const { return admissionYear_; }
    StudentStatus status() const { return status_; }

    // Made by the repository from id_counters when the student is saved.
    void setIndexNumber(const std::string& value) { indexNumber_ = value; }
    void setDateOfBirth(const Date& value) { dateOfBirth_ = value; }
    void setGender(Gender value) { gender_ = value; }
    void setNationality(const std::string& value) { nationality_ = value; }
    void setAddress(const std::string& value) { address_ = value; }
    void setPersonalEmail(const std::string& value) { personalEmail_ = value; }
    void setGuardianName(const std::string& value) { guardianName_ = value; }
    void setGuardianPhone(const std::string& value) { guardianPhone_ = value; }
    void setPreviousSchool(const std::string& value) {
        previousSchool_ = value;
    }
    void setEntryQualification(const std::string& value) {
        entryQualification_ = value;
    }
    void setProgrammeId(int value) { programmeId_ = value; }
    void setAdmissionYear(int value) { admissionYear_ = value; }
    void setStatus(StudentStatus value) { status_ = value; }

  private:
    std::string indexNumber_;
    Date dateOfBirth_;
    Gender gender_ = Gender::Female;
    std::string nationality_;
    std::string address_;
    std::string personalEmail_;
    std::string guardianName_;
    std::string guardianPhone_;
    std::string previousSchool_;
    std::string entryQualification_;
    int programmeId_ = 0;
    int admissionYear_ = 0;
    StudentStatus status_ = StudentStatus::Active;
};

} // namespace uarms
