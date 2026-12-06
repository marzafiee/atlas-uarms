#pragma once
#include "../common/DateTime.h"

#include <string>
#include <vector>

namespace uarms {

// Same values as payments.method in MySQL.
enum class PaymentMethod { Cash, MobileMoney, Bank, Card };

// "CASH", "MOBILE_MONEY", "BANK", "CARD", as stored in MySQL.
std::string toString(PaymentMethod method);
// Throws ValidationError for any other text.
PaymentMethod paymentMethodFromString(const std::string& text);
// "Cash", "Mobile money", "Bank", "Card": for showing on screen.
std::string paymentMethodLabel(PaymentMethod method);
// All four, in menu order.
const std::vector<PaymentMethod>& allPaymentMethods();

// Money a student paid.
// Table: payments (database/03_records_schema.sql)
//   amount_ -> amount   DECIMAL(10,2), > 0
//   paidOn_ -> paid_on  DATE "YYYY-MM-DD", not in the future
//   method_ -> method   ENUM
// Student "pays" Payment [1 to *] -> studentId_ (students.person_id)
// Not on the UML: recordedBy_ (payments.recorded_by, the admin).
// Owner: Favour.
class Payment {
public:
    Payment() = default;
    Payment(int studentId, double amount, Date paidOn, PaymentMethod method)
        : studentId_(studentId), amount_(amount), paidOn_(std::move(paidOn)), method_(method) {}

    int paymentId() const { return paymentId_; }
    int studentId() const { return studentId_; }
    double amount() const { return amount_; }
    const Date& paidOn() const { return paidOn_; }
    PaymentMethod method() const { return method_; }
    int recordedBy() const { return recordedBy_; }

    void setPaymentId(int id) { paymentId_ = id; }
    void setStudentId(int id) { studentId_ = id; }
    void setAmount(double amount) { amount_ = amount; }
    void setPaidOn(Date date) { paidOn_ = std::move(date); }
    void setMethod(PaymentMethod method) { method_ = method; }
    void setRecordedBy(int personId) { recordedBy_ = personId; }

    // Throws ValidationError if a field breaks a table rule.
    // today is "YYYY-MM-DD"; a payment cannot be dated after it.
    void validate(const Date& today) const;

private:
    int paymentId_ = 0; // 0 = not saved yet
    int studentId_ = 0;
    double amount_ = 0;
    Date paidOn_;
    PaymentMethod method_ = PaymentMethod::Cash;
    int recordedBy_ = 0; // admin_staff.person_id
};

// Today's date on this computer, "YYYY-MM-DD".
Date todayDate();

} // namespace uarms
