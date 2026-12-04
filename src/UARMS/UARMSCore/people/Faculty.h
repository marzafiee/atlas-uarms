#pragma once
// Faculty (a lecturer), a kind of Person. Tables: persons + faculty.
// Owner: Inez.

#include "Person.h"

#include <string>

namespace uarms {

class Faculty : public Person {
  public:
    PersonType personType() const override { return PersonType::Faculty; }
    void validate() const override;

    const std::string& staffNumber() const { return staffNumber_; }
    const std::string& title() const { return title_; }
    const std::string& academicRank() const { return academicRank_; }
    int departmentId() const { return departmentId_; } // 0 = not set yet
    const std::string& specialization() const { return specialization_; }
    const std::string& office() const { return office_; }

    // Made by the repository (FAC0001...) when the lecturer is saved.
    void setStaffNumber(const std::string& value) { staffNumber_ = value; }
    void setTitle(const std::string& value) { title_ = value; }
    void setAcademicRank(const std::string& value) { academicRank_ = value; }
    void setDepartmentId(int value) { departmentId_ = value; }
    void setSpecialization(const std::string& value) {
        specialization_ = value;
    }
    void setOffice(const std::string& value) { office_ = value; }

  private:
    std::string staffNumber_;
    std::string title_; // Dr., Prof., Mr., Ms.
    std::string academicRank_;
    int departmentId_ = 0;
    std::string specialization_;
    std::string office_;
};

} // namespace uarms
