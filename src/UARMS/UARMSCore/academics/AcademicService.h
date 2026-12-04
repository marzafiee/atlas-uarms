#pragma once
// Departments, programmes, courses, semesters and course offerings.
// Every method checks the session first. Users name things by code or
// name (CSIS, BSC-CS, CS313, "Fall 2026", FAC0001), never by database id.
// Owner: Suzie.

#include "../common/Session.h"
#include "../people/IAuditLog.h"
#include "../people/IFacultyRepository.h"
#include "ICourseRepository.h"
#include "IDepartmentRepository.h"
#include "IEnrollmentRepository.h"
#include "IOfferingRepository.h"
#include "IProgrammeRepository.h"
#include "ISemesterRepository.h"

#include <string>
#include <vector>

namespace uarms {

// One offering with everything a screen shows about it.
struct OfferingInfo {
    CourseOffering offering;
    Course course;
    std::string semesterName;
    std::string lecturerName;        // "Dr. Kofi Adjei", or "" if none yet
    std::string lecturerStaffNumber; // "FAC0001", or ""
    int enrolled = 0;                // ENROLLED students

    int seatsLeft() const { return offering.seatsLeft(enrolled); }
};

class AcademicService {
public:
    AcademicService(IDepartmentRepository& departments, IProgrammeRepository& programmes,
                    ICourseRepository& courses, ISemesterRepository& semesters,
                    IOfferingRepository& offerings, IEnrollmentRepository& enrollments,
                    IFacultyRepository& faculty, IAuditLog& audit);

    // ---- Departments ----
    std::vector<Department> listDepartments(const Session& session);
    Department getDepartment(const Session& session, const std::string& code);
    // Admin. Returns it with its new id.
    Department addDepartment(const Session& session, Department department);

    // ---- Programmes ----
    std::vector<Programme> listProgrammes(const Session& session);
    Programme getProgramme(const Session& session, const std::string& code);
    // Admin. The department must exist and be active.
    Programme addProgramme(const Session& session, Programme programme);

    // ---- Courses ----
    // Active courses, or all of them with includeInactive (admin screens).
    std::vector<Course> listCourses(const Session& session, bool includeInactive = false);
    Course getCourse(const Session& session, const std::string& code);
    // Admin. The department must exist and be active.
    Course addCourse(const Session& session, Course course);
    // Admin. Saves title, credits and department. The code never changes.
    void updateCourse(const Session& session, const Course& course);
    // Admin. We never delete courses. A course cannot be switched off while
    // it has an active offering in the current semester.
    void setCourseActive(const Session& session, const std::string& code, bool active);

    // ---- Semesters ----
    std::vector<Semester> listSemesters(const Session& session);
    // Throws NotFoundError if no semester is current.
    Semester currentSemester(const Session& session);
    Semester getSemester(const Session& session, const std::string& name);
    // Admin. A new semester is never current until setCurrentSemester().
    Semester addSemester(const Session& session, Semester semester);
    // Admin. Registration only happens in the current semester.
    void setCurrentSemester(const Session& session, const std::string& name);

    // ---- Offerings ----
    // Admin. One offering per course per semester. The course must be active.
    OfferingInfo createOffering(const Session& session, const std::string& courseCode,
                                const std::string& semesterName, int capacity);
    // Admin. staffNumber like "FAC0001". The lecturer must be active.
    void assignLecturer(const Session& session, const std::string& courseCode,
                        const std::string& semesterName, const std::string& staffNumber);
    // Admin. The new capacity cannot be below the students already registered.
    void setCapacity(const Session& session, const std::string& courseCode,
                     const std::string& semesterName, int capacity);
    // Admin. Switches an offering off. Only allowed while nobody is registered.
    void cancelOffering(const Session& session, const std::string& courseCode,
                        const std::string& semesterName);

    OfferingInfo getOffering(const Session& session, const std::string& courseCode,
                             const std::string& semesterName);
    // Active offerings in a semester, sorted by course code.
    std::vector<OfferingInfo> offeringsIn(const Session& session, const std::string& semesterName);
    // Lecturer: the offerings they teach this semester.
    std::vector<OfferingInfo> myTeaching(const Session& session);

private:
    Department requireDepartment(int departmentId);
    Course requireCourse(const std::string& code);
    Semester requireSemester(const std::string& name);
    CourseOffering requireOffering(const std::string& courseCode, const std::string& semesterName);
    OfferingInfo describe(const CourseOffering& offering, const std::string& semesterName);

    IDepartmentRepository& departments_;
    IProgrammeRepository& programmes_;
    ICourseRepository& courses_;
    ISemesterRepository& semesters_;
    IOfferingRepository& offerings_;
    IEnrollmentRepository& enrollments_;
    IFacultyRepository& faculty_;
    IAuditLog& audit_;
};

// "CS313", "  cs313 " -> "CS313". Codes are stored in capitals.
std::string normaliseCode(const std::string& code);

} // namespace uarms
