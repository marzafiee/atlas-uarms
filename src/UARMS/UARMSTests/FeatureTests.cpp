// Tests for the C++ ideas from the course, using real project code:
// operator<< (a friend of Transcript), the binary transcript file,
// ByteBuffer's deep copy, the templates in TranscriptFile.h, and an
// exception caught through a base class reference. Owner: Inez.

#include "common/Exceptions.h"
#include "records/DegreeClass.h"
#include "records/Grade.h"
#include "records/Transcript.h"
#include "records/TranscriptFile.h"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

using namespace uarms;

namespace {

int* passedCount = nullptr;
int* failedCount = nullptr;

void check(bool condition, const std::string& name) {
    if (condition) {
        ++*passedCount;
        std::cout << "PASS  " << name << "\n";
    } else {
        ++*failedCount;
        std::cout << "FAIL  " << name << "\n";
    }
}

// Runs code that SHOULD throw ExceptionType.
template <typename ExceptionType, typename Code>
void checkThrows(Code code, const std::string& name) {
    try {
        code();
        check(false, name);
    } catch (const ExceptionType&) {
        check(true, name);
    } catch (...) {
        check(false, name + " (wrong exception type)");
    }
}

bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

Grade gradeFor(const std::string& code, const std::string& title, double score,
               const std::string& letter, double points) {
    Grade grade(1, score);
    grade.setCourseCode(code);
    grade.setCourseTitle(title);
    grade.setSemesterName("Fall 2025");
    grade.setCredits(1.0);
    grade.setLetter(letter);
    grade.setGradePoints(points);
    return grade;
}

// Two graded courses (4.0 and 3.5, so a CGPA of 3.75) and Ashesi's
// honours table.
Transcript sampleTranscript() {
    Student student;
    student.setFirstName("Abena");
    student.setLastName("Ampofo");
    student.setIndexNumber("00072026");
    std::vector<Grade> grades = {
        gradeFor("CS313", "Intermediate Computer Programming", 92, "A+", 4.0),
        gradeFor("MATH221", "Calculus II", 84, "B+", 3.5)};
    std::vector<DegreeClass> classes = {
        DegreeClass("Summa Cum Laude", 3.85), DegreeClass("Magna Cum Laude", 3.70),
        DegreeClass("Cum Laude", 3.50), DegreeClass("Bachelor (no honours)", 2.00)};
    return Transcript(student, "BSc Computer Science (BSC-CS)", grades, classes);
}

const std::string kTestFile = "uarms_test_transcript.uatr";

std::string readWholeFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

void writeWholeFile(const std::string& path, const std::string& bytes) {
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    file.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
}

// ---- operator overloading and a friend function ----------------------

void testTranscriptOperator() {
    const Transcript transcript = sampleTranscript();

    std::ostringstream out;
    out << "START\n" << transcript << "END\n"; // operator<< returns the stream
    const std::string text = out.str();
    check(text.rfind("START\n", 0) == 0 && text.size() > 4 &&
              text.compare(text.size() - 4, 4, "END\n") == 0,
          "operator<< returns the stream, so << calls can be chained");
    check(contains(text, "Abena Ampofo") && contains(text, "00072026") &&
              contains(text, "CS313") && contains(text, "CGPA               : 3.75") &&
              contains(text, "Magna Cum Laude"),
          "operator<< (a friend) writes the name, courses, CGPA and class");

    std::ostringstream formatted;
    const std::ios::fmtflags before = formatted.flags();
    formatted << transcript;
    check(formatted.flags() == before, "operator<< leaves the stream's settings as it found them");
}

// ---- dynamic memory, pointers and a deep copy -------------------------

void testDeepCopy() {
    binary::ByteBuffer original;
    original.append("ABC", 3);

    binary::ByteBuffer copy(original); // copy constructor
    copy[0] = 'Z';                     // operator[] returns a reference
    check(original[0] == 'A' && copy[0] == 'Z',
          "a copied buffer has its own bytes (deep copy, not shallow)");
    check(copy.data() != original.data() && copy.size() == original.size(),
          "the copy points to different memory of the same size");

    binary::ByteBuffer assigned;
    assigned = original; // operator=
    original[1] = 'Y';
    check(assigned[1] == 'B' && assigned.size() == 3,
          "after a = b, changing b does not change a");

    binary::ByteBuffer& sameBuffer = assigned;
    assigned = sameBuffer; // a = a
    check(assigned.size() == 3 && assigned[0] == 'A' && assigned[2] == 'C',
          "a = a leaves the buffer unchanged");
}

// ---- templates ---------------------------------------------------------

void testTemplates() {
    binary::ByteBuffer bytes;
    binary::writeValue(bytes, 42);   // T is int
    binary::writeValue(bytes, 3.75); // T is double
    binary::writeText(bytes, "CS313");

    std::size_t pos = 0;
    const int number = binary::readValue<int>(bytes, pos);
    const double cgpa = binary::readValue<double>(bytes, pos);
    const std::string code = binary::readText(bytes, pos);
    check(number == 42 && cgpa == 3.75 && code == "CS313" && pos == bytes.size(),
          "writeValue<T> and readValue<T> work for an int, a double and text");
    checkThrows<ValidationError>([&] { binary::readValue<double>(bytes, pos); },
                                 "reading past the end of the bytes is refused");
}

// ---- binary file I/O and exceptions -----------------------------------

void testBinaryFile() {
    const Transcript transcript = sampleTranscript();

    saveTranscriptFile(transcript, kTestFile);
    const TranscriptRecord loaded = loadTranscriptFile(kTestFile);
    check(loaded == toRecord(transcript),
          "a transcript saved to a binary file reads back exactly the same");
    check(loaded.indexNumber == "00072026" && loaded.gpa == 3.75 &&
              loaded.degreeClass == "Magna Cum Laude" && loaded.text == transcript.print(),
          "the file keeps the index number, CGPA, class and printed transcript");
    check(readWholeFile(kTestFile).compare(0, 4, "UATR") == 0,
          "a transcript file starts with UATR");

    TranscriptRecord changed = loaded;
    changed.gpa = 3.70;
    check(changed != loaded, "operator!= spots a changed CGPA");

    const std::string whole = readWholeFile(kTestFile);
    writeWholeFile(kTestFile, whole.substr(0, whole.size() / 2));
    checkThrows<ValidationError>([&] { loadTranscriptFile(kTestFile); },
                                 "a transcript file that was cut short is refused");

    writeWholeFile(kTestFile, "This is a text file, not a transcript.");
    checkThrows<ValidationError>([&] { loadTranscriptFile(kTestFile); },
                                 "a file that is not a transcript file is refused");

    std::remove(kTestFile.c_str());
    checkThrows<NotFoundError>([&] { loadTranscriptFile("no_such_file.uatr"); },
                               "a missing transcript file is refused");
}

// ---- inheritance and polymorphism through exceptions ------------------

void testCatchByBaseClass() {
    try {
        loadTranscriptFile("no_such_file.uatr");
        check(false, "a NotFoundError caught as UarmsException& keeps its real type");
    } catch (const UarmsException& error) { // a reference to the base class
        const UarmsException* pointer = &error;
        check(dynamic_cast<const NotFoundError*>(pointer) != nullptr &&
                  contains(error.what(), "no_such_file.uatr"),
              "a NotFoundError caught as UarmsException& keeps its real type");
    }
}

} // namespace

void testLanguageFeatures(int& passed, int& failed) {
    passedCount = &passed;
    failedCount = &failed;
    std::cout << "\n-- C++ features (Inez) --\n";
    testTranscriptOperator();
    testDeepCopy();
    testTemplates();
    testBinaryFile();
    testCatchByBaseClass();
}
