#pragma once
// IGradeRepository for MySQL. Owner: Favour.
// Writes: grades. Reads: grade_scale, degree_classes and the views
// v_student_grades and v_graduating_list. Never deletes.

#include "../db/Repository.h"
#include "records/IGradeRepository.h"

namespace uarms {
namespace data {

class MySqlGradeRepository : public Repository<Grade>, public IGradeRepository {
public:
    explicit MySqlGradeRepository(Database& db) : Repository<Grade>(db) {}

    std::vector<Grade> forStudent(int studentId) override;
    void save(const Grade& grade) override;
    std::optional<Grade> forEnrollment(int enrollmentId) override;
    std::vector<GradeScale> gradeScale() override;
    std::vector<DegreeClass> degreeClasses() override;
    std::vector<GraduateRow> graduatingList() override;

protected:
    // Columns: enrollment_id, score, entered_by, letter, grade_points,
    // course_code, course_title, credits, semester
    Grade mapRow(sql::ResultSet& row) const override;
};

} // namespace data
} // namespace uarms
