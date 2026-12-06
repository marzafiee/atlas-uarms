#pragma once
// Records screens. Owner: Favour.
//   show()        : the admin's "30. Records" submenu (fees, transcripts,
//                   graduating list)
//   enterGrades() : a lecturer enters or corrects grades for a course
//   myFees()      : a student's charges, payments and balance
//   myTranscript(): a student's transcript
// Users type index numbers, course codes (CS313) and semester names
// (Fall 2026), never database ids.

#include "RoleMenu.h"

#include "records/RecordsTypes.h"

#include <string>
#include <vector>

namespace uarms {
namespace cli {

class RecordsMenu : public RoleMenu {
public:
    using RoleMenu::RoleMenu;

    void show() override;
    void enterGrades();
    void myFees();
    void myTranscript();

private:
    // Admin
    void recordCharge();
    void recordPayment();
    void studentFees();
    void studentTranscript();
    void graduatingList();

    // Asks for an index number and returns that student's person_id.
    int askStudent();
    // Asks again until a number like 72.5 or 25000 is typed.
    static double readNumber(const std::string& prompt);

    void printGradeSheet(const GradeSheet& sheet);
    static void printStatement(const FeeStatement& statement);
};

} // namespace cli
} // namespace uarms
