#include "RegistrationService.h"
#include "../common/AccessControl.h"
#include "../common/Exceptions.h"
#include "AcademicService.h" // normaliseCode

#include <algorithm>

namespace uarms {

RegistrationService::RegistrationService(ISemesterRepository& semesters,
                                         IOfferingRepository& offerings,
                                         IEnrollmentRepository& enrollments,
                                         ICourseRepository& courses, IStudentRepository& students,
                                         IFacultyRepository& faculty, IAuditLog& audit)
    : semesters_(semesters), offerings_(offerings), enrollments_(enrollments), courses_(courses),
      students_(students), faculty_(faculty), audit_(audit),
      rules_(semesters, offerings, enrollments) {}

// ---- helpers ----------------------------------------------------------

void RegistrationService::requireRegistrationRights(const Session& session, int studentId) {
    if (session.personId != 0 && session.personId == studentId) {
        AccessControl::require(session, Permission::RegisterSelf);
    } else {
        AccessControl::require(session, Permission::ManageRegistrations);
    }
}

Student RegistrationService::requireActiveStudent(int studentId) {
    std::optional<Student> student = students_.findById(studentId);
    if (!student) {
        throw NotFoundError("No student with that id.");
    }
    if (!student->isActive() || student->status() != StudentStatus::Active) {
        throw ValidationError(student->fullName() + " is not an active student (" +
                              toString(student->status()) + ").");
    }
    return *student;
}

CourseOffering RegistrationService::currentOffering(const std::string& courseCode) {
    const std::string code = normaliseCode(courseCode);
    std::optional<Course> course = courses_.findByCode(code);
    if (!course) {
        throw NotFoundError("No course with code " + code + ".");
    }
    std::optional<Semester> current = semesters_.findCurrent();
    if (!current) {
        throw ValidationError("Registration is closed: there is no current semester.");
    }
    std::optional<CourseOffering> offering =
        offerings_.find(course->courseId(), current->semesterId());
    if (!offering || !offering->isActive()) {
        throw NotFoundError(code + " is not offered in " + current->name() + ".");
    }
    return *offering;
}

// ---- registering ------------------------------------------------------

Enrollment RegistrationService::registerForCourse(const Session& session, int studentId,
                                                  const std::string& courseCode) {
    requireRegistrationRights(session, studentId);
    Student student = requireActiveStudent(studentId);
    CourseOffering offering = currentOffering(courseCode);

    Enrollment enrollment = rules_.registerStudent(student.personId(), offering.offeringId());
    audit_.record(session.accountId, "REGISTER", "enrollment", enrollment.enrollmentId(),
                  student.indexNumber() + " " + normaliseCode(courseCode));
    return enrollment;
}

Enrollment RegistrationService::dropCourse(const Session& session, int studentId,
                                           const std::string& courseCode) {
    requireRegistrationRights(session, studentId);
    std::optional<Student> student = students_.findById(studentId);
    if (!student) {
        throw NotFoundError("No student with that id.");
    }
    CourseOffering offering = currentOffering(courseCode);

    Enrollment enrollment = rules_.dropCourse(studentId, offering.offeringId());
    audit_.record(session.accountId, "DROP", "enrollment", enrollment.enrollmentId(),
                  student->indexNumber() + " " + normaliseCode(courseCode));
    return enrollment;
}

// ---- lists ------------------------------------------------------------

std::vector<RegisteredCourse> RegistrationService::coursesOf(const Session& session, int studentId,
                                                             bool currentOnly) {
    AccessControl::requireSelfOr(session, studentId, Permission::ManageRegistrations);
    std::optional<Semester> current = semesters_.findCurrent();
    if (currentOnly && !current) {
        return {};
    }

    std::vector<RegisteredCourse> result;
    for (const Enrollment& enrollment : enrollments_.forStudent(studentId)) {
        if (!enrollment.isEnrolled()) {
            continue;
        }
        std::optional<CourseOffering> offering = offerings_.findById(enrollment.offeringId());
        if (!offering) {
            continue;
        }
        if (currentOnly && offering->semesterId() != current->semesterId()) {
            continue;
        }
        RegisteredCourse line;
        line.enrollment = enrollment;
        if (std::optional<Course> course = courses_.findById(offering->courseId())) {
            line.course = *course;
        }
        if (std::optional<Semester> semester = semesters_.findById(offering->semesterId())) {
            line.semesterName = semester->name();
        }
        if (offering->lecturerId()) {
            if (std::optional<Faculty> lecturer = faculty_.findById(*offering->lecturerId())) {
                line.lecturerName = lecturer->title().empty()
                                        ? lecturer->fullName()
                                        : lecturer->title() + " " + lecturer->fullName();
            }
        }
        result.push_back(line);
    }
    std::sort(result.begin(), result.end(),
              [](const RegisteredCourse& a, const RegisteredCourse& b) {
                  return a.course.code() < b.course.code();
              });
    return result;
}

std::vector<ClassListEntry> RegistrationService::classList(const Session& session,
                                                           const std::string& courseCode) {
    AccessControl::require(session, Permission::ViewClassList);
    CourseOffering offering = currentOffering(courseCode);
    if (session.role != Role::Admin && !offering.isTaughtBy(session.personId)) {
        throw AccessDeniedError("You can only see class lists for courses you teach.");
    }

    std::vector<ClassListEntry> result;
    for (const Enrollment& enrollment : rules_.classList(offering.offeringId())) {
        if (std::optional<Student> student = students_.findById(enrollment.studentId())) {
            result.push_back({*student, enrollment});
        }
    }
    std::sort(result.begin(), result.end(), [](const ClassListEntry& a, const ClassListEntry& b) {
        if (a.student.lastName() != b.student.lastName()) {
            return a.student.lastName() < b.student.lastName();
        }
        return a.student.firstName() < b.student.firstName();
    });
    return result;
}

double RegistrationService::currentCredits(const Session& session, int studentId) {
    double total = 0;
    for (const RegisteredCourse& line : coursesOf(session, studentId, true)) {
        total += line.course.credits();
    }
    return total;
}

} // namespace uarms
