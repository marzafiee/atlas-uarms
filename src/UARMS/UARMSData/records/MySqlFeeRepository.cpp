#include "MySqlFeeRepository.h"

#include "RecordsSql.h"
#include "records/Money.h"

namespace uarms {
namespace data {

FeeCharge MySqlFeeRepository::mapRow(sql::ResultSet& row) const {
    FeeCharge charge(getInt(row, "student_id"), getInt(row, "semester_id"),
                     getString(row, "description"), getDecimal(row, "amount"));
    charge.setChargeId(getInt(row, "charge_id"));
    charge.setSemesterName(getString(row, "semester"));
    charge.setCreatedAt(getString(row, "created_at"));
    return charge;
}

Payment MySqlFeeRepository::mapPayment(sql::ResultSet& row) const {
    Payment payment(getInt(row, "student_id"), getDecimal(row, "amount"), getString(row, "paid_on"),
                    paymentMethodFromString(getString(row, "method")));
    payment.setPaymentId(getInt(row, "payment_id"));
    payment.setRecordedBy(getInt(row, "recorded_by"));
    return payment;
}

std::vector<FeeCharge> MySqlFeeRepository::chargesFor(int studentId) {
    try {
        auto statement =
            prepare(db_, "SELECT fc.charge_id, fc.student_id, fc.semester_id, "
                         "s.name AS semester, fc.description, fc.amount, "
                         "DATE_FORMAT(fc.created_at, '%Y-%m-%d') AS created_at "
                         "FROM fee_charges fc JOIN semesters s ON s.semester_id = fc.semester_id "
                         "WHERE fc.student_id = ? ORDER BY s.start_date, fc.charge_id");
        statement->setInt(1, studentId);
        auto rs = runQuery(*statement);
        std::vector<FeeCharge> charges;
        while (rs->next()) {
            charges.push_back(mapRow(*rs));
        }
        return charges;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading charges");
    }
}

std::vector<Payment> MySqlFeeRepository::paymentsFor(int studentId) {
    try {
        auto statement = prepare(db_, "SELECT payment_id, student_id, amount, "
                                      "DATE_FORMAT(paid_on, '%Y-%m-%d') AS paid_on, method, "
                                      "recorded_by FROM payments WHERE student_id = ? "
                                      "ORDER BY paid_on, payment_id");
        statement->setInt(1, studentId);
        auto rs = runQuery(*statement);
        std::vector<Payment> payments;
        while (rs->next()) {
            payments.push_back(mapPayment(*rs));
        }
        return payments;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading payments");
    }
}

int MySqlFeeRepository::addCharge(FeeCharge& charge) {
    try {
        auto insert = prepare(db_, "INSERT INTO fee_charges (student_id, semester_id, "
                                   "description, amount) VALUES (?, ?, ?, ?)");
        insert->setInt(1, charge.studentId());
        insert->setInt(2, charge.semesterId());
        insert->setString(3, charge.description());
        insert->setString(4, money::fixed2(charge.amount())); // exact DECIMAL(10,2)
        insert->executeUpdate();
        const int id = lastInsertId(db_);
        charge.setChargeId(id);
        return id;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the charge");
    }
}

int MySqlFeeRepository::addPayment(Payment& payment) {
    try {
        auto insert = prepare(db_, "INSERT INTO payments (student_id, amount, paid_on, method, "
                                   "recorded_by) VALUES (?, ?, ?, ?, ?)");
        insert->setInt(1, payment.studentId());
        insert->setString(2, money::fixed2(payment.amount()));
        insert->setString(3, payment.paidOn());
        insert->setString(4, toString(payment.method()));
        insert->setInt(5, payment.recordedBy());
        insert->executeUpdate();
        const int id = lastInsertId(db_);
        payment.setPaymentId(id);
        return id;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the payment");
    }
}

double MySqlFeeRepository::balanceFor(int studentId) {
    try {
        auto statement = prepare(db_, "SELECT balance FROM v_fee_balance WHERE student_id = ?");
        statement->setInt(1, studentId);
        auto rs = runQuery(*statement);
        return rs->next() ? getDecimal(*rs, "balance") : 0.0;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the balance");
    }
}

} // namespace data
} // namespace uarms
