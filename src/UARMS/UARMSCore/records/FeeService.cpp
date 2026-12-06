#include "FeeService.h"
#include "../common/AccessControl.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"
#include "Money.h"

namespace uarms {

FeeService::FeeService(IFeeRepository& fees, IStudentRepository& students,
                       ISemesterRepository& semesters, IAuditLog& audit)
    : fees_(fees), students_(students), semesters_(semesters), audit_(audit) {}

Student FeeService::requireStudent(int studentId) {
    std::optional<Student> student = students_.findById(studentId);
    if (!student) {
        throw NotFoundError("That student does not exist.");
    }
    return *student;
}

Student FeeService::requireStudentByIndex(const std::string& indexNumber) {
    const std::string index = validation::trim(indexNumber);
    std::optional<Student> student = students_.findByIndexNumber(index);
    if (!student) {
        throw NotFoundError("There is no student with index number " + index + ".");
    }
    return *student;
}

// A student sees their own fees; anyone else needs ManageFees (admin).
void FeeService::requireViewRights(const Session& session, int studentId) {
    if (session.personId != 0 && session.personId == studentId) {
        AccessControl::require(session, Permission::ViewOwnFees);
    } else {
        AccessControl::require(session, Permission::ManageFees);
    }
}

void FeeService::recordCharge(const Session& session, FeeCharge& charge) {
    AccessControl::require(session, Permission::ManageFees);
    charge.validate();
    const Student student = requireStudent(charge.studentId());
    if (!semesters_.findById(charge.semesterId())) {
        throw NotFoundError("That semester does not exist.");
    }
    const int id = fees_.addCharge(charge);
    audit_.record(session.accountId, "CREATE", "fee_charge", id,
                  student.indexNumber() + " charged GHS " + money::format(charge.amount()) + ": " +
                      charge.description());
}

void FeeService::recordPayment(const Session& session, Payment& payment) {
    AccessControl::require(session, Permission::ManageFees);
    payment.setRecordedBy(session.personId);
    payment.validate(todayDate());
    const Student student = requireStudent(payment.studentId());
    const int id = fees_.addPayment(payment);
    audit_.record(session.accountId, "CREATE", "payment", id,
                  student.indexNumber() + " paid GHS " + money::format(payment.amount()) + " (" +
                      paymentMethodLabel(payment.method()) + ")");
}

double FeeService::balance(const Session& session, int studentId) {
    requireViewRights(session, studentId);
    requireStudent(studentId);
    return fees_.balanceFor(studentId);
}

FeeCharge FeeService::recordCharge(const Session& session, const std::string& indexNumber,
                                   const std::string& semesterName, const std::string& description,
                                   double amount) {
    AccessControl::require(session, Permission::ManageFees);
    const Student student = requireStudentByIndex(indexNumber);
    const std::string name = validation::trim(semesterName);
    std::optional<Semester> semester =
        name.empty() ? semesters_.findCurrent() : semesters_.findByName(name);
    if (!semester) {
        throw NotFoundError(name.empty() ? "There is no current semester."
                                         : "There is no semester called " + name + ".");
    }
    FeeCharge charge(student.personId(), semester->semesterId(), validation::trim(description),
                     amount);
    recordCharge(session, charge);
    charge.setSemesterName(semester->name());
    return charge;
}

Payment FeeService::recordPayment(const Session& session, const std::string& indexNumber,
                                  double amount, const Date& paidOn, PaymentMethod method) {
    AccessControl::require(session, Permission::ManageFees);
    const Student student = requireStudentByIndex(indexNumber);
    Payment payment(student.personId(), amount, validation::trim(paidOn), method);
    recordPayment(session, payment);
    return payment;
}

FeeStatement FeeService::statement(const Session& session, int studentId) {
    requireViewRights(session, studentId);
    FeeStatement statement;
    statement.student = requireStudent(studentId);
    statement.charges = fees_.chargesFor(studentId);
    statement.payments = fees_.paymentsFor(studentId);
    long long charged = 0;
    long long paid = 0;
    for (const FeeCharge& charge : statement.charges) {
        charged += money::toCents(charge.amount());
    }
    for (const Payment& payment : statement.payments) {
        paid += money::toCents(payment.amount());
    }
    statement.totalCharged = money::fromCents(charged);
    statement.totalPaid = money::fromCents(paid);
    statement.balance = money::fromCents(charged - paid);
    return statement;
}

} // namespace uarms
