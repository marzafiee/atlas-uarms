#pragma once
#include <string>

namespace uarms {

// The honours a graduate gets for a CGPA, e.g. Magna Cum Laude from 3.70.
// Table: degree_classes (database/03_records_schema.sql). Read only.
// Transcript "classifies with" DegreeClass. Owner: Favour.
class DegreeClass {
public:
    DegreeClass() = default;
    DegreeClass(std::string name, double minGpa) : name_(std::move(name)), minGpa_(minGpa) {}

    const std::string& name() const { return name_; }
    double minGpa() const { return minGpa_; }

    void setName(std::string name) { name_ = std::move(name); }
    void setMinGpa(double gpa) { minGpa_ = gpa; }

private:
    std::string name_;  // VARCHAR(40), unique
    double minGpa_ = 0; // DECIMAL(3,2), unique
};

} // namespace uarms
