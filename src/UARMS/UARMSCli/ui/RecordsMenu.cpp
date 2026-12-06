#include "RecordsMenu.h"

#include "Console.h"
#include "common/Exceptions.h"
#include "common/Validation.h"
#include "records/Money.h"

#include <iostream>

namespace uarms {
namespace cli {

namespace {

// Pads text with spaces (or cuts it) to width, for table columns.
std::string padded(std::string text, std::size_t width) {
    if (text.size() >= width) {
        text.resize(width - 1);
    }
    text.resize(width, ' ');
    return text;
}

// Right-aligns text in width, for numbers.
std::string right(const std::string& text, std::size_t width) {
    return text.size() >= width ? text : std::string(width - text.size(), ' ') + text;
}

} // namespace

// ---- menus ------------------------------------------------------------

void RecordsMenu::show() {
    while (true) {
        Console::printHeader("Records");
        std::cout << "  Fees\n"
                  << "   1. Record a fee charge\n"
                  << "   2. Record a payment\n"
                  << "   3. A student's fees and balance\n"
                  << "  Results\n"
                  << "   4. A student's transcript\n"
                  << "   5. Graduating list\n"
                  << "   0. Back\n";

        int choice = Console::readInt("Choose: ", 0, 5);
        switch (choice) {
        case 0:
            return;
        case 1:
            attempt([this] { recordCharge(); });
            break;
        case 2:
            attempt([this] { recordPayment(); });
            break;
        case 3:
            attempt([this] { studentFees(); });
            break;
        case 4:
            attempt([this] { studentTranscript(); });
            break;
        case 5:
            attempt([this] { graduatingList(); });
            break;
        default:
            Console::printError("Not a menu option.");
        }
    }
}

// ---- helpers ----------------------------------------------------------

int RecordsMenu::askStudent() {
    const std::string index = Console::readRequired("Student index number: ");
    return services_.people().getStudentByIndex(session_, index).personId();
}

double RecordsMenu::readNumber(const std::string& prompt) {
    while (true) {
        const std::string text = Console::readRequired(prompt);
        try {
            std::size_t used = 0;
            const double value = std::stod(text, &used);
            if (used == text.size()) {
                return value;
            }
        } catch (const std::exception&) {
        }
        Console::printError("Please type a number, e.g. 72.5");
    }
}

// ---- lecturer ---------------------------------------------------------

void RecordsMenu::printGradeSheet(const GradeSheet& sheet) {
    std::cout << "\n  " << sheet.courseCode << " " << sheet.courseTitle << " ("
              << sheet.semesterName << ")\n\n"
              << "  " << padded("Index", 11) << padded("Student", 28) << right("Score", 7)
              << right("Grade", 7) << "\n";
    if (sheet.rows.empty()) {
        std::cout << "  No students are registered.\n";
        return;
    }
    int graded = 0;
    for (const GradeSheetRow& row : sheet.rows) {
        std::cout << "  " << padded(row.student.indexNumber(), 11)
                  << padded(row.student.displayName(), 28)
                  << right(row.grade ? money::fixed2(row.grade->score()) : "-", 7)
                  << right(row.grade ? row.grade->letter() : "-", 7) << "\n";
        if (row.grade) {
            ++graded;
        }
    }
    std::cout << "\n  " << graded << " of " << sheet.rows.size() << " graded\n";
}

void RecordsMenu::enterGrades() {
    Console::printHeader("Enter grades");
    std::vector<OfferingInfo> teaching = services_.academics().myTeaching(session_);
    if (teaching.empty()) {
        std::cout << "  You are not teaching any course this semester.\n";
        return;
    }
    std::cout << "  Your courses this semester:\n";
    for (const OfferingInfo& info : teaching) {
        std::cout << "   " << padded(info.course.code(), 10) << info.course.title() << " ("
                  << info.enrolled << " students)\n";
    }

    std::string code = teaching.size() == 1 ? teaching.front().course.code() : "";
    const std::string typed = Console::readLine(
        code.empty() ? "Course code (Enter = back): " : "Course code (Enter = " + code + "): ");
    if (!typed.empty()) {
        code = typed;
    }
    if (code.empty()) {
        return;
    }

    while (true) {
        const GradeSheet sheet = services_.grading().gradeSheet(session_, code);
        printGradeSheet(sheet);
        if (sheet.rows.empty()) {
            return;
        }
        const std::string index = Console::readLine("\nIndex number to grade (Enter = finish): ");
        if (index.empty()) {
            return;
        }
        const double score = readNumber("Score (0 to 100): ");
        attempt([&] {
            const Grade saved = services_.grading().enterGrade(session_, code, index, score);
            Console::printSuccess("Saved " + money::fixed2(saved.score()) + " = " + saved.letter());
        });
    }
}

// ---- admin ------------------------------------------------------------

void RecordsMenu::recordCharge() {
    Console::printHeader("Record a fee charge");
    const std::string index = Console::readRequired("Student index number: ");
    const std::string semester = Console::readLine("Semester (Enter = current): ");
    const std::string description = Console::readRequired("Description (e.g. Tuition Fall 2026): ");
    const double amount = readNumber("Amount in GHS: ");

    const FeeCharge charge =
        services_.fees().recordCharge(session_, index, semester, description, amount);
    Console::printSuccess("Charged GHS " + money::format(charge.amount()) + " for " +
                          charge.semesterName() + ". Balance now GHS " +
                          money::format(services_.fees().balance(session_, charge.studentId())));
}

void RecordsMenu::recordPayment() {
    Console::printHeader("Record a payment");
    const std::string index = Console::readRequired("Student index number: ");
    const double amount = readNumber("Amount in GHS: ");
    std::string paidOn = Console::readDate("Date paid YYYY-MM-DD (Enter = today): ", true);
    if (paidOn.empty()) {
        paidOn = todayDate();
    }
    const std::vector<PaymentMethod>& methods = allPaymentMethods();
    for (std::size_t i = 0; i < methods.size(); ++i) {
        std::cout << "   " << i + 1 << ". " << paymentMethodLabel(methods[i]) << "\n";
    }
    const int choice = Console::readInt("Method: ", 1, static_cast<int>(methods.size()));

    const Payment payment =
        services_.fees().recordPayment(session_, index, amount, paidOn, methods[choice - 1]);
    Console::printSuccess("Payment of GHS " + money::format(payment.amount()) +
                          " saved. Balance now GHS " +
                          money::format(services_.fees().balance(session_, payment.studentId())));
}

void RecordsMenu::studentFees() {
    Console::printHeader("A student's fees");
    printStatement(services_.fees().statement(session_, askStudent()));
}

void RecordsMenu::studentTranscript() {
    Console::printHeader("A student's transcript");
    std::cout << "\n" << services_.transcripts().build(session_, askStudent()).print();
}

void RecordsMenu::graduatingList() {
    Console::printHeader("Graduating list");
    std::cout << "  Rules: enough units for the programme, CGPA 2.00 or more,\n"
              << "  all fees paid, active student.\n\n";
    const std::vector<GraduateRow> list = services_.graduation().graduatingList(session_);
    if (list.empty()) {
        std::cout << "  No student meets all the rules yet.\n";
        return;
    }
    std::cout << "  " << padded("Index", 11) << padded("Name", 26) << padded("Programme", 11)
              << right("Units", 6) << right("CGPA", 6) << "  Honours\n";
    for (const GraduateRow& row : list) {
        std::cout << "  " << padded(row.indexNumber, 11)
                  << padded(row.firstName + " " + row.lastName, 26) << padded(row.programmeCode, 11)
                  << right(money::fixed1(row.creditsEarned), 6) << right(money::fixed2(row.gpa), 6)
                  << "  " << row.degreeClass << "\n";
    }
    std::cout << "\n  " << list.size() << " student(s)\n";
}

// ---- student ----------------------------------------------------------

void RecordsMenu::myFees() {
    Console::printHeader("My fees");
    printStatement(services_.fees().statement(session_, session_.personId));
}

void RecordsMenu::myTranscript() {
    Console::printHeader("My transcript");
    std::cout << "\n" << services_.transcripts().build(session_, session_.personId).print();
}

void RecordsMenu::printStatement(const FeeStatement& s) {
    std::cout << "\n  " << s.student.displayName() << " (" << s.student.indexNumber() << ")\n\n"
              << "  Charges\n";
    if (s.charges.empty()) {
        std::cout << "    (none)\n";
    }
    for (const FeeCharge& c : s.charges) {
        std::cout << "    " << padded(c.semesterName(), 13) << padded(c.description(), 32)
                  << right(money::format(c.amount()), 14) << "\n";
    }
    std::cout << "  Payments\n";
    if (s.payments.empty()) {
        std::cout << "    (none)\n";
    }
    for (const Payment& p : s.payments) {
        std::cout << "    " << padded(p.paidOn(), 13) << padded(paymentMethodLabel(p.method()), 32)
                  << right(money::format(p.amount()), 14) << "\n";
    }
    std::cout << "\n  Total charged : GHS " << money::format(s.totalCharged) << "\n"
              << "  Total paid    : GHS " << money::format(s.totalPaid) << "\n";
    if (s.balance > 0) {
        std::cout << "  Balance owed  : GHS " << money::format(s.balance) << "\n";
    } else if (s.balance < 0) {
        std::cout << "  In credit     : GHS " << money::format(-s.balance) << "\n";
    } else {
        std::cout << "  Balance       : fully paid\n";
    }
}

} // namespace cli
} // namespace uarms
