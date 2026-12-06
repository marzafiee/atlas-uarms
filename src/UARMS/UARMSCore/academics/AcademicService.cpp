#include "AcademicService.h"
#include "../common/AccessControl.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"

#include <algorithm>

namespace uarms {

std::string normaliseCode(const std::string& code) {
    return validation::toUpper(validation::trim(code));
}

AcademicService::AcademicService(IDepartmentRepository& departments,
                                 IProgrammeRepository& programmes, ICourseRepository& courses,
                                 ISemesterRepository& semesters, IOfferingRepository& offerings,
                                 IEnrollmentRepository& enrollments, IFacultyRepository& faculty,
                                 IAuditLog& audit)
    : departments_(departments), programmes_(programmes), courses_(courses), semesters_(semesters),
      offerings_(offerings), enrollments_(enrollments), faculty_(faculty), audit_(audit) {}

// ---- helpers ----------------------------------------------------------

Department AcademicService::requireDepartment(int departmentId) {
    std::optional<Department> department = departments_.findById(departmentId);
    if (!department || !department->isActive()) {
        throw ValidationError("Choose an active department.");
    }
    return *department;
}

Course AcademicService::requireCourse(const std::string& code) {
    std::optional<Course> course = courses_.findByCode(normaliseCode(code));
    if (!course) {
        throw NotFoundError("No course with code " + normaliseCode(code) + ".");
    }
    return *course;
}

Semester AcademicService::requireSemester(const std::string& name) {
    std::optional<Semester> semester = semesters_.findByName(validation::trim(name));
    if (!semester) {
        throw NotFoundError("No semester called \"" + validation::trim(name) + "\".");
    }
    return *semester;
}

CourseOffering AcademicService::requireOffering(const std::string& courseCode,
                                                const std::string& semesterName) {
    Course course = requireCourse(courseCode);
    Semester semester = requireSemester(semesterName);
    std::optional<CourseOffering> offering =
        offerings_.find(course.courseId(), semester.semesterId());
    if (!offering) {
        throw NotFoundError(course.code() + " is not offered in " + semester.name() + ".");
    }
    return *offering;
}

OfferingInfo AcademicService::describe(const CourseOffering& offering,
                                       const std::string& semesterName) {
    OfferingInfo info;
    info.offering = offering;
    info.semesterName = semesterName;
    if (std::optional<Course> course = courses_.findById(offering.courseId())) {
        info.course = *course;
    }
    if (offering.lecturerId()) {
        if (std::optional<Faculty> lecturer = faculty_.findById(*offering.lecturerId())) {
            info.lecturerName = lecturer->title().empty()
                                    ? lecturer->fullName()
                                    : lecturer->title() + " " + lecturer->fullName();
            info.lecturerStaffNumber = lecturer->staffNumber();
        }
    }
    info.enrolled = enrollments_.countFor(offering.offeringId());
    return info;
}

// ---- Departments ------------------------------------------------------

std::vector<Department> AcademicService::listDepartments(const Session& session) {
    AccessControl::require(session, Permission::ViewCatalogue);
    return departments_.findAll();
}

Department AcademicService::getDepartment(const Session& session, const std::string& code) {
    AccessControl::require(session, Permission::ViewCatalogue);
    std::optional<Department> department = departments_.findByCode(normaliseCode(code));
    if (!department) {
        throw NotFoundError("No department with code " + normaliseCode(code) + ".");
    }
    return *department;
}

Department AcademicService::addDepartment(const Session& session, Department department) {
    AccessControl::require(session, Permission::ManageAcademics);
    department.setCode(normaliseCode(department.code()));
    department.setName(validation::trim(department.name()));
    department.setActive(true);
    department.validate();
    if (departments_.findByCode(department.code())) {
        throw ValidationError("Department code " + department.code() + " is already used.");
    }
    departments_.add(department);
    audit_.record(session.accountId, "CREATE", "department", department.departmentId(),
                  department.code());
    return department;
}

// ---- Programmes -------------------------------------------------------

std::vector<Programme> AcademicService::listProgrammes(const Session& session) {
    AccessControl::require(session, Permission::ViewCatalogue);
    return programmes_.findAll();
}

Programme AcademicService::getProgramme(const Session& session, const std::string& code) {
    AccessControl::require(session, Permission::ViewCatalogue);
    std::optional<Programme> programme = programmes_.findByCode(normaliseCode(code));
    if (!programme) {
        throw NotFoundError("No programme with code " + normaliseCode(code) + ".");
    }
    return *programme;
}

Programme AcademicService::addProgramme(const Session& session, Programme programme) {
    AccessControl::require(session, Permission::ManageAcademics);
    programme.setCode(normaliseCode(programme.code()));
    programme.setName(validation::trim(programme.name()));
    programme.setActive(true);
    programme.validate();
    requireDepartment(programme.departmentId());
    if (programmes_.findByCode(programme.code())) {
        throw ValidationError("Programme code " + programme.code() + " is already used.");
    }
    programmes_.add(programme);
    audit_.record(session.accountId, "CREATE", "programme", programme.programmeId(),
                  programme.code());
    return programme;
}

// ---- Courses ----------------------------------------------------------

std::vector<Course> AcademicService::listCourses(const Session& session, bool includeInactive) {
    AccessControl::require(session, Permission::ViewCatalogue);
    if (includeInactive) {
        AccessControl::require(session, Permission::ManageAcademics);
    }
    return courses_.findAll(!includeInactive);
}

Course AcademicService::getCourse(const Session& session, const std::string& code) {
    AccessControl::require(session, Permission::ViewCatalogue);
    return requireCourse(code);
}

Course AcademicService::addCourse(const Session& session, Course course) {
    AccessControl::require(session, Permission::ManageAcademics);
    course.setCode(normaliseCode(course.code()));
    course.setTitle(validation::trim(course.title()));
    course.setActive(true);
    course.validate();
    requireDepartment(course.departmentId());
    if (courses_.findByCode(course.code())) {
        throw ValidationError("Course code " + course.code() + " is already used.");
    }
    courses_.add(course);
    audit_.record(session.accountId, "CREATE", "course", course.courseId(), course.code());
    return course;
}

void AcademicService::updateCourse(const Session& session, const Course& course) {
    AccessControl::require(session, Permission::ManageAcademics);
    std::optional<Course> saved = courses_.findById(course.courseId());
    if (!saved) {
        throw NotFoundError("That course does not exist.");
    }
    Course updated = *saved; // the code and active flag stay as saved
    updated.setTitle(validation::trim(course.title()));
    updated.setCredits(course.credits());
    updated.setDepartmentId(course.departmentId());
    updated.validate();
    if (updated.departmentId() != saved->departmentId()) {
        requireDepartment(updated.departmentId());
    }
    courses_.update(updated);
    audit_.record(session.accountId, "UPDATE", "course", updated.courseId(), updated.code());
}

void AcademicService::setCourseActive(const Session& session, const std::string& code,
                                      bool active) {
    AccessControl::require(session, Permission::ManageAcademics);
    Course course = requireCourse(code);
    if (!active) {
        std::optional<Semester> current = semesters_.findCurrent();
        if (current) {
            std::optional<CourseOffering> offering =
                offerings_.find(course.courseId(), current->semesterId());
            if (offering && offering->isActive()) {
                throw ValidationError(course.code() + " is offered in " + current->name() +
                                      ". Cancel that offering first.");
            }
        }
    }
    course.setActive(active);
    courses_.update(course);
    audit_.record(session.accountId, active ? "ACTIVATE" : "DEACTIVATE", "course",
                  course.courseId(), course.code());
}

// ---- Semesters --------------------------------------------------------

std::vector<Semester> AcademicService::listSemesters(const Session& session) {
    AccessControl::require(session, Permission::ViewCatalogue);
    return semesters_.findAll();
}

Semester AcademicService::currentSemester(const Session& session) {
    AccessControl::require(session, Permission::ViewCatalogue);
    std::optional<Semester> current = semesters_.findCurrent();
    if (!current) {
        throw NotFoundError("No semester is set as current. An admin must set one.");
    }
    return *current;
}

Semester AcademicService::getSemester(const Session& session, const std::string& name) {
    AccessControl::require(session, Permission::ViewCatalogue);
    return requireSemester(name);
}

Semester AcademicService::addSemester(const Session& session, Semester semester) {
    AccessControl::require(session, Permission::ManageAcademics);
    semester.setName(validation::trim(semester.name()));
    semester.setCurrent(false);
    semester.setActive(true);
    semester.validate();
    if (semesters_.findByName(semester.name())) {
        throw ValidationError("A semester called \"" + semester.name() + "\" already exists.");
    }
    semesters_.add(semester);
    audit_.record(session.accountId, "CREATE", "semester", semester.semesterId(), semester.name());
    return semester;
}

void AcademicService::setCurrentSemester(const Session& session, const std::string& name) {
    AccessControl::require(session, Permission::ManageAcademics);
    Semester semester = requireSemester(name);
    if (!semester.isActive()) {
        throw ValidationError(semester.name() + " is switched off.");
    }
    semesters_.setCurrent(semester.semesterId());
    audit_.record(session.accountId, "SET_CURRENT", "semester", semester.semesterId(),
                  semester.name());
}

// ---- Offerings --------------------------------------------------------

OfferingInfo AcademicService::createOffering(const Session& session, const std::string& courseCode,
                                             const std::string& semesterName, int capacity) {
    AccessControl::require(session, Permission::ManageAcademics);
    Course course = requireCourse(courseCode);
    Semester semester = requireSemester(semesterName);
    if (!course.isActive()) {
        throw ValidationError(course.code() + " is switched off.");
    }
    if (!semester.isActive()) {
        throw ValidationError(semester.name() + " is switched off.");
    }

    std::optional<CourseOffering> existing =
        offerings_.find(course.courseId(), semester.semesterId());
    if (existing && existing->isActive()) {
        throw ValidationError(course.code() + " is already offered in " + semester.name() + ".");
    }

    CourseOffering offering(0, course.courseId(), semester.semesterId(), capacity);
    offering.validate();
    if (existing) {
        // Cancelled earlier: switch the same row back on (one row per
        // course per semester in MySQL).
        offering = *existing;
        offering.setCapacity(capacity);
        offering.setActive(true);
        offerings_.update(offering);
    } else {
        offerings_.add(offering);
    }
    audit_.record(session.accountId, "CREATE", "course_offering", offering.offeringId(),
                  course.code() + " " + semester.name());
    return describe(offering, semester.name());
}

void AcademicService::assignLecturer(const Session& session, const std::string& courseCode,
                                     const std::string& semesterName,
                                     const std::string& staffNumber) {
    AccessControl::require(session, Permission::ManageAcademics);
    CourseOffering offering = requireOffering(courseCode, semesterName);
    std::optional<Faculty> lecturer = faculty_.findByStaffNumber(normaliseCode(staffNumber));
    if (!lecturer) {
        throw NotFoundError("No lecturer with staff number " + normaliseCode(staffNumber) + ".");
    }
    if (!lecturer->isActive()) {
        throw ValidationError(lecturer->fullName() + " is deactivated.");
    }
    offering.assignLecturer(lecturer->personId());
    offerings_.update(offering);
    audit_.record(session.accountId, "ASSIGN_LECTURER", "course_offering", offering.offeringId(),
                  lecturer->staffNumber());
}

void AcademicService::setCapacity(const Session& session, const std::string& courseCode,
                                  const std::string& semesterName, int capacity) {
    AccessControl::require(session, Permission::ManageAcademics);
    CourseOffering offering = requireOffering(courseCode, semesterName);
    const int enrolled = enrollments_.countFor(offering.offeringId());
    if (capacity < enrolled) {
        throw ValidationError("Capacity cannot be below the " + std::to_string(enrolled) +
                              " students already registered.");
    }
    offering.setCapacity(capacity);
    offering.validate();
    offerings_.update(offering);
    audit_.record(session.accountId, "UPDATE", "course_offering", offering.offeringId(),
                  "capacity " + std::to_string(capacity));
}

void AcademicService::cancelOffering(const Session& session, const std::string& courseCode,
                                     const std::string& semesterName) {
    AccessControl::require(session, Permission::ManageAcademics);
    CourseOffering offering = requireOffering(courseCode, semesterName);
    const int enrolled = enrollments_.countFor(offering.offeringId());
    if (enrolled > 0) {
        throw ValidationError(std::to_string(enrolled) +
                              " students are registered. They must drop it first.");
    }
    offering.setActive(false);
    offerings_.update(offering);
    audit_.record(session.accountId, "DEACTIVATE", "course_offering", offering.offeringId(),
                  normaliseCode(courseCode));
}

OfferingInfo AcademicService::getOffering(const Session& session, const std::string& courseCode,
                                          const std::string& semesterName) {
    AccessControl::require(session, Permission::ViewCatalogue);
    CourseOffering offering = requireOffering(courseCode, semesterName);
    return describe(offering, validation::trim(semesterName));
}

std::vector<OfferingInfo> AcademicService::offeringsIn(const Session& session,
                                                       const std::string& semesterName) {
    AccessControl::require(session, Permission::ViewCatalogue);
    Semester semester = requireSemester(semesterName);
    std::vector<OfferingInfo> result;
    for (const CourseOffering& offering : offerings_.forSemester(semester.semesterId())) {
        if (offering.isActive()) {
            result.push_back(describe(offering, semester.name()));
        }
    }
    std::sort(result.begin(), result.end(), [](const OfferingInfo& a, const OfferingInfo& b) {
        return a.course.code() < b.course.code();
    });
    return result;
}

std::vector<OfferingInfo> AcademicService::myTeaching(const Session& session) {
    AccessControl::require(session, Permission::ViewClassList);
    std::optional<Semester> current = semesters_.findCurrent();
    if (!current) {
        return {};
    }
    std::vector<OfferingInfo> result;
    for (const CourseOffering& offering :
         offerings_.forLecturer(session.personId, current->semesterId())) {
        if (offering.isActive()) {
            result.push_back(describe(offering, current->name()));
        }
    }
    return result;
}

} // namespace uarms
