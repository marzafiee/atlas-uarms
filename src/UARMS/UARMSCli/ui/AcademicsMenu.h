#pragma once
// Academics screens. Owner: Suzie.
//   show()                : the admin's "20. Academics" submenu
//   showCatalogue()       : the course catalogue (any role)
//   studentRegistration() : a student's register / drop / my courses
//   myClassLists()        : a lecturer's class lists
// Users type codes (CS313, CSIS), semester names (Fall 2026), index
// numbers and staff numbers, never database ids.

#include "RoleMenu.h"

#include <string>

namespace uarms {
namespace cli {

class AcademicsMenu : public RoleMenu {
public:
    using RoleMenu::RoleMenu;

    void show() override;
    void showCatalogue();
    void studentRegistration();
    void myClassLists();

private:
    // Catalogue
    void listDepartments();
    void addDepartment();
    void listProgrammes();
    void addProgramme();
    void listCourses();
    void addCourse();
    void editCourse();
    void switchCourse();
    // Semesters
    void listSemesters();
    void addSemester();
    void setCurrentSemester();
    // Offerings
    void listOfferings();
    void createOffering();
    void assignLecturer();
    void changeCapacity();
    void cancelOffering();
    // Registration (admin, for any student)
    void registerStudent();
    void dropForStudent();
    void studentCourses();
    void classList();

    // Student
    void showMyCourses();
    void registerMyself();
    void dropMyself();

    // Asks for a semester name. Enter = the current semester.
    std::string askSemester();
    // Asks for an index number and returns that student's person_id.
    int askStudent();
    // Asks for a department code and returns its department_id.
    int askDepartmentId(const std::string& prompt);
    // Credits like 1.0 or 0.5.
    static double readCredits(const std::string& prompt);

    // Admin: any course. Lecturer: only a course they teach.
    void printClassList(const std::string& courseCode);
    void printOfferings(const std::vector<OfferingInfo>& offerings);
    void printCourses(const std::vector<RegisteredCourse>& courses, bool showSemester);
};

} // namespace cli
} // namespace uarms
