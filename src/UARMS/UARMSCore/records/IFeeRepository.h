#pragma once
#include "FeeCharge.h"
#include "Payment.h"

#include <vector>

namespace uarms {

// Reads and saves fee_charges and payments, and reads v_fee_balance.
// MySqlFeeRepository (UARMSData) implements it for MySQL; tests use a
// fake. There is no remove(): rows are never deleted.
// UML: chargesFor(), paymentsFor(). addCharge(), addPayment() and
// balanceFor() were added so FeeService can save and total.
// Owner: Favour.
class IFeeRepository {
public:
    virtual ~IFeeRepository() = default;

    virtual std::vector<FeeCharge> chargesFor(int studentId) = 0; // oldest first
    virtual std::vector<Payment> paymentsFor(int studentId) = 0;  // oldest first
    // Saves a new row and fills in its id. Returns the id.
    virtual int addCharge(FeeCharge& charge) = 0;
    virtual int addPayment(Payment& payment) = 0;
    // Charges minus payments (v_fee_balance). 0 if the student has none.
    virtual double balanceFor(int studentId) = 0;
};

} // namespace uarms
