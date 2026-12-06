#include "GradingService.h"
#include "../common/AccessControl.h"
#include "../common/Exceptions.h"
#include "../common/Validation.h"
#include "Money.h"

#include <algorithm>

namespace uarms {

GradingService::GradingService(IGradeRepository& grades, IEnrollmentRepository& enrollments,
                               IOfferingRepository& offerings, ICourseRepository& courses,
                               ISemesterRepository& semesters, IStudentRepository& students,
                               IAuditLog& audit)
    : grades_(grades), enrollments_(enrollments), offerings_(offerings), courses_(courses),
      semesters_(semesters), students_(students), audit_(audit) {}

void GradingService::requireTeaches(const Session& session, const CourseOffering& offering) {
    if (!offering.isTaughtBy(session.personId)) {
        throw AccessDeniedError("You can only grade courses you teach.");
    }
}

GradingService::OfferingRef GradingService::findOffering(const std::string& courseCode,
                                                         const std::string& semesterName) {
    const std::string code = validation::toUpper(validation::trim(courseCode));
    std::optional<Course> course = courses_.findByCode(code);
    if (!course) {
        throw NotFoundError("There is no course " + code + ".");
    }
    const std::string name = validation::trim(semesterName);
    std::optional<Semester> semester =
        name.empty() ? semesters_.findCurrent() : semesters_.findByName(name);
    if (!semester) {
        throw NotFoundError(name.empty() ? "There is no current semester."
                                         : "There is no semester called " + name + ".");
    }
    std::optional<CourseOffering> offering =
        offerings_.find(course->courseId(), semester->semesterId());
    if (!offering) {
        throw NotFoundError(code + " is not offered in " + semester->name() + ".");
    }
    return {*offering, *course, *semester};
}

void GradingService::enterGrade(const Session& session, int enrollmentId, double score) {
    AccessControl::require(session, Permission::EnterGrades);

    Grade grade(enrollmentId, score, session.personId);
    grade.validate();

    std::optional<Enrollment> enrollment = enrollments_.findById(enrollmentId);
    if (!enrollment) {
        throw NotFoundError("That registration does not exist.");
    }
    std::optional<CourseOffering> offering = offerings_.findById(enrollment->offeringId());
    if (!offering) {
        throw NotFoundError("That course offering does not exist.");
    }
    requireTeaches(session, *offering);
    if (!enrollment->isEnrolled()) {
        throw ValidationError("This student dropped the course, so it cannot be graded.");
    }

    const std::optional<Grade> before = grades_.forEnrollment(enrollmentId);
    grades_.save(grade);

    if (before) {
        audit_.record(session.accountId, "UPDATE", "grade", enrollmentId,
                      "Score changed from " + money::fixed2(before->score()) + " to " +
                          money::fixed2(score));
    } else {
        audit_.record(session.accountId, "CREATE", "grade", enrollmentId,
                      "Score " + money::fixed2(score) + " entered");
    }
}

Grade GradingService::enterGrade(const Session& session, const std::string& courseCode,
                                 const std::string& indexNumber, double score,
                                 const std::string& semesterName) {
    AccessControl::require(session, Permission::EnterGrades);
    const OfferingRef ref = findOffering(courseCode, semesterName);
    requireTeaches(session, ref.offering);

    const std::string index = validation::trim(indexNumber);
    std::optional<Student> student = students_.findByIndexNumber(index);
    if (!student) {
        throw NotFoundError("There is no student with index number " + index + ".");
    }
    std::optional<Enrollment> enrollment =
        enrollments_.find(student->personId(), ref.offering.offeringId());
    if (!enrollment) {
        throw NotFoundError(student->displayName() + " is not registered for " + ref.course.code() +
                            ".");
    }

    enterGrade(session, enrollment->enrollmentId(), score);
    std::optional<Grade> saved = grades_.forEnrollment(enrollment->enrollmentId());
    return saved ? *saved : Grade(enrollment->enrollmentId(), score, session.personId);
}

GradeSheet GradingService::gradeSheet(const Session& session, const std::string& courseCode,
                                      const std::string& semesterName) {
    AccessControl::require(session, Permission::EnterGrades);
    const OfferingRef ref = findOffering(courseCode, semesterName);
    requireTeaches(session, ref.offering);

    GradeSheet sheet;
    sheet.courseCode = ref.course.code();
    sheet.courseTitle = ref.course.title();
    sheet.semesterName = ref.semester.name();
    for (const Enrollment& enrollment : enrollments_.forOffering(ref.offering.offeringId())) {
        std::optional<Student> student = students_.findById(enrollment.studentId());
        if (!student) {
            continue;
        }
        sheet.rows.push_back(
            {*student, enrollment, grades_.forEnrollment(enrollment.enrollmentId())});
    }
    std::sort(sheet.rows.begin(), sheet.rows.end(),
              [](const GradeSheetRow& a, const GradeSheetRow& b) {
                  if (a.student.lastName() != b.student.lastName()) {
                      return a.student.lastName() < b.student.lastName();
                  }
                  return a.student.firstName() < b.student.firstName();
              });
    return sheet;
}

std::string GradingService::letterFor(double score) {
    for (const GradeScale& row : grades_.gradeScale()) {
        if (row.contains(score)) {
            return row.letter();
        }
    }
    return "";
}

} // namespace uarms
