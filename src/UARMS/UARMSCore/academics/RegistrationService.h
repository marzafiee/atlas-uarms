#pragma once
// Registering for and dropping courses, and class lists.
// A student registers and drops only for themself; an admin can do it for
// any student. Courses are named by code (CS313) and always mean the
// offering in the current semester. Owner: Suzie.

#include "../common/Session.h"
#include "../people/IAuditLog.h"
#include "../people/IFacultyRepository.h"
#include "../people/IStudentRepository.h"
#include "ICourseRepository.h"
#include "RegistrationRules.h"

#include <string>
#include <vector>

namespace uarms {

// One line of "my courses".
struct RegisteredCourse {
    Enrollment enrollment;
    Course course;
    std::string semesterName;
    std::string lecturerName; // "" if none yet
};

// One line of a class list.
struct ClassListEntry {
    Student student;
    Enrollment enrollment;
};

class RegistrationService {
public:
    RegistrationService(ISemesterRepository& semesters, IOfferingRepository& offerings,
                        IEnrollmentRepository& enrollments, ICourseRepository& courses,
                        IStudentRepository& students, IFacultyRepository& faculty,
                        IAuditLog& audit);

    // studentId is students.person_id: session.personId for a student,
    // or the student an admin looked up by index number.
    // The student must be active (not suspended, withdrawn or graduated).
    Enrollment registerForCourse(const Session& session, int studentId,
                                 const std::string& courseCode);
    Enrollment dropCourse(const Session& session, int studentId, const std::string& courseCode);

    // A student's registered courses (own, or an admin). currentOnly limits
    // it to the current semester. Dropped courses are left out.
    std::vector<RegisteredCourse> coursesOf(const Session& session, int studentId,
                                            bool currentOnly = true);

    // Students registered in a course this semester, sorted by surname.
    // Admin, or the lecturer who teaches it.
    std::vector<ClassListEntry> classList(const Session& session, const std::string& courseCode);

    // Credits a student is registered for this semester.
    double currentCredits(const Session& session, int studentId);

private:
    void requireRegistrationRights(const Session& session, int studentId);
    Student requireActiveStudent(int studentId);
    // The current-semester offering of a course.
    CourseOffering currentOffering(const std::string& courseCode);

    ISemesterRepository& semesters_;
    IOfferingRepository& offerings_;
    IEnrollmentRepository& enrollments_;
    ICourseRepository& courses_;
    IStudentRepository& students_;
    IFacultyRepository& faculty_;
    IAuditLog& audit_;
    RegistrationRules rules_;
};

} // namespace uarms
