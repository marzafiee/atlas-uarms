#pragma once
#include <string>

namespace uarms {

// Money a student owes, e.g. "Tuition Fall 2026", GHS 25,000.00.
// Table: fee_charges (database/03_records_schema.sql)
//   description_ -> description  VARCHAR(150)
//   amount_      -> amount       DECIMAL(10,2), > 0
// Student "owes" FeeCharge [1 to *]   -> studentId_ (students.person_id)
// Semester "bills" FeeCharge [1 to *] -> semesterId_
// Owner: Favour.
class FeeCharge {
public:
    FeeCharge() = default;
    FeeCharge(int studentId, int semesterId, std::string description, double amount)
        : studentId_(studentId), semesterId_(semesterId), description_(std::move(description)),
          amount_(amount) {}

    int chargeId() const { return chargeId_; }
    int studentId() const { return studentId_; }
    int semesterId() const { return semesterId_; }
    const std::string& semesterName() const { return semesterName_; }
    const std::string& description() const { return description_; }
    double amount() const { return amount_; }
    const std::string& createdAt() const { return createdAt_; }

    void setChargeId(int id) { chargeId_ = id; }
    void setStudentId(int id) { studentId_ = id; }
    void setSemesterId(int id) { semesterId_ = id; }
    void setSemesterName(std::string name) { semesterName_ = std::move(name); }
    void setDescription(std::string text) { description_ = std::move(text); }
    void setAmount(double amount) { amount_ = amount; }
    void setCreatedAt(std::string when) { createdAt_ = std::move(when); }

    // DECIMAL(10,2)
    static constexpr double kMaxAmount = 99999999.99;

    // Throws ValidationError if a field breaks a table rule.
    void validate() const;

private:
    int chargeId_ = 0; // 0 = not saved yet
    int studentId_ = 0;
    int semesterId_ = 0;
    std::string semesterName_; // read only, for display
    std::string description_;
    double amount_ = 0;
    std::string createdAt_; // set by MySQL
};

// Throws ValidationError unless 0 < amount <= kMaxAmount with at most 2
// decimals. Shared by FeeCharge and Payment.
void validateAmount(double amount);

} // namespace uarms
