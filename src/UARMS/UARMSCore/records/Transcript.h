#pragma once
#include "../people/Student.h"
#include "DegreeClass.h"
#include "Grade.h"

#include <string>
#include <vector>

namespace uarms {

// A student's graded courses and CGPA. It has NO table: TranscriptService
// builds it on demand from v_student_grades, so it is always up to date.
// UML: Transcript "built from" Grade, "classifies with" DegreeClass,
//      * Transcript "for" 1 Student.   Owner: Favour.
class Transcript {
public:
    Transcript(Student student, std::string programmeName, std::vector<Grade> grades,
               std::vector<DegreeClass> degreeClasses);

    // CGPA = sum(grade points x units) / sum(units), rounded to 2
    // decimals, half up. The same formula as the view v_student_gpa,
    // worked out in whole numbers so the two always agree. 0 if nothing
    // is graded yet.
    double gpa() const;

    double creditsAttempted() const; // every graded unit
    double creditsEarned() const;    // units of passed courses (grade points > 0)

    // Honours at this CGPA ("Magna Cum Laude"), or "" below every class.
    std::string degreeClass() const;

    // The transcript as text, grouped by semester.
    std::string print() const;

    const Student& student() const { return student_; }
    const std::string& programmeName() const { return programmeName_; }
    const std::vector<Grade>& grades() const { return grades_; }

private:
    Student student_;
    std::string programmeName_;              // "" if no programme yet
    std::vector<Grade> grades_;              // oldest semester first
    std::vector<DegreeClass> degreeClasses_; // highest min GPA first
};

} // namespace uarms
