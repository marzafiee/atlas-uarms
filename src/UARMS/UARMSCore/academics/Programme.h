#pragma once
#include <string>

namespace uarms {

// A degree programme, e.g. BSc Computer Science.
// Table: programmes (database/02_academics_schema.sql)
// Department "offers" Programme [1 to *] -> departmentId_
class Programme {
public:
    // Ashesi Academic Catalog: at least 33.5 units to graduate.
    static constexpr double kDefaultCreditsRequired = 33.5;
    static constexpr int kDefaultDurationYears = 4;

    Programme() = default;
    Programme(int programmeId, std::string code, std::string name, int departmentId,
              int durationYears = kDefaultDurationYears,
              double creditsRequired = kDefaultCreditsRequired, bool isActive = true);

    int programmeId() const { return programmeId_; }
    const std::string& code() const { return code_; }
    const std::string& name() const { return name_; }
    int departmentId() const { return departmentId_; }
    int durationYears() const { return durationYears_; }
    double creditsRequired() const { return creditsRequired_; }
    bool isActive() const { return isActive_; }

    void setProgrammeId(int id) { programmeId_ = id; }
    void setCode(std::string code) { code_ = std::move(code); }
    void setName(std::string name) { name_ = std::move(name); }
    void setDepartmentId(int id) { departmentId_ = id; }
    void setDurationYears(int years) { durationYears_ = years; }
    void setCreditsRequired(double credits) { creditsRequired_ = credits; }
    void setActive(bool active) { isActive_ = active; }

    // Throws std::invalid_argument if a field breaks a table rule.
    void validate() const;

private:
    int programmeId_ = 0; // 0 = not saved yet
    std::string code_;    // VARCHAR(20), unique, e.g. BSC-CS
    std::string name_;    // VARCHAR(100)
    int departmentId_ = 0;
    int durationYears_ = kDefaultDurationYears;        // 1 to 8
    double creditsRequired_ = kDefaultCreditsRequired; // DECIMAL(4,1), > 0
    bool isActive_ = true;
};

} // namespace uarms
