#pragma once
// Fee charges, payments and balances. Admins record charges and
// payments; a student sees only their own fees. Every charge and payment
// is written to the audit log. Owner: Favour.

#include "../academics/ISemesterRepository.h"
#include "../common/Session.h"
#include "../people/IAuditLog.h"
#include "../people/IStudentRepository.h"
#include "IFeeRepository.h"
#include "RecordsTypes.h"

#include <string>

namespace uarms {

class FeeService {
public:
    FeeService(IFeeRepository& fees, IStudentRepository& students, ISemesterRepository& semesters,
               IAuditLog& audit);

    // UML. Admin only. Fills in the new charge's id.
    void recordCharge(const Session& session, FeeCharge& charge);
    // UML. Admin only. recordedBy is set to the admin who is logged in.
    void recordPayment(const Session& session, Payment& payment);
    // UML. A student for themself, or an admin. > 0 means money is owed.
    double balance(const Session& session, int studentId);

    // For the screens: the student by index number and the semester by
    // name ("" = the current semester).
    FeeCharge recordCharge(const Session& session, const std::string& indexNumber,
                           const std::string& semesterName, const std::string& description,
                           double amount);
    Payment recordPayment(const Session& session, const std::string& indexNumber, double amount,
                          const Date& paidOn, PaymentMethod method);

    // Charges, payments and totals. A student for themself, or an admin.
    FeeStatement statement(const Session& session, int studentId);

private:
    Student requireStudent(int studentId);
    Student requireStudentByIndex(const std::string& indexNumber);
    void requireViewRights(const Session& session, int studentId);

    IFeeRepository& fees_;
    IStudentRepository& students_;
    ISemesterRepository& semesters_;
    IAuditLog& audit_;
};

} // namespace uarms
