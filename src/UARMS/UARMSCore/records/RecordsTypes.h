#pragma once
// Read-only result types the records services hand to the screens.
// Plain structs, not UML classes. Owner: Favour.

#include "../academics/Enrollment.h"
#include "../people/Student.h"
#include "FeeCharge.h"
#include "Grade.h"
#include "Payment.h"

#include <optional>
#include <string>
#include <vector>

namespace uarms {

// One student on a lecturer's grade sheet.
struct GradeSheetRow {
    Student student;
    Enrollment enrollment;
    std::optional<Grade> grade; // empty = not graded yet
};

// Everyone registered in one offering, with their grades so far.
struct GradeSheet {
    std::string courseCode;
    std::string courseTitle;
    std::string semesterName;
    std::vector<GradeSheetRow> rows; // sorted by surname
};

// One row of the view v_graduating_list.
struct GraduateRow {
    int studentId = 0;
    std::string indexNumber;
    std::string firstName;
    std::string lastName;
    std::string programmeCode;
    double creditsEarned = 0;
    double creditsRequired = 0;
    double gpa = 0;
    std::string degreeClass;
    double balance = 0;
};

// Everything on a "fees" screen.
struct FeeStatement {
    Student student;
    std::vector<FeeCharge> charges;
    std::vector<Payment> payments;
    double totalCharged = 0;
    double totalPaid = 0;
    double balance = 0; // > 0 still owes, 0 or less fully paid
};

} // namespace uarms
