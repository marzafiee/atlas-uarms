#pragma once
#include <string>

namespace uarms {

// One row of the grading table, e.g. A = 80.00 to 84.99 = 4.00 points.
// Table: grade_scale (database/03_records_schema.sql). Read only.
// GradeScale "grades" Grade [1 to *]: matched by score, not a foreign key.
// Owner: Favour.
class GradeScale {
public:
    GradeScale() = default;
    GradeScale(std::string letter, double minScore, double maxScore, double gradePoints)
        : letter_(std::move(letter)), minScore_(minScore), maxScore_(maxScore),
          gradePoints_(gradePoints) {}

    const std::string& letter() const { return letter_; }
    double minScore() const { return minScore_; }
    double maxScore() const { return maxScore_; }
    double gradePoints() const { return gradePoints_; }

    void setLetter(std::string letter) { letter_ = std::move(letter); }
    void setMinScore(double score) { minScore_ = score; }
    void setMaxScore(double score) { maxScore_ = score; }
    void setGradePoints(double points) { gradePoints_ = points; }

    // Same rule as the view v_student_grades:
    // score BETWEEN min_score AND max_score
    bool contains(double score) const { return score >= minScore_ && score <= maxScore_; }

private:
    std::string letter_;     // VARCHAR(2), e.g. "B+"
    double minScore_ = 0;    // DECIMAL(5,2)
    double maxScore_ = 0;    // DECIMAL(5,2)
    double gradePoints_ = 0; // DECIMAL(3,2)
};

} // namespace uarms
