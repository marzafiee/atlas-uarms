#pragma once
// The admin's menu. Owner: Inez (people and accounts).
// Suzie and Favour: add one line each for your submenu (see show()).

#include "RoleMenu.h"

#include <memory>
#include <string>

namespace uarms {
namespace cli {

class AdminMenu : public RoleMenu {
  public:
    using RoleMenu::RoleMenu;
    void show() override;

  private:
    void createStudent();
    void createFaculty();
    void createAdminStaff();
    void findStudent();
    void searchStudents();
    void searchStaff(); // lecturers and admin staff
    void editStudent();
    void createLogin();
    void unlockAccount();
    void resetPassword();
    void deactivatePerson();
    void systemInfo();

    // Asks for an index number and loads that student.
    Student askForStudent();
    // Asks for an index number or a staff number (FAC0001, ADM0001) and
    // loads that person. Users never type the database person_id.
    std::unique_ptr<Person> askForPerson();
    // "Kofi Adjei (lecturer, username kofi.adjei)"
    static std::string describe(const Person& person);

    // Asks for the Person fields shared by everyone.
    static void readPersonFields(Person& person);
    static void printTemporaryPassword(const std::string& username,
                                       const std::string& password);
};

} // namespace cli
} // namespace uarms
