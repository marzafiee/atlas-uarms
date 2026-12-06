#pragma once
// Entering and correcting grades. Only the lecturer who teaches an
// offering may grade it, and only students still registered (ENROLLED).
// Entering a grade a second time is a correction. Both are written to the
// audit log. Courses are named by code (CS313) in the current semester,
// unless a semester name is given. Owner: Favour.

#include "../academics/ICourseRepository.h"
#include "../academics/IEnrollmentRepository.h"
#include "../academics/IOfferingRepository.h"
#include "../academics/ISemesterRepository.h"
#include "../common/Session.h"
#include "../people/IAuditLog.h"
#include "../people/IStudentRepository.h"
#include "IGradeRepository.h"

#include <string>

namespace uarms {

class GradingService {
public:
    GradingService(IGradeRepository& grades, IEnrollmentRepository& enrollments,
                   IOfferingRepository& offerings, ICourseRepository& courses,
                   ISemesterRepository& semesters, IStudentRepository& students, IAuditLog& audit);

    // UML. Lecturer of the enrollment's offering only.
    void enterGrade(const Session& session, int enrollmentId, double score);

    // The same, for the screens: finds the student's registration in the
    // course by index number. Returns the saved grade with its letter.
    Grade enterGrade(const Session& session, const std::string& courseCode,
                     const std::string& indexNumber, double score,
                     const std::string& semesterName = "");

    // Everyone registered in a course the lecturer teaches, with grades
    // so far. semesterName "" = the current semester.
    GradeSheet gradeSheet(const Session& session, const std::string& courseCode,
                          const std::string& semesterName = "");

    // The letter a score gets ("" if the scale has a gap).
    std::string letterFor(double score);

private:
    struct OfferingRef {
        CourseOffering offering;
        Course course;
        Semester semester;
    };
    OfferingRef findOffering(const std::string& courseCode, const std::string& semesterName);
    static void requireTeaches(const Session& session, const CourseOffering& offering);

    IGradeRepository& grades_;
    IEnrollmentRepository& enrollments_;
    IOfferingRepository& offerings_;
    ICourseRepository& courses_;
    ISemesterRepository& semesters_;
    IStudentRepository& students_;
    IAuditLog& audit_;
};

} // namespace uarms
