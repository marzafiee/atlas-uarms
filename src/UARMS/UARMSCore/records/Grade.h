#pragma once
#include <string>

namespace uarms {

// The final score one student got in one enrollment.
// Table: grades (database/03_records_schema.sql)
//   score_   -> grades.score            DECIMAL(5,2), 0 to 100
//   letter_  -> NOT stored. Filled in from grade_scale by the view
//               v_student_grades, so it can never disagree with the score.
// Enrollment "gets" Grade [1 to 0..1] -> enrollmentId_ (UNIQUE)
// Not on the UML: enteredBy_ (grades.entered_by, the lecturer) and the
// course details read from v_student_grades for the transcript.
// Owner: Favour.
class Grade {
public:
    Grade() = default;
    Grade(int enrollmentId, double score, int enteredBy = 0)
        : enrollmentId_(enrollmentId), score_(score), enteredBy_(enteredBy) {}

    int enrollmentId() const { return enrollmentId_; }
    double score() const { return score_; }
    const std::string& letter() const { return letter_; }
    double gradePoints() const { return gradePoints_; }
    int enteredBy() const { return enteredBy_; }
    // Filled in when read from v_student_grades
    const std::string& courseCode() const { return courseCode_; }
    const std::string& courseTitle() const { return courseTitle_; }
    double credits() const { return credits_; }
    const std::string& semesterName() const { return semesterName_; }

    void setEnrollmentId(int id) { enrollmentId_ = id; }
    void setScore(double score) { score_ = score; }
    void setLetter(std::string letter) { letter_ = std::move(letter); }
    void setGradePoints(double points) { gradePoints_ = points; }
    void setEnteredBy(int personId) { enteredBy_ = personId; }
    void setCourseCode(std::string code) { courseCode_ = std::move(code); }
    void setCourseTitle(std::string title) { courseTitle_ = std::move(title); }
    void setCredits(double credits) { credits_ = credits; }
    void setSemesterName(std::string name) { semesterName_ = std::move(name); }

    // 0 to 100 with at most 2 decimals (the column is DECIMAL(5,2)).
    static bool isValidScore(double score);

    // Throws ValidationError if a field breaks a table rule.
    void validate() const;

private:
    int enrollmentId_ = 0;
    double score_ = 0;
    std::string letter_;
    double gradePoints_ = 0;
    int enteredBy_ = 0; // faculty.person_id
    std::string courseCode_;
    std::string courseTitle_;
    double credits_ = 0;
    std::string semesterName_;
};

} // namespace uarms
