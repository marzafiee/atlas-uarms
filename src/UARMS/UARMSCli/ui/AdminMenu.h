#pragma once
// The admin's menu. Owner: Inez (people and accounts).
// Suzie and Favour: add one line each for your submenu (see show()).

#include "RoleMenu.h"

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
    void searchFaculty();
    void editStudent();
    void createLogin();
    void unlockAccount();
    void resetPassword();
    void deactivatePerson();
    void systemInfo();

    // Asks for an index number or a person ID and loads that student.
    Student askForStudent();

    // Asks for the Person fields shared by everyone.
    static void readPersonFields(Person& person);
    static void printTemporaryPassword(const std::string& username,
                                       const std::string& password);
};

} // namespace cli
} // namespace uarms
