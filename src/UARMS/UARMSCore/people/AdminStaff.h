#pragma once
// AdminStaff (Registry, Finance...), a kind of Person.
// Tables: persons + admin_staff. Owner: Inez.

#include "../common/DateTime.h"
#include "Person.h"

#include <string>

namespace uarms {

class AdminStaff : public Person {
  public:
    PersonType personType() const override { return PersonType::Admin; }
    void validate() const override;

    const std::string& staffNumber() const { return staffNumber_; }
    const std::string& jobTitle() const { return jobTitle_; }
    const std::string& unit() const { return unit_; }
    const Date& hireDate() const { return hireDate_; } // "" = not set
    const std::string& office() const { return office_; }

    // Made by the repository (ADM0001...) when the admin is saved.
    void setStaffNumber(const std::string& value) { staffNumber_ = value; }
    void setJobTitle(const std::string& value) { jobTitle_ = value; }
    void setUnit(const std::string& value) { unit_ = value; }
    void setHireDate(const Date& value) { hireDate_ = value; }
    void setOffice(const std::string& value) { office_ = value; }

  private:
    std::string staffNumber_;
    std::string jobTitle_;
    std::string unit_;
    Date hireDate_;
    std::string office_;
};

} // namespace uarms
