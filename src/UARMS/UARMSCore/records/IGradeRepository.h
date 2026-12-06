#pragma once
#include "DegreeClass.h"
#include "Grade.h"
#include "GradeScale.h"
#include "RecordsTypes.h"

#include <optional>
#include <vector>

namespace uarms {

// Reads and saves grades (table grades, views v_student_grades and
// v_graduating_list) and reads the lookup tables grade_scale and
// degree_classes. MySqlGradeRepository (UARMSData) implements it for
// MySQL; tests use a fake. There is no remove(): rows are never deleted.
// UML: forStudent(), save(). The rest were added for the services.
// Owner: Favour.
class IGradeRepository {
public:
    virtual ~IGradeRepository() = default;

    // A student's graded courses (ENROLLED only), oldest semester first,
    // with letter, grade points, units and course details filled in.
    virtual std::vector<Grade> forStudent(int studentId) = 0;
    // Adds the grade, or replaces the score if the enrollment already has
    // one (a correction). Saves enrollmentId, score and enteredBy.
    virtual void save(const Grade& grade) = 0;

    // The grade an enrollment already has, with its letter.
    virtual std::optional<Grade> forEnrollment(int enrollmentId) = 0;
    // grade_scale, highest score first.
    virtual std::vector<GradeScale> gradeScale() = 0;
    // degree_classes, highest min GPA first.
    virtual std::vector<DegreeClass> degreeClasses() = 0;
    // v_graduating_list, sorted by surname.
    virtual std::vector<GraduateRow> graduatingList() = 0;
};

} // namespace uarms
