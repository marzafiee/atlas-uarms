#include "AcademicsMenu.h"

#include "Console.h"
#include "common/Exceptions.h"
#include "common/Validation.h"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace uarms {
namespace cli {

namespace {

std::string orDash(const std::string& value) { return value.empty() ? "-" : value; }

// Pads text with spaces (or cuts it) to width, for table columns.
std::string padded(std::string text, std::size_t width) {
    if (text.size() >= width) {
        text.resize(width - 1);
    }
    text.resize(width, ' ');
    return text;
}

// 1 -> "1.0", 0.5 -> "0.5"
std::string credits(double value) {
    std::ostringstream text;
    text << std::fixed << std::setprecision(1) << value;
    return text.str();
}

std::string activeMark(bool active) { return active ? "" : " (switched off)"; }

} // namespace

// ---- menus ------------------------------------------------------------

void AcademicsMenu::show() {
    while (true) {
        Console::printHeader("Academics");
        std::cout << "  Catalogue\n"
                  << "   1. List departments\n"
                  << "   2. Add a department\n"
                  << "   3. List programmes\n"
                  << "   4. Add a programme\n"
                  << "   5. List courses\n"
                  << "   6. Add a course\n"
                  << "   7. Edit a course\n"
                  << "   8. Switch a course on or off\n"
                  << "  Semesters\n"
                  << "   9. List semesters\n"
                  << "  10. Add a semester\n"
                  << "  11. Set the current semester\n"
                  << "  Offerings\n"
                  << "  12. List offerings in a semester\n"
                  << "  13. Offer a course in a semester\n"
                  << "  14. Assign a lecturer\n"
                  << "  15. Change capacity\n"
                  << "  16. Cancel an offering\n"
                  << "  Registration\n"
                  << "  17. Register a student for a course\n"
                  << "  18. Drop a course for a student\n"
                  << "  19. A student's courses\n"
                  << "  20. Class list\n"
                  << "   0. Back\n";

        int choice = Console::readInt("Choose: ", 0, 20);
        switch (choice) {
        case 0:
            return;
        case 1:
            attempt([this] { listDepartments(); });
            break;
        case 2:
            attempt([this] { addDepartment(); });
            break;
        case 3:
            attempt([this] { listProgrammes(); });
            break;
        case 4:
            attempt([this] { addProgramme(); });
            break;
        case 5:
            attempt([this] { listCourses(); });
            break;
        case 6:
            attempt([this] { addCourse(); });
            break;
        case 7:
            attempt([this] { editCourse(); });
            break;
        case 8:
            attempt([this] { switchCourse(); });
            break;
        case 9:
            attempt([this] { listSemesters(); });
            break;
        case 10:
            attempt([this] { addSemester(); });
            break;
        case 11:
            attempt([this] { setCurrentSemester(); });
            break;
        case 12:
            attempt([this] { listOfferings(); });
            break;
        case 13:
            attempt([this] { createOffering(); });
            break;
        case 14:
            attempt([this] { assignLecturer(); });
            break;
        case 15:
            attempt([this] { changeCapacity(); });
            break;
        case 16:
            attempt([this] { cancelOffering(); });
            break;
        case 17:
            attempt([this] { registerStudent(); });
            break;
        case 18:
            attempt([this] { dropForStudent(); });
            break;
        case 19:
            attempt([this] { studentCourses(); });
            break;
        case 20:
            attempt([this] { classList(); });
            break;
        default:
            Console::printError("Not a menu option.");
        }
    }
}

void AcademicsMenu::studentRegistration() {
    while (true) {
        Console::printHeader("My registration");
        std::cout << "   1. My courses this semester\n"
                  << "   2. Register for a course\n"
                  << "   3. Drop a course\n"
                  << "   4. Course catalogue\n"
                  << "   0. Back\n";
        int choice = Console::readInt("Choose: ", 0, 4);
        switch (choice) {
        case 0:
            return;
        case 1:
            attempt([this] { showMyCourses(); });
            break;
        case 2:
            attempt([this] { registerMyself(); });
            break;
        case 3:
            attempt([this] { dropMyself(); });
            break;
        case 4:
            attempt([this] { showCatalogue(); });
            break;
        default:
            Console::printError("Not a menu option.");
        }
    }
}

// ---- helpers ----------------------------------------------------------

std::string AcademicsMenu::askSemester() {
    std::string current;
    try {
        current = services_.academics().currentSemester(session_).name();
    } catch (const NotFoundError&) {
        // no current semester: the user must type one
    }
    if (current.empty()) {
        return Console::readRequired("Semester name, e.g. Fall 2026: ");
    }
    std::string name = Console::readLine("Semester [" + current + "]: ");
    return name.empty() ? current : name;
}

int AcademicsMenu::askStudent() {
    std::string index = Console::readRequired("Student index number: ");
    Student student = services_.people().getStudentByIndex(session_, index);
    std::cout << "  " << student.fullName() << " (" << student.indexNumber() << ")\n";
    return student.personId();
}

int AcademicsMenu::askDepartmentId(const std::string& prompt) {
    std::string code = Console::readRequired(prompt);
    return services_.academics().getDepartment(session_, code).departmentId();
}

double AcademicsMenu::readCredits(const std::string& prompt) {
    while (true) {
        std::string text = Console::readRequired(prompt);
        try {
            std::size_t used = 0;
            double value = std::stod(text, &used);
            if (used == text.size() && value > 0) {
                return value;
            }
        } catch (const std::exception&) {
            // not a number: ask again
        }
        Console::printError("Type a number above 0, e.g. 1.0 or 0.5.");
    }
}

void AcademicsMenu::printOfferings(const std::vector<OfferingInfo>& offerings) {
    if (offerings.empty()) {
        std::cout << "  No courses offered.\n";
        return;
    }
    std::cout << "  " << padded("Code", 10) << padded("Title", 36) << padded("Units", 7)
              << padded("Lecturer", 24) << "Seats\n";
    for (const OfferingInfo& o : offerings) {
        std::cout << "  " << padded(o.course.code(), 10) << padded(o.course.title(), 36)
                  << padded(credits(o.course.credits()), 7) << padded(orDash(o.lecturerName), 24)
                  << o.enrolled << "/" << o.offering.capacity()
                  << (o.seatsLeft() == 0 ? " FULL" : "") << "\n";
    }
}

void AcademicsMenu::printCourses(const std::vector<RegisteredCourse>& courses, bool showSemester) {
    if (courses.empty()) {
        std::cout << "  No courses.\n";
        return;
    }
    double total = 0;
    for (const RegisteredCourse& c : courses) {
        std::cout << "  " << padded(c.course.code(), 10) << padded(c.course.title(), 36)
                  << padded(credits(c.course.credits()), 6) << padded(orDash(c.lecturerName), 24)
                  << (showSemester ? c.semesterName : "") << "\n";
        total += c.course.credits();
    }
    std::cout << "  Total units: " << credits(total) << "\n";
}

// ---- catalogue (any role) ---------------------------------------------

void AcademicsMenu::showCatalogue() {
    Semester current = services_.academics().currentSemester(session_);
    Console::printHeader("Course catalogue: " + current.name());
    printOfferings(services_.academics().offeringsIn(session_, current.name()));
}

void AcademicsMenu::listDepartments() {
    Console::printHeader("Departments");
    for (const Department& d : services_.academics().listDepartments(session_)) {
        std::cout << "  " << padded(d.code(), 10) << d.name() << "\n";
    }
}

void AcademicsMenu::addDepartment() {
    Console::printHeader("Add a department");
    Department department;
    department.setCode(Console::readRequired("Code, e.g. CSIS: "));
    department.setName(Console::readRequired("Name: "));
    department = services_.academics().addDepartment(session_, department);
    Console::printSuccess("Department " + department.code() + " added.");
}

void AcademicsMenu::listProgrammes() {
    Console::printHeader("Programmes");
    for (const Programme& p : services_.academics().listProgrammes(session_)) {
        std::cout << "  " << padded(p.code(), 10) << padded(p.name(), 40) << p.durationYears()
                  << " years, " << credits(p.creditsRequired()) << " units\n";
    }
}

void AcademicsMenu::addProgramme() {
    Console::printHeader("Add a programme");
    Programme programme;
    programme.setCode(Console::readRequired("Code, e.g. BSC-CS: "));
    programme.setName(Console::readRequired("Name, e.g. BSc Computer Science: "));
    programme.setDepartmentId(askDepartmentId("Department code: "));
    programme.setDurationYears(Console::readInt("Duration in years (1-8): ", 1, 8));
    programme.setCreditsRequired(readCredits("Units needed to graduate, e.g. 33.5: "));
    programme = services_.academics().addProgramme(session_, programme);
    Console::printSuccess("Programme " + programme.code() + " added.");
}

void AcademicsMenu::listCourses() {
    Console::printHeader("Courses");
    for (const Course& c : services_.academics().listCourses(session_, true)) {
        std::cout << "  " << padded(c.code(), 10) << padded(c.title(), 40) << credits(c.credits())
                  << " units" << activeMark(c.isActive()) << "\n";
    }
}

void AcademicsMenu::addCourse() {
    Console::printHeader("Add a course");
    Course course;
    course.setCode(Console::readRequired("Code, e.g. CS313: "));
    course.setTitle(Console::readRequired("Title: "));
    course.setCredits(readCredits("Units, e.g. 1.0 or 0.5: "));
    course.setDepartmentId(askDepartmentId("Department code: "));
    course = services_.academics().addCourse(session_, course);
    Console::printSuccess("Course " + course.code() + " added.");
}

void AcademicsMenu::editCourse() {
    Console::printHeader("Edit a course");
    Course course =
        services_.academics().getCourse(session_, Console::readRequired("Course code: "));
    std::cout << "  Press Enter to keep a value.\n";
    course.setTitle(Console::readOrKeep("Title", course.title()));
    std::string units = Console::readLine("Units [" + credits(course.credits()) + "]: ");
    if (!units.empty()) {
        try {
            course.setCredits(std::stod(units));
        } catch (const std::exception&) {
            throw ValidationError("Units must be a number, e.g. 1.0 or 0.5.");
        }
    }
    std::string department = Console::readLine("Department code [keep]: ");
    if (!department.empty()) {
        course.setDepartmentId(
            services_.academics().getDepartment(session_, department).departmentId());
    }
    services_.academics().updateCourse(session_, course);
    Console::printSuccess("Course " + course.code() + " saved.");
}

void AcademicsMenu::switchCourse() {
    Console::printHeader("Switch a course on or off");
    Course course =
        services_.academics().getCourse(session_, Console::readRequired("Course code: "));
    bool turnOn = !course.isActive();
    std::string question = course.code() + " is " + (turnOn ? "off" : "on") + ". Switch it " +
                           (turnOn ? "on" : "off") + "?";
    if (!Console::confirm(question)) {
        return;
    }
    services_.academics().setCourseActive(session_, course.code(), turnOn);
    Console::printSuccess(course.code() + " switched " + (turnOn ? "on." : "off."));
}

// ---- semesters --------------------------------------------------------

void AcademicsMenu::listSemesters() {
    Console::printHeader("Semesters");
    for (const Semester& s : services_.academics().listSemesters(session_)) {
        std::cout << "  " << padded(s.name(), 16) << s.startDate() << " to " << s.endDate()
                  << (s.isCurrent() ? "  <- current" : "") << "\n";
    }
}

void AcademicsMenu::addSemester() {
    Console::printHeader("Add a semester");
    Semester semester;
    semester.setName(Console::readRequired("Name, e.g. Spring 2027: "));
    semester.setStartDate(Console::readDate("Start date (YYYY-MM-DD): ", false));
    semester.setEndDate(Console::readDate("End date (YYYY-MM-DD): ", false));
    semester = services_.academics().addSemester(session_, semester);
    Console::printSuccess("Semester " + semester.name() +
                          " added. Use 'Set the current semester' to open it.");
}

void AcademicsMenu::setCurrentSemester() {
    Console::printHeader("Set the current semester");
    std::string name = Console::readRequired("Semester name: ");
    if (!Console::confirm("Students will register in " + name + " from now on. Continue?")) {
        return;
    }
    services_.academics().setCurrentSemester(session_, name);
    Console::printSuccess(name + " is now the current semester.");
}

// ---- offerings --------------------------------------------------------

void AcademicsMenu::listOfferings() {
    std::string semester = askSemester();
    Console::printHeader("Offerings: " + semester);
    printOfferings(services_.academics().offeringsIn(session_, semester));
}

void AcademicsMenu::createOffering() {
    Console::printHeader("Offer a course in a semester");
    std::string code = Console::readRequired("Course code: ");
    std::string semester = askSemester();
    int capacity = Console::readInt("Capacity (seats): ", 1, 1000);
    OfferingInfo info = services_.academics().createOffering(session_, code, semester, capacity);
    Console::printSuccess(info.course.code() + " is offered in " + info.semesterName + " with " +
                          std::to_string(capacity) + " seats.");
    if (Console::confirm("Assign a lecturer now?")) {
        std::string staff = Console::readRequired("Lecturer staff number, e.g. FAC0001: ");
        services_.academics().assignLecturer(session_, code, semester, staff);
        Console::printSuccess("Lecturer assigned.");
    }
}

void AcademicsMenu::assignLecturer() {
    Console::printHeader("Assign a lecturer");
    std::string code = Console::readRequired("Course code: ");
    std::string semester = askSemester();
    std::string staff = Console::readRequired("Lecturer staff number, e.g. FAC0001: ");
    services_.academics().assignLecturer(session_, code, semester, staff);
    OfferingInfo info = services_.academics().getOffering(session_, code, semester);
    Console::printSuccess(info.lecturerName + " teaches " + info.course.code() + " in " +
                          info.semesterName + ".");
}

void AcademicsMenu::changeCapacity() {
    Console::printHeader("Change capacity");
    std::string code = Console::readRequired("Course code: ");
    std::string semester = askSemester();
    OfferingInfo info = services_.academics().getOffering(session_, code, semester);
    std::cout << "  Now " << info.offering.capacity() << " seats, " << info.enrolled
              << " registered.\n";
    int capacity = Console::readInt("New capacity: ", 1, 1000);
    services_.academics().setCapacity(session_, code, semester, capacity);
    Console::printSuccess("Capacity saved.");
}

void AcademicsMenu::cancelOffering() {
    Console::printHeader("Cancel an offering");
    std::string code = Console::readRequired("Course code: ");
    std::string semester = askSemester();
    if (!Console::confirm("Cancel " + normaliseCode(code) + " in " + semester + "?")) {
        return;
    }
    services_.academics().cancelOffering(session_, code, semester);
    Console::printSuccess("Offering cancelled.");
}

// ---- registration (admin) ---------------------------------------------

void AcademicsMenu::registerStudent() {
    Console::printHeader("Register a student for a course");
    int studentId = askStudent();
    std::string code = Console::readRequired("Course code: ");
    services_.registration().registerForCourse(session_, studentId, code);
    Console::printSuccess("Registered for " + normaliseCode(code) + ".");
}

void AcademicsMenu::dropForStudent() {
    Console::printHeader("Drop a course for a student");
    int studentId = askStudent();
    std::string code = Console::readRequired("Course code: ");
    if (!Console::confirm("Drop " + normaliseCode(code) + "?")) {
        return;
    }
    services_.registration().dropCourse(session_, studentId, code);
    Console::printSuccess("Dropped " + normaliseCode(code) + ".");
}

void AcademicsMenu::studentCourses() {
    Console::printHeader("A student's courses");
    int studentId = askStudent();
    bool all = Console::confirm("Show every semester (n = this semester only)?");
    printCourses(services_.registration().coursesOf(session_, studentId, !all), all);
}

void AcademicsMenu::classList() { printClassList(Console::readRequired("Course code: ")); }

void AcademicsMenu::printClassList(const std::string& code) {
    Console::printHeader("Class list: " + normaliseCode(code));
    std::vector<ClassListEntry> students = services_.registration().classList(session_, code);
    if (students.empty()) {
        std::cout << "  Nobody is registered yet.\n";
        return;
    }
    int number = 1;
    for (const ClassListEntry& entry : students) {
        std::cout << "  " << padded(std::to_string(number++) + ".", 5)
                  << padded(entry.student.indexNumber(), 11)
                  << padded(entry.student.lastName() + ", " + entry.student.firstName(), 30)
                  << entry.student.schoolEmail() << "\n";
    }
    std::cout << "  " << students.size() << " students\n";
}

// ---- lecturer ---------------------------------------------------------

void AcademicsMenu::myClassLists() {
    Console::printHeader("My courses this semester");
    std::vector<OfferingInfo> teaching = services_.academics().myTeaching(session_);
    if (teaching.empty()) {
        std::cout << "  You are not teaching any course this semester.\n";
        return;
    }
    printOfferings(teaching);
    std::string code = Console::readLine("Course code for its class list (Enter = back): ");
    if (!code.empty()) {
        printClassList(code);
    }
}

// ---- student ----------------------------------------------------------

void AcademicsMenu::showMyCourses() {
    Console::printHeader("My courses this semester");
    printCourses(services_.registration().coursesOf(session_, session_.personId, true), false);
}

void AcademicsMenu::registerMyself() {
    showCatalogue();
    std::string code = Console::readLine("Course code to register (Enter = back): ");
    if (code.empty()) {
        return;
    }
    services_.registration().registerForCourse(session_, session_.personId, code);
    Console::printSuccess("You are registered for " + normaliseCode(code) + ".");
}

void AcademicsMenu::dropMyself() {
    showMyCourses();
    std::string code = Console::readLine("Course code to drop (Enter = back): ");
    if (code.empty()) {
        return;
    }
    if (!Console::confirm("Drop " + normaliseCode(code) + "?")) {
        return;
    }
    services_.registration().dropCourse(session_, session_.personId, code);
    Console::printSuccess("You dropped " + normaliseCode(code) + ".");
}

} // namespace cli
} // namespace uarms
