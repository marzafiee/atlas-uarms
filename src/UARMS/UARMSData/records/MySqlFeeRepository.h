#pragma once
// IFeeRepository for MySQL. Owner: Favour.
// Writes: fee_charges, payments. Reads: v_fee_balance. Never deletes.

#include "../db/Repository.h"
#include "records/IFeeRepository.h"

namespace uarms {
namespace data {

class MySqlFeeRepository : public Repository<FeeCharge>, public IFeeRepository {
public:
    explicit MySqlFeeRepository(Database& db) : Repository<FeeCharge>(db) {}

    std::vector<FeeCharge> chargesFor(int studentId) override;
    std::vector<Payment> paymentsFor(int studentId) override;
    int addCharge(FeeCharge& charge) override;
    int addPayment(Payment& payment) override;
    double balanceFor(int studentId) override;

protected:
    FeeCharge mapRow(sql::ResultSet& row) const override; // a fee_charges row

private:
    Payment mapPayment(sql::ResultSet& row) const; // a payments row
};

} // namespace data
} // namespace uarms
