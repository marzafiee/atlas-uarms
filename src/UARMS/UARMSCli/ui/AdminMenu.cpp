#include "AdminMenu.h"

#include "AcademicsMenu.h"
#include "Console.h"
#include "RecordsMenu.h"
#include "common/DateTime.h"
#include "common/Exceptions.h"
#include "common/Validation.h"
#include "common/Version.h"
#include "db/DriverInfo.h"
#include "people/Argon2PasswordHasher.h"

#include <iostream>
#include <memory>

namespace uarms {
namespace cli {

namespace {

std::string orDash(const std::string& value) {
    return value.empty() ? "-" : value;
}

// Pads text with spaces (or cuts it) to width, for table columns.
std::string padded(std::string text, std::size_t width) {
    if (text.size() >= width) {
        text.resize(width - 1);
    }
    text.resize(width, ' ');
    return text;
}

// "Dr. Kofi Adjei", or just the name when there is no title.
std::string titledName(const Faculty& f) {
    return f.title().empty() ? f.fullName() : f.title() + " " + f.fullName();
}

} // namespace

void AdminMenu::show() {
    while (true) {
        Console::printHeader("Admin menu: " + session_.displayName);
        std::cout << "  People\n"
                  << "   1. Create a student\n"
                  << "   2. Create a lecturer (faculty)\n"
                  << "   3. Create an admin staff member\n"
                  << "   4. Find a student (index number)\n"
                  << "   5. Search students\n"
                  << "   6. Search staff (lecturers and admin)\n"
                  << "   7. Edit a student (index number)\n"
                  << "   8. Deactivate a person\n"
                  << "  Accounts\n"
                  << "   9. Create a login for an existing person\n"
                  << "  10. Unlock an account\n"
                  << "  11. Reset a password\n"
                  << "  Me\n"
                  << "  12. My profile\n"
                  << "  13. Update my phone\n"
                  << "  14. Change my password\n"
                  << "  15. System info\n"
                  << "  20. Academics (courses, offerings, registration)\n"
                  << "  30. Records (fees, transcripts, graduating list)\n"
                  << "   0. Log out\n";

        int choice = Console::readInt("Choose: ", 0, 99);
        switch (choice) {
        case 0:
            return;
        case 1:
            attempt([this] { createStudent(); });
            break;
        case 2:
            attempt([this] { createFaculty(); });
            break;
        case 3:
            attempt([this] { createAdminStaff(); });
            break;
        case 4:
            attempt([this] { findStudent(); });
            break;
        case 5:
            attempt([this] { searchStudents(); });
            break;
        case 6:
            attempt([this] { searchStaff(); });
            break;
        case 7:
            attempt([this] { editStudent(); });
            break;
        case 8:
            attempt([this] { deactivatePerson(); });
            break;
        case 9:
            attempt([this] { createLogin(); });
            break;
        case 10:
            attempt([this] { unlockAccount(); });
            break;
        case 11:
            attempt([this] { resetPassword(); });
            break;
        case 12:
            attempt([this] { showMyProfile(); });
            break;
        case 13:
            attempt([this] { updateMyContact(); });
            break;
        case 14:
            attempt([this] { changeMyPassword(); });
            break;
        case 15:
            attempt([this] { systemInfo(); });
            break;
        case 20:
            AcademicsMenu(services_, session_).show();
            break;
        case 30:
            RecordsMenu(services_, session_).show();
            break;
        default:
            Console::printError("Not a menu option.");
        }
    }
}

void AdminMenu::readPersonFields(Person& person) {
    person.setFirstName(Console::readRequired("First name: "));
    person.setMiddleName(Console::readLine("Middle name (Enter to skip): "));
    person.setLastName(Console::readRequired("Last name: "));
    person.setPreferredName(
        Console::readLine("Preferred name (Enter = first name): "));
    person.setPhone(Console::readLine("Phone (Enter to skip): "));
}

void AdminMenu::printTemporaryPassword(const std::string& username,
                                       const std::string& password) {
    std::cout << "  Username           : " << username << "\n"
              << "  Temporary password : " << password << "\n"
              << "  Give these to the person. They must choose a new "
                 "password at their first login.\n";
}

void AdminMenu::createStudent() {
    Console::printHeader("Create a student");
    Student student;
    readPersonFields(student);
    student.setDateOfBirth(
        Console::readDate("Date of birth (YYYY-MM-DD): ", false));
    int gender = Console::readInt("Gender (1 = Male, 2 = Female): ", 1, 2);
    student.setGender(gender == 1 ? Gender::Male : Gender::Female);
    std::string nationality =
        Console::readLine("Nationality (Enter = Ghanaian): ");
    student.setNationality(nationality.empty() ? "Ghanaian" : nationality);
    student.setAddress(Console::readLine("Address (Enter to skip): "));
    student.setPersonalEmail(
        Console::readLine("Personal email (Enter to skip): "));
    student.setGuardianName(
        Console::readLine("Guardian name (Enter to skip): "));
    student.setGuardianPhone(
        Console::readLine("Guardian phone (Enter to skip): "));
    student.setPreviousSchool(
        Console::readLine("Previous school (Enter to skip): "));
    student.setEntryQualification(
        Console::readLine("Entry qualification, e.g. WASSCE (Enter to "
                          "skip): "));
    student.setProgrammeId(
        Console::readInt("Programme ID (0 = not yet): ", 0, 1000000));
    int year = currentYear();
    student.setAdmissionYear(Console::readInt(
        "Admission year (" + std::to_string(year) + "): ", 2000, year + 1));

    Created<Student> created =
        services_.people().createStudent(session_, student);
    Console::printSuccess("Student saved.");
    std::cout << "  Index number       : " << created.person.indexNumber()
              << "\n  School email       : "
              << created.person.schoolEmail() << "\n";
    printTemporaryPassword(created.person.username(),
                           created.temporaryPassword);
}

void AdminMenu::createFaculty() {
    Console::printHeader("Create a lecturer");
    Faculty faculty;
    readPersonFields(faculty);
    faculty.setTitle(Console::readLine("Title, e.g. Dr. (Enter to skip): "));
    faculty.setAcademicRank(
        Console::readRequired("Academic rank, e.g. Lecturer: "));
    faculty.setDepartmentId(
        Console::readInt("Department ID (0 = not yet): ", 0, 1000000));
    faculty.setSpecialization(
        Console::readLine("Specialization (Enter to skip): "));
    faculty.setOffice(Console::readLine("Office (Enter to skip): "));

    Created<Faculty> created =
        services_.people().createFaculty(session_, faculty);
    Console::printSuccess("Lecturer saved with staff number " +
                          created.person.staffNumber() + ".");
    printTemporaryPassword(created.person.username(),
                           created.temporaryPassword);
}

void AdminMenu::createAdminStaff() {
    Console::printHeader("Create an admin staff member");
    AdminStaff staff;
    readPersonFields(staff);
    staff.setJobTitle(Console::readRequired("Job title, e.g. Registrar: "));
    staff.setUnit(Console::readRequired("Unit, e.g. Registry: "));
    staff.setHireDate(
        Console::readDate("Hire date YYYY-MM-DD (Enter to skip): ", true));
    staff.setOffice(Console::readLine("Office (Enter to skip): "));

    Created<AdminStaff> created =
        services_.people().createAdminStaff(session_, staff);
    Console::printSuccess("Admin staff saved with staff number " +
                          created.person.staffNumber() + ".");
    printTemporaryPassword(created.person.username(),
                           created.temporaryPassword);
}

Student AdminMenu::askForStudent() {
    std::string text = validation::trim(
        Console::readRequired("Index number (8 digits, e.g. 47152026): "));
    if (!validation::isDigits(text, 8)) {
        throw ValidationError("An index number has 8 digits, e.g. 47152026. "
                              "Use option 5 to search by name.");
    }
    return services_.people().getStudentByIndex(session_, text);
}

std::unique_ptr<Person> AdminMenu::askForPerson() {
    std::unique_ptr<Person> person = services_.people().findByNumber(
        session_,
        Console::readRequired("Index or staff number (e.g. 47152026, FAC0001, "
                              "ADM0001): "));
    std::cout << "  Found: " << describe(*person) << "\n";
    return person;
}

std::string AdminMenu::describe(const Person& person) {
    std::string kind = "admin staff";
    if (person.personType() == PersonType::Student) {
        kind = "student";
    } else if (person.personType() == PersonType::Faculty) {
        kind = "lecturer";
    }
    return person.fullName() + " (" + kind + ", username " +
           person.username() + ")";
}

void AdminMenu::findStudent() {
    Console::printHeader("Find a student");
    printStudent(askForStudent());
}

void AdminMenu::searchStudents() {
    Console::printHeader("Search students");
    std::string text =
        Console::readLine("Name, username or index (Enter = everyone): ");
    std::vector<Student> students =
        services_.people().searchStudents(session_, text, 50, 0);
    if (students.empty()) {
        std::cout << "  No students found.\n";
        return;
    }
    std::cout << "  Index     Name                          Username"
                 "             Status\n";
    for (const Student& s : students) {
        std::cout << "  " << s.indexNumber() << "  " << padded(s.fullName(), 30)
                  << padded(s.username(), 21) << toString(s.status())
                  << (s.isActive() ? "" : " (deactivated)") << "\n";
    }
    std::cout << "  " << students.size() << " shown (max 50).\n";
}

void AdminMenu::searchStaff() {
    Console::printHeader("Search staff");
    std::string text =
        Console::readLine("Name, username or staff number (Enter = all): ");
    std::vector<Faculty> lecturers =
        services_.people().searchFaculty(session_, text, 50, 0);
    std::vector<AdminStaff> admins =
        services_.people().searchAdminStaff(session_, text, 50, 0);
    if (lecturers.empty() && admins.empty()) {
        std::cout << "  No staff found.\n";
        return;
    }
    std::cout << "  Staff no  Name                          Username"
                 "             Role\n";
    for (const Faculty& f : lecturers) {
        std::cout << "  " << f.staffNumber() << "   "
                  << padded(titledName(f), 30)
                  << padded(f.username(), 21) << orDash(f.academicRank())
                  << (f.isActive() ? "" : " (deactivated)") << "\n";
    }
    for (const AdminStaff& a : admins) {
        std::cout << "  " << a.staffNumber() << "   " << padded(a.fullName(), 30)
                  << padded(a.username(), 21) << orDash(a.jobTitle())
                  << (a.isActive() ? "" : " (deactivated)") << "\n";
    }
}

void AdminMenu::editStudent() {
    Console::printHeader("Edit a student");
    Student s = askForStudent();
    std::cout << "  Editing " << s.fullName() << " (" << s.indexNumber()
              << ").\n";
    std::cout << "  Press Enter to keep the value in [brackets].\n";

    s.setFirstName(Console::readOrKeep("First name", s.firstName()));
    s.setMiddleName(Console::readOrKeep("Middle name", s.middleName()));
    s.setLastName(Console::readOrKeep("Last name", s.lastName()));
    s.setPreferredName(
        Console::readOrKeep("Preferred name", s.preferredName()));
    s.setPhone(Console::readOrKeep("Phone", s.phone()));
    s.setDateOfBirth(Console::readOrKeep("Date of birth", s.dateOfBirth()));
    s.setNationality(Console::readOrKeep("Nationality", s.nationality()));
    s.setAddress(Console::readOrKeep("Address", s.address()));
    s.setPersonalEmail(
        Console::readOrKeep("Personal email", s.personalEmail()));
    s.setGuardianName(Console::readOrKeep("Guardian name", s.guardianName()));
    s.setGuardianPhone(
        Console::readOrKeep("Guardian phone", s.guardianPhone()));
    s.setPreviousSchool(
        Console::readOrKeep("Previous school", s.previousSchool()));
    s.setEntryQualification(
        Console::readOrKeep("Entry qualification", s.entryQualification()));
    std::string programme = Console::readOrKeep(
        "Programme ID (0 = none)", std::to_string(s.programmeId()));
    try {
        s.setProgrammeId(std::stoi(programme));
    } catch (const std::exception&) {
        throw ValidationError("Programme ID must be a number.");
    }
    std::string status = Console::readOrKeep(
        "Status ACTIVE/SUSPENDED/WITHDRAWN/GRADUATED", toString(s.status()));
    s.setStatus(studentStatusFromString(validation::trim(status)));

    services_.people().updateStudent(session_, s);
    Console::printSuccess("Student updated.");
}

void AdminMenu::deactivatePerson() {
    Console::printHeader("Deactivate a person");
    std::cout << "  Records are never deleted. A deactivated person cannot "
                 "log in.\n";
    std::unique_ptr<Person> person = askForPerson();
    if (!Console::confirm("Deactivate " + person->fullName() + "?")) {
        return;
    }
    services_.people().deactivatePerson(session_, person->personId());
    Console::printSuccess("Person deactivated.");
}

void AdminMenu::createLogin() {
    Console::printHeader("Create a login for an existing person");
    std::cout << "  For people added without a login, e.g. the sample "
                 "people.\n  Find their number with option 5 or 6.\n";
    std::unique_ptr<Person> person = askForPerson();
    if (!Console::confirm("Create a login for " + person->fullName() + "?")) {
        return;
    }
    std::string temporary =
        services_.people().createLogin(session_, person->personId());
    Console::printSuccess("Login created.");
    printTemporaryPassword(person->username(), temporary);
}

void AdminMenu::unlockAccount() {
    Console::printHeader("Unlock an account");
    std::string username = Console::readRequired("Username: ");
    int accountId = services_.auth().accountIdFor(session_, username);
    services_.auth().unlockAccount(session_, accountId);
    Console::printSuccess("Account unlocked.");
}

void AdminMenu::resetPassword() {
    Console::printHeader("Reset a password");
    std::string username = Console::readRequired("Username: ");
    int accountId = services_.auth().accountIdFor(session_, username);
    if (!Console::confirm("Reset the password for " + username + "?")) {
        return;
    }
    std::string temporary =
        services_.auth().resetPassword(session_, accountId);
    Console::printSuccess("Password reset (account also unlocked).");
    printTemporaryPassword(username, temporary);
}

void AdminMenu::systemInfo() {
    Console::printHeader("System info");
    const data::Config& config = services_.database().config();
    std::cout << "  App version : " << version() << "\n"
              << "  MySQL       : " << services_.database().serverVersion()
              << " at " << config.host << ":" << config.port << ", database "
              << config.schema << ", user " << config.user << "\n"
              << "  libsodium   : "
              << data::Argon2PasswordHasher::libraryVersion()
              << " (Argon2id password hashing)\n"
              << "  Driver      : " << data::driverInfo() << "\n";
}

} // namespace cli
} // namespace uarms
