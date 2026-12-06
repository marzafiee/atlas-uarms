#include "MySqlGradeRepository.h"

#include "RecordsSql.h"
#include "records/Money.h"

namespace uarms {
namespace data {

namespace {

// One grade with its letter and course details. Joined from grades so
// entered_by is there too. Only ENROLLED registrations count.
const char* const kSelect =
    "SELECT g.enrollment_id, g.score, g.entered_by, gs.letter, gs.grade_points, "
    "       c.code AS course_code, c.title AS course_title, c.credits, "
    "       s.name AS semester, s.start_date "
    "FROM grades g "
    "JOIN enrollments e      ON e.enrollment_id = g.enrollment_id "
    "JOIN course_offerings o ON o.offering_id = e.offering_id "
    "JOIN courses c          ON c.course_id = o.course_id "
    "JOIN semesters s        ON s.semester_id = o.semester_id "
    "LEFT JOIN grade_scale gs ON g.score BETWEEN gs.min_score AND gs.max_score ";

} // namespace

Grade MySqlGradeRepository::mapRow(sql::ResultSet& row) const {
    Grade grade(getInt(row, "enrollment_id"), getDecimal(row, "score"), getInt(row, "entered_by"));
    grade.setLetter(getString(row, "letter"));
    grade.setGradePoints(getDecimal(row, "grade_points"));
    grade.setCourseCode(getString(row, "course_code"));
    grade.setCourseTitle(getString(row, "course_title"));
    grade.setCredits(getDecimal(row, "credits"));
    grade.setSemesterName(getString(row, "semester"));
    return grade;
}

std::vector<Grade> MySqlGradeRepository::forStudent(int studentId) {
    try {
        // Same rows as v_student_grades (ENROLLED only), oldest first.
        auto statement =
            prepare(db_, std::string(kSelect) + "WHERE e.student_id = ? AND e.status = 'ENROLLED' "
                                                "ORDER BY s.start_date, c.code");
        statement->setInt(1, studentId);
        auto rs = runQuery(*statement);
        std::vector<Grade> grades;
        while (rs->next()) {
            grades.push_back(mapRow(*rs));
        }
        return grades;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading grades");
    }
}

void MySqlGradeRepository::save(const Grade& grade) {
    try {
        // grades.enrollment_id is UNIQUE: insert, or correct the score.
        auto statement = prepare(db_, "INSERT INTO grades (enrollment_id, score, entered_by) "
                                      "VALUES (?, ?, ?) AS new "
                                      "ON DUPLICATE KEY UPDATE score = new.score, "
                                      "entered_by = new.entered_by");
        statement->setInt(1, grade.enrollmentId());
        statement->setString(2, money::fixed2(grade.score())); // exact DECIMAL(5,2)
        statement->setInt(3, grade.enteredBy());
        statement->executeUpdate();
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Saving the grade");
    }
}

std::optional<Grade> MySqlGradeRepository::forEnrollment(int enrollmentId) {
    try {
        auto statement = prepare(db_, std::string(kSelect) + "WHERE g.enrollment_id = ?");
        statement->setInt(1, enrollmentId);
        auto rs = runQuery(*statement);
        if (!rs->next()) {
            return std::nullopt;
        }
        return mapRow(*rs);
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the grade");
    }
}

std::vector<GradeScale> MySqlGradeRepository::gradeScale() {
    try {
        auto statement = prepare(db_, "SELECT letter, min_score, max_score, grade_points "
                                      "FROM grade_scale ORDER BY min_score DESC");
        auto rs = runQuery(*statement);
        std::vector<GradeScale> scale;
        while (rs->next()) {
            scale.emplace_back(getString(*rs, "letter"), getDecimal(*rs, "min_score"),
                               getDecimal(*rs, "max_score"), getDecimal(*rs, "grade_points"));
        }
        return scale;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the grade scale");
    }
}

std::vector<DegreeClass> MySqlGradeRepository::degreeClasses() {
    try {
        auto statement =
            prepare(db_, "SELECT name, min_gpa FROM degree_classes ORDER BY min_gpa DESC");
        auto rs = runQuery(*statement);
        std::vector<DegreeClass> classes;
        while (rs->next()) {
            classes.emplace_back(getString(*rs, "name"), getDecimal(*rs, "min_gpa"));
        }
        return classes;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the degree classes");
    }
}

std::vector<GraduateRow> MySqlGradeRepository::graduatingList() {
    try {
        auto statement = prepare(db_, "SELECT student_id, index_number, first_name, last_name, "
                                      "programme_code, credits_earned, credits_required, gpa, "
                                      "degree_class, balance "
                                      "FROM v_graduating_list ORDER BY last_name, first_name");
        auto rs = runQuery(*statement);
        std::vector<GraduateRow> list;
        while (rs->next()) {
            GraduateRow row;
            row.studentId = getInt(*rs, "student_id");
            row.indexNumber = getString(*rs, "index_number");
            row.firstName = getString(*rs, "first_name");
            row.lastName = getString(*rs, "last_name");
            row.programmeCode = getString(*rs, "programme_code");
            row.creditsEarned = getDecimal(*rs, "credits_earned");
            row.creditsRequired = getDecimal(*rs, "credits_required");
            row.gpa = getDecimal(*rs, "gpa");
            row.degreeClass = getString(*rs, "degree_class");
            row.balance = getDecimal(*rs, "balance");
            list.push_back(row);
        }
        return list;
    } catch (const sql::SQLException& e) {
        rethrowDb(e, "Loading the graduating list");
    }
}

} // namespace data
} // namespace uarms
