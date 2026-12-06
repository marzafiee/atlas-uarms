#include "Transcript.h"
#include "Money.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <ostream>
#include <sstream>

namespace uarms {

Transcript::Transcript(Student student, std::string programmeName, std::vector<Grade> grades,
                       std::vector<DegreeClass> degreeClasses)
    : student_(std::move(student)), programmeName_(std::move(programmeName)),
      grades_(std::move(grades)), degreeClasses_(std::move(degreeClasses)) {
    std::sort(degreeClasses_.begin(), degreeClasses_.end(),
              [](const DegreeClass& a, const DegreeClass& b) { return a.minGpa() > b.minGpa(); });
}

double Transcript::gpa() const {
    // Grade points in hundredths (4.00 -> 400) and units in tenths
    // (1.0 -> 10), so there are no floating-point surprises. Then round
    // half up, like MySQL's ROUND(x, 2) on a DECIMAL.
    long long weighted = 0;
    long long units = 0;
    for (const Grade& grade : grades_) {
        const long long points = std::llround(grade.gradePoints() * 100.0);
        const long long tenths = std::llround(grade.credits() * 10.0);
        weighted += points * tenths;
        units += tenths;
    }
    if (units == 0) {
        return 0.0;
    }
    const long long hundredths = (2 * weighted + units) / (2 * units);
    return static_cast<double>(hundredths) / 100.0;
}

double Transcript::creditsAttempted() const {
    long long tenths = 0;
    for (const Grade& grade : grades_) {
        tenths += std::llround(grade.credits() * 10.0);
    }
    return static_cast<double>(tenths) / 10.0;
}

double Transcript::creditsEarned() const {
    long long tenths = 0;
    for (const Grade& grade : grades_) {
        if (grade.gradePoints() > 0) {
            tenths += std::llround(grade.credits() * 10.0);
        }
    }
    return static_cast<double>(tenths) / 10.0;
}

std::string Transcript::degreeClass() const {
    const double cgpa = gpa();
    for (const DegreeClass& degree : degreeClasses_) {
        if (degree.minGpa() <= cgpa + 1e-9) {
            return degree.name();
        }
    }
    return "";
}

// A friend of Transcript, so it reads student_, programmeName_ and
// grades_ directly. It returns the stream, so calls can be chained:
// std::cout << "\n" << transcript << "\n";
std::ostream& operator<<(std::ostream& out, const Transcript& transcript) {
    const std::ios::fmtflags oldFlags = out.flags(); // put back at the end
    const std::string rule(66, '-');
    out << "ASHESI UNIVERSITY - ACADEMIC TRANSCRIPT\n"
        << rule << "\n"
        << "Name       : " << transcript.student_.fullName() << "\n"
        << "Index no.  : " << transcript.student_.indexNumber() << "\n"
        << "Programme  : "
        << (transcript.programmeName_.empty() ? "(not set)" : transcript.programmeName_)
        << "\n"
        << "Status     : " << toString(transcript.student_.status()) << "\n"
        << rule << "\n";

    if (transcript.grades_.empty()) {
        out << "No graded courses yet.\n" << rule << "\n";
        out.flags(oldFlags);
        return out;
    }

    std::string semester;
    for (const Grade& grade : transcript.grades_) {
        if (grade.semesterName() != semester) {
            semester = grade.semesterName();
            out << "\n"
                << semester << "\n"
                << std::left << std::setw(10) << "Code" << std::setw(36) << "Title" << std::right
                << std::setw(6) << "Units" << std::setw(8) << "Score" << std::setw(6) << "Grade"
                << "\n";
        }
        std::string title = grade.courseTitle();
        if (title.size() > 34) {
            title = title.substr(0, 31) + "...";
        }
        out << std::left << std::setw(10) << grade.courseCode() << std::setw(36) << title
            << std::right << std::setw(6) << money::fixed1(grade.credits()) << std::setw(8)
            << money::fixed2(grade.score()) << std::setw(6) << grade.letter() << "\n";
    }

    const std::string honours = transcript.degreeClass();
    out << "\n"
        << rule << "\n"
        << "Units attempted    : " << money::fixed1(transcript.creditsAttempted()) << "\n"
        << "Units earned       : " << money::fixed1(transcript.creditsEarned()) << "\n"
        << "CGPA               : " << money::fixed2(transcript.gpa()) << "\n"
        << "Class at this CGPA : "
        << (honours.empty() ? "below the graduation minimum (2.00)" : honours) << "\n"
        << rule << "\n";
    out.flags(oldFlags);
    return out;
}

std::string Transcript::print() const {
    std::ostringstream out;
    out << *this; // operator<< above
    return out.str();
}

} // namespace uarms
