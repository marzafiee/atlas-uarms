#pragma once
#include <string>

namespace uarms {

// A semester, e.g. Fall 2026. Only one semester is current at a time,
// and students may only register in the current one.
// Table: semesters (database/02_academics_schema.sql)
class Semester {
public:
    Semester() = default;
    Semester(int semesterId, std::string name, std::string startDate, std::string endDate,
             bool isCurrent = false, bool isActive = true);

    int semesterId() const { return semesterId_; }
    const std::string& name() const { return name_; }
    const std::string& startDate() const { return startDate_; }
    const std::string& endDate() const { return endDate_; }
    bool isCurrent() const { return isCurrent_; }
    bool isActive() const { return isActive_; }

    void setSemesterId(int id) { semesterId_ = id; }
    void setName(std::string name) { name_ = std::move(name); }
    void setStartDate(std::string date) { startDate_ = std::move(date); }
    void setEndDate(std::string date) { endDate_ = std::move(date); }
    void setCurrent(bool current) { isCurrent_ = current; }
    void setActive(bool active) { isActive_ = active; }

    // True if date ("YYYY-MM-DD") is between the start and end dates.
    bool contains(const std::string& date) const;

    // Throws std::invalid_argument if a field breaks a table rule.
    void validate() const;

private:
    int semesterId_ = 0;    // 0 = not saved yet
    std::string name_;      // VARCHAR(40), unique
    std::string startDate_; // "YYYY-MM-DD"
    std::string endDate_;   // "YYYY-MM-DD", after startDate_
    bool isCurrent_ = false;
    bool isActive_ = true;
};

} // namespace uarms
