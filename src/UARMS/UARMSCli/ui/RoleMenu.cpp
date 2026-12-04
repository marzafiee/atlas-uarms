#include "RoleMenu.h"

#include "Console.h"
#include "common/Exceptions.h"

#include <iostream>

namespace uarms {
namespace cli {

namespace {

std::string orDash(const std::string& value) {
    return value.empty() ? "-" : value;
}

std::string idOrDash(int id) { return id == 0 ? "-" : std::to_string(id); }

void printPersonPart(const Person& person) {
    std::cout << "  Person ID      : " << person.personId() << "\n"
              << "  Name           : " << person.fullName() << "\n"
              << "  Preferred name : " << person.preferredName() << "\n"
              << "  Username       : " << person.username() << "\n"
              << "  School email   : " << person.schoolEmail() << "\n"
              << "  Phone          : " << orDash(person.phone()) << "\n"
              << "  Active         : " << (person.isActive() ? "yes" : "no")
              << "\n";
}

} // namespace

void RoleMenu::attempt(const std::function<void()>& action) {
    try {
        action();
    } catch (const UarmsException& e) {
        Console::printError(e.what());
    } catch (const std::exception& e) {
        Console::printError(std::string("Unexpected error: ") + e.what());
    }
}

void RoleMenu::printStudent(const Student& s) {
    printPersonPart(s);
    std::cout << "  Index number   : " << s.indexNumber() << "\n"
              << "  Date of birth  : " << s.dateOfBirth() << "\n"
              << "  Gender         : " << toString(s.gender()) << "\n"
              << "  Nationality    : " << s.nationality() << "\n"
              << "  Address        : " << orDash(s.address()) << "\n"
              << "  Personal email : " << orDash(s.personalEmail()) << "\n"
              << "  Guardian       : " << orDash(s.guardianName()) << " "
              << orDash(s.guardianPhone()) << "\n"
              << "  Previous school: " << orDash(s.previousSchool()) << "\n"
              << "  Entry qualif.  : " << orDash(s.entryQualification())
              << "\n"
              << "  Programme ID   : " << idOrDash(s.programmeId()) << "\n"
              << "  Admission year : " << s.admissionYear()
              << " (graduates " << s.graduationYear() << ")\n"
              << "  Status         : " << toString(s.status()) << "\n";
}

void RoleMenu::printFaculty(const Faculty& f) {
    printPersonPart(f);
    std::cout << "  Staff number   : " << f.staffNumber() << "\n"
              << "  Title          : " << orDash(f.title()) << "\n"
              << "  Academic rank  : " << f.academicRank() << "\n"
              << "  Department ID  : " << idOrDash(f.departmentId()) << "\n"
              << "  Specialization : " << orDash(f.specialization()) << "\n"
              << "  Office         : " << orDash(f.office()) << "\n";
}

void RoleMenu::printAdminStaff(const AdminStaff& a) {
    printPersonPart(a);
    std::cout << "  Staff number   : " << a.staffNumber() << "\n"
              << "  Job title      : " << a.jobTitle() << "\n"
              << "  Unit           : " << a.unit() << "\n"
              << "  Hire date      : " << orDash(a.hireDate()) << "\n"
              << "  Office         : " << orDash(a.office()) << "\n";
}

void RoleMenu::showMyProfile() {
    Console::printHeader("My profile");
    PeopleService& people = services_.people();
    switch (session_.role) {
    case Role::Student:
        printStudent(people.getStudent(session_, session_.personId));
        break;
    case Role::Faculty:
        printFaculty(people.getFaculty(session_, session_.personId));
        break;
    case Role::Admin:
        printAdminStaff(people.getAdminStaff(session_, session_.personId));
        break;
    }
}

void RoleMenu::updateMyContact() {
    Console::printHeader("Update my contact details");
    ContactDetails details;
    if (session_.role == Role::Student) {
        Student me = services_.people().getStudent(session_, session_.personId);
        details.phone = Console::readOrKeep("Phone", me.phone());
        details.address = Console::readOrKeep("Address", me.address());
        details.personalEmail =
            Console::readOrKeep("Personal email", me.personalEmail());
    } else {
        std::string phone =
            session_.role == Role::Faculty
                ? services_.people()
                      .getFaculty(session_, session_.personId)
                      .phone()
                : services_.people()
                      .getAdminStaff(session_, session_.personId)
                      .phone();
        details.phone = Console::readOrKeep("Phone", phone);
    }
    services_.people().updateMyContact(session_, details);
    Console::printSuccess("Contact details saved.");
}

void RoleMenu::changeMyPassword() {
    Console::printHeader("Change my password");
    std::string oldPassword = Console::readPassword("Current password: ");
    std::string newPassword =
        Console::readPassword("New password (8+ chars, a letter and a "
                              "number): ");
    std::string again = Console::readPassword("New password again: ");
    if (newPassword != again) {
        throw ValidationError("The two new passwords are different.");
    }
    services_.auth().changePassword(session_, oldPassword, newPassword);
    Console::printSuccess("Password changed.");
}

} // namespace cli
} // namespace uarms
