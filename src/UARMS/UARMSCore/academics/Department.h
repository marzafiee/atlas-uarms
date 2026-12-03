#pragma once
#include <string>

namespace uarms {

// A department of the university, e.g. CSIS.
// Table: departments (database/02_academics_schema.sql)
class Department {
public:
    Department() = default;
    Department(int departmentId, std::string code, std::string name, bool isActive = true);

    int departmentId() const { return departmentId_; }
    const std::string& code() const { return code_; }
    const std::string& name() const { return name_; }
    bool isActive() const { return isActive_; }

    void setDepartmentId(int id) { departmentId_ = id; }
    void setCode(std::string code) { code_ = std::move(code); }
    void setName(std::string name) { name_ = std::move(name); }
    void setActive(bool active) { isActive_ = active; }

    // Throws std::invalid_argument if a field breaks a table rule.
    void validate() const;

private:
    int departmentId_ = 0; // 0 = not saved yet
    std::string code_;     // VARCHAR(20), unique
    std::string name_;     // VARCHAR(100)
    bool isActive_ = true;
};

} // namespace uarms
