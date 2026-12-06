// Atlas UARMS tests for the Records module. No MySQL needed: the
// services run on small in-memory fakes of the repositories, filled with
// the same people, courses and scores as database/04_seed.sql.
// Called from main() in UARMSTests.cpp. Owner: Favour.

#include "common/Exceptions.h"
#include "records/FeeService.h"
#include "records/GradingService.h"
#include "records/GraduationService.h"
#include "records/Money.h"
#include "records/TranscriptService.h"

#include <cmath>
#include <iostream>
#include <map>
#include <string>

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

bool same(double a, double b) { return std::fabs(a - b) < 1e-9; }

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

// ---- In-memory fakes --------------------------------------------------

class FakeAudit : public IAuditLog {
public:
    struct Row {
        int accountId;
        std::string action, entityType;
        int entityId;
        std::string details;
    };
    std::vector<Row> rows;
    void record(int accountId, const std::string& action, const std::string& entityType,
                int entityId, const std::string& details) override {
        rows.push_back({accountId, action, entityType, entityId, details});
    }
};

class FakeStudents : public IStudentRepository {
public:
    std::map<int, Student> rows;
    std::optional<Student> findById(int id) override {
        auto it = rows.find(id);
        return it == rows.end() ? std::nullopt : std::optional<Student>(it->second);
    }
    std::optional<Student> findByIndexNumber(const std::string& index) override {
        for (auto& [id, s] : rows) {
            if (s.indexNumber() == index) {
                return s;
            }
        }
        return std::nullopt;
    }
    std::vector<Student> search(const std::string&, int, int) override { return {}; }
    int add(Student&) override { return 0; }
    void update(const Student&) override {}
};

class FakeProgrammes : public IProgrammeRepository {
public:
    std::optional<Programme> findById(int id) override {
        if (id == 1) {
            return Programme(1, "BSC-CS", "BSc Computer Science", 1);
        }
        return std::nullopt;
    }
    std::optional<Programme> findByCode(const std::string&) override { return std::nullopt; }
    std::vector<Programme> findAll(bool) override { return {}; }
    std::vector<Programme> forDepartment(int) override { return {}; }
    int add(Programme&) override { return 0; }
    void update(const Programme&) override {}
};

class FakeCourses : public ICourseRepository {
public:
    std::map<int, Course> rows;
    std::optional<Course> findById(int id) override {
        auto it = rows.find(id);
        return it == rows.end() ? std::nullopt : std::optional<Course>(it->second);
    }
    std::optional<Course> findByCode(const std::string& code) override {
        for (auto& [id, c] : rows) {
            if (c.code() == code) {
                return c;
            }
        }
        return std::nullopt;
    }
    std::vector<Course> findAll(bool) override { return {}; }
    std::vector<Course> forDepartment(int) override { return {}; }
    int add(Course&) override { return 0; }
    void update(const Course&) override {}
};

class FakeSemesters : public ISemesterRepository {
public:
    std::map<int, Semester> rows;
    std::optional<Semester> findById(int id) override {
        auto it = rows.find(id);
        return it == rows.end() ? std::nullopt : std::optional<Semester>(it->second);
    }
    std::optional<Semester> findByName(const std::string& name) override {
        for (auto& [id, s] : rows) {
            if (s.name() == name) {
                return s;
            }
        }
        return std::nullopt;
    }
    std::optional<Semester> findCurrent() override {
        for (auto& [id, s] : rows) {
            if (s.isCurrent()) {
                return s;
            }
        }
        return std::nullopt;
    }
    std::vector<Semester> findAll(bool) override { return {}; }
    int add(Semester&) override { return 0; }
    void update(const Semester&) override {}
    void setCurrent(int) override {}
};

class FakeOfferings : public IOfferingRepository {
public:
    std::map<int, CourseOffering> rows;
    std::optional<CourseOffering> findById(int id) override {
        auto it = rows.find(id);
        return it == rows.end() ? std::nullopt : std::optional<CourseOffering>(it->second);
    }
    std::optional<CourseOffering> find(int courseId, int semesterId) override {
        for (auto& [id, o] : rows) {
            if (o.courseId() == courseId && o.semesterId() == semesterId) {
                return o;
            }
        }
        return std::nullopt;
    }
    std::vector<CourseOffering> forSemester(int) override { return {}; }
    std::vector<CourseOffering> forLecturer(int, int) override { return {}; }
    int add(CourseOffering&) override { return 0; }
    void update(const CourseOffering&) override {}
};

class FakeEnrollments : public IEnrollmentRepository {
public:
    std::map<int, Enrollment> rows;
    std::optional<Enrollment> findById(int id) override {
        auto it = rows.find(id);
        return it == rows.end() ? std::nullopt : std::optional<Enrollment>(it->second);
    }
    std::optional<Enrollment> find(int studentId, int offeringId) override {
        for (auto& [id, e] : rows) {
            if (e.studentId() == studentId && e.offeringId() == offeringId) {
                return e;
            }
        }
        return std::nullopt;
    }
    std::vector<Enrollment> forStudent(int) override { return {}; }
    std::vector<Enrollment> forOffering(int offeringId) override {
        std::vector<Enrollment> list;
        for (auto& [id, e] : rows) {
            if (e.offeringId() == offeringId && e.isEnrolled()) {
                list.push_back(e);
            }
        }
        return list;
    }
    int countFor(int) override { return 0; }
    int add(Enrollment&) override { return 0; }
    void update(const Enrollment&) override {}
};

// Grades as MySQL would return them: letter and points from the scale,
// course details from the offering. Only ENROLLED rows on a transcript.
class FakeGrades : public IGradeRepository {
public:
    FakeEnrollments* enrollments = nullptr;
    FakeOfferings* offerings = nullptr;
    FakeCourses* courses = nullptr;
    FakeSemesters* semesters = nullptr;
    std::map<int, Grade> rows; // by enrollment id
    std::vector<GraduateRow> graduates;
    int saves = 0;

    std::vector<GradeScale> scale = {{"A+", 85, 100, 4.0},   {"A", 80, 84.99, 4.0},
                                     {"B+", 75, 79.99, 3.5}, {"B", 70, 74.99, 3.0},
                                     {"C+", 65, 69.99, 2.5}, {"C", 60, 64.99, 2.0},
                                     {"D+", 55, 59.99, 1.5}, {"D", 50, 54.99, 1.0},
                                     {"E", 45, 49.99, 0.5},  {"F", 0, 44.99, 0.0}};

    Grade filled(Grade g) {
        for (const GradeScale& row : scale) {
            if (row.contains(g.score())) {
                g.setLetter(row.letter());
                g.setGradePoints(row.gradePoints());
                break;
            }
        }
        const Enrollment e = *enrollments->findById(g.enrollmentId());
        const CourseOffering o = *offerings->findById(e.offeringId());
        const Course c = *courses->findById(o.courseId());
        g.setCourseCode(c.code());
        g.setCourseTitle(c.title());
        g.setCredits(c.credits());
        g.setSemesterName(semesters->findById(o.semesterId())->name());
        return g;
    }
    std::vector<Grade> forStudent(int studentId) override {
        std::vector<Grade> list;
        for (auto& [id, g] : rows) {
            const Enrollment e = *enrollments->findById(id);
            if (e.studentId() == studentId && e.isEnrolled()) {
                list.push_back(filled(g));
            }
        }
        return list;
    }
    void save(const Grade& grade) override {
        rows[grade.enrollmentId()] = grade;
        ++saves;
    }
    std::optional<Grade> forEnrollment(int id) override {
        auto it = rows.find(id);
        return it == rows.end() ? std::nullopt : std::optional<Grade>(filled(it->second));
    }
    std::vector<GradeScale> gradeScale() override { return scale; }
    std::vector<DegreeClass> degreeClasses() override {
        return {{"Summa Cum Laude", 3.85},
                {"Magna Cum Laude", 3.70},
                {"Cum Laude", 3.50},
                {"Bachelor (no honours)", 2.00}};
    }
    std::vector<GraduateRow> graduatingList() override { return graduates; }
};

class FakeFees : public IFeeRepository {
public:
    std::vector<FeeCharge> charges;
    std::vector<Payment> payments;
    std::vector<FeeCharge> chargesFor(int id) override {
        std::vector<FeeCharge> list;
        for (auto& c : charges) {
            if (c.studentId() == id) {
                list.push_back(c);
            }
        }
        return list;
    }
    std::vector<Payment> paymentsFor(int id) override {
        std::vector<Payment> list;
        for (auto& p : payments) {
            if (p.studentId() == id) {
                list.push_back(p);
            }
        }
        return list;
    }
    int addCharge(FeeCharge& c) override {
        c.setChargeId(static_cast<int>(charges.size()) + 1);
        charges.push_back(c);
        return c.chargeId();
    }
    int addPayment(Payment& p) override {
        p.setPaymentId(static_cast<int>(payments.size()) + 1);
        payments.push_back(p);
        return p.paymentId();
    }
    double balanceFor(int id) override {
        long long cents = 0;
        for (auto& c : charges) {
            if (c.studentId() == id) {
                cents += money::toCents(c.amount());
            }
        }
        for (auto& p : payments) {
            if (p.studentId() == id) {
                cents -= money::toCents(p.amount());
            }
        }
        return money::fromCents(cents);
    }
};

// ---- The sample data (database/04_seed.sql) ---------------------------

Session asStudent(int id) { return Session{id, 100 + id, "Student", Role::Student, false}; }
Session asLecturer(int id) { return Session{id, 100 + id, "Lecturer", Role::Faculty, false}; }
Session asAdmin() { return Session{8, 108, "Akosua Badu", Role::Admin, false}; }

struct World {
    FakeStudents students;
    FakeProgrammes programmes;
    FakeCourses courses;
    FakeSemesters semesters;
    FakeOfferings offerings;
    FakeEnrollments enrollments;
    FakeGrades grades;
    FakeFees fees;
    FakeAudit audit;
    GradingService grading{grades, enrollments, offerings, courses, semesters, students, audit};
    FeeService feeService{fees, students, semesters, audit};
    TranscriptService transcripts{grades, students, programmes};
    GraduationService graduation{grades};

    explicit World(bool withSampleGrades) {
        const char* first[] = {"Ama", "Kwame", "Efua", "Yaw", "Akua"};
        const char* last[] = {"Mensah", "Asante", "Darko", "Boateng", "Owusu"};
        for (int id = 1; id <= 5; ++id) {
            Student s;
            s.setPersonId(id);
            s.setFirstName(first[id - 1]);
            s.setPreferredName(first[id - 1]);
            s.setLastName(last[id - 1]);
            s.setIndexNumber("000" + std::to_string(id) + "2030");
            s.setProgrammeId(1);
            students.rows[id] = s;
        }
        courses.rows[1] = Course(1, "CS313", "Intermediate Computer Programming", 1.0, 1);
        courses.rows[2] = Course(2, "CS222", "Data Structures and Algorithms", 1.0, 1);
        courses.rows[3] = Course(3, "MATH221", "Statistics and Probability", 0.5, 1);
        semesters.rows[1] = Semester(1, "Fall 2026", "2026-08-24", "2026-12-18", true);
        semesters.rows[2] = Semester(2, "Spring 2026", "2026-01-12", "2026-05-08", false);
        offerings.rows[1] = CourseOffering(1, 1, 1, 40, 6); // CS313, lecturer 6
        offerings.rows[2] = CourseOffering(2, 2, 1, 30, 7); // CS222, lecturer 7
        offerings.rows[3] = CourseOffering(3, 3, 2, 30, 6); // MATH221 last semester, 6
        for (int id = 1; id <= 5; ++id) {
            enrollments.rows[id] = Enrollment(id, id, 1);
        }
        enrollments.rows[6] = Enrollment(6, 1, 2);
        enrollments.rows[7] = Enrollment(7, 2, 2);
        grades.enrollments = &enrollments;
        grades.offerings = &offerings;
        grades.courses = &courses;
        grades.semesters = &semesters;
        if (withSampleGrades) {
            const double cs313[] = {85.00, 72.50, 64.00, 91.00, 40.00};
            for (int id = 1; id <= 5; ++id) {
                grades.rows[id] = Grade(id, cs313[id - 1], 6);
            }
            grades.rows[6] = Grade(6, 78.00, 7);
            grades.rows[7] = Grade(7, 66.00, 7);
        }
        fees.charges = {FeeCharge(1, 1, "Tuition Fall 2026", 25000),
                        FeeCharge(2, 1, "Tuition Fall 2026", 25000)};
        fees.payments = {Payment(1, 25000, "2026-08-20", PaymentMethod::Bank),
                         Payment(2, 10000, "2026-08-22", PaymentMethod::MobileMoney)};
    }
};

// ---- Tests ------------------------------------------------------------

void testRecordClasses() {
    check(Grade::isValidScore(0) && Grade::isValidScore(100) && Grade::isValidScore(72.25),
          "scores 0, 100 and 72.25 are valid");
    check(!Grade::isValidScore(-0.01) && !Grade::isValidScore(100.01),
          "scores below 0 or above 100 are refused");
    check(!Grade::isValidScore(72.505), "a score with 3 decimals is refused");
    check(GradeScale("A", 80, 84.99, 4.0).contains(84.99) &&
              !GradeScale("A", 80, 84.99, 4.0).contains(85),
          "a grade scale row includes both ends of its range and no more");

    checkThrows<ValidationError>([] { FeeCharge(1, 1, "Tuition", 0).validate(); },
                                 "a charge of 0 is refused");
    checkThrows<ValidationError>([] { FeeCharge(1, 1, "Tuition", 10.005).validate(); },
                                 "a charge with 3 decimals is refused");
    checkThrows<ValidationError>([] { FeeCharge(1, 1, "   ", 10).validate(); },
                                 "a charge needs a description");
    checkThrows<ValidationError>([] { FeeCharge(1, 1, std::string(151, 'x'), 10).validate(); },
                                 "a description over 150 characters is refused");

    checkThrows<ValidationError>(
        [] { Payment(1, 100, "2026-02-30", PaymentMethod::Cash).validate("2026-12-06"); },
        "a payment on 30 February is refused");
    checkThrows<ValidationError>(
        [] { Payment(1, 100, "2026-12-07", PaymentMethod::Cash).validate("2026-12-06"); },
        "a payment dated tomorrow is refused");
    check(paymentMethodFromString("mobile_money") == PaymentMethod::MobileMoney &&
              toString(PaymentMethod::MobileMoney) == "MOBILE_MONEY",
          "payment methods match the MySQL ENUM");
    checkThrows<ValidationError>([] { paymentMethodFromString("PAYPAL"); },
                                 "an unknown payment method is refused");

    check(money::format(25000) == "25,000.00" && money::format(1234567.5) == "1,234,567.50" &&
              money::format(-15) == "-15.00",
          "money is shown with commas and 2 decimals");
}

void testGradingService() {
    {
        World w(false);
        Grade saved = w.grading.enterGrade(asLecturer(6), "CS313", "00012030", 85);
        check(w.grades.rows.count(1) == 1 && same(w.grades.rows[1].score(), 85) &&
                  w.grades.rows[1].enteredBy() == 6,
              "a lecturer grades a student in their course by index number");
        check(saved.letter() == "A+", "the saved grade comes back with its letter (85 = A+)");
        check(w.audit.rows.size() == 1 && w.audit.rows[0].action == "CREATE" &&
                  w.audit.rows[0].entityType == "grade" && w.audit.rows[0].accountId == 106,
              "a new grade is written to the audit log with the lecturer's account");

        w.grading.enterGrade(asLecturer(6), "cs313", "00012030", 79.5);
        check(same(w.grades.rows[1].score(), 79.5) && w.audit.rows.size() == 2 &&
                  w.audit.rows[1].action == "UPDATE" &&
                  w.audit.rows[1].details.find("85.00") != std::string::npos,
              "grading again is a correction, audited with the old score");
    }
    {
        World w(false);
        checkThrows<AccessDeniedError>(
            [&] { w.grading.enterGrade(asLecturer(7), "CS313", "00012030", 85); },
            "a lecturer cannot grade a course they do not teach");
        checkThrows<AccessDeniedError>([&] { w.grading.enterGrade(asLecturer(7), 1, 85); },
                                       "...also when using the enrollment id");
        checkThrows<AccessDeniedError>([&] { w.grading.enterGrade(asStudent(1), 1, 100); },
                                       "a student cannot enter grades");
        checkThrows<AccessDeniedError>([&] { w.grading.enterGrade(asAdmin(), 1, 100); },
                                       "an admin cannot enter grades");
        checkThrows<ValidationError>([&] { w.grading.enterGrade(asLecturer(6), 1, 101); },
                                     "a score of 101 is refused");
        checkThrows<NotFoundError>(
            [&] { w.grading.enterGrade(asLecturer(6), "CS313", "99999999", 50); },
            "an unknown index number is refused");
        checkThrows<NotFoundError>(
            [&] { w.grading.enterGrade(asLecturer(7), "CS222", "00032030", 50); },
            "a student not registered for the course cannot be graded");
        checkThrows<NotFoundError>(
            [&] { w.grading.enterGrade(asLecturer(6), "CS999", "00012030", 50); },
            "an unknown course code is refused");
        w.enrollments.rows[2].drop();
        checkThrows<ValidationError>([&] { w.grading.enterGrade(asLecturer(6), 2, 50); },
                                     "a student who dropped the course cannot be graded");
        check(w.grades.saves == 0 && w.audit.rows.empty(), "nothing was saved by refused grades");
    }
}

void testGradeSheet() {
    World w(true);
    GradeSheet sheet = w.grading.gradeSheet(asLecturer(6), "CS313");
    check(sheet.rows.size() == 5 && sheet.semesterName == "Fall 2026",
          "the grade sheet lists all 5 students of CS313 this semester");
    check(sheet.rows.front().student.lastName() == "Asante" &&
              sheet.rows.back().student.lastName() == "Owusu",
          "the grade sheet is sorted by surname");
    check(sheet.rows.front().grade && sheet.rows.front().grade->letter() == "B",
          "the grade sheet shows each grade with its letter (72.50 = B)");
    checkThrows<AccessDeniedError>([&] { w.grading.gradeSheet(asLecturer(7), "CS313"); },
                                   "a lecturer cannot open another lecturer's grade sheet");
    check(w.grading.letterFor(84.99) == "A" && w.grading.letterFor(85) == "A+" &&
              w.grading.letterFor(44.99) == "F",
          "letters come from the grade scale");
}

void testTranscripts() {
    World w(true);
    // The same numbers v_student_gpa shows for the sample data
    check(same(w.transcripts.build(asAdmin(), 1).gpa(), 3.75), "student 1 CGPA is 3.75");
    check(same(w.transcripts.build(asAdmin(), 2).gpa(), 2.75), "student 2 CGPA is 2.75");
    check(same(w.transcripts.build(asAdmin(), 3).gpa(), 2.00), "student 3 CGPA is 2.00");
    check(same(w.transcripts.build(asAdmin(), 4).gpa(), 4.00), "student 4 CGPA is 4.00");
    check(same(w.transcripts.build(asAdmin(), 5).gpa(), 0.00), "student 5 CGPA is 0.00 (F)");
    check(same(w.transcripts.build(asAdmin(), 5).creditsEarned(), 0.0) &&
              same(w.transcripts.build(asAdmin(), 5).creditsAttempted(), 1.0),
          "a failed course counts as attempted but not earned");
    check(w.transcripts.build(asAdmin(), 1).degreeClass() == "Magna Cum Laude" &&
              w.transcripts.build(asAdmin(), 4).degreeClass() == "Summa Cum Laude" &&
              w.transcripts.build(asAdmin(), 5).degreeClass().empty(),
          "the class at each CGPA follows the Ashesi honours table");

    // Weighted by units and rounded half up, like MySQL ROUND(x, 2)
    w.enrollments.rows[8] = Enrollment(8, 1, 3); // MATH221, Spring 2026
    w.grading.enterGrade(asLecturer(6), "MATH221", "00012030", 85, "Spring 2026");
    // A+ 4.0 x 1.0, B+ 3.5 x 1.0, A+ 4.0 x 0.5 = 9.5 / 2.5 = 3.80
    check(same(w.transcripts.build(asAdmin(), 1).gpa(), 3.80),
          "the CGPA is weighted by units (a 0.5 unit course counts half)");

    Student s;
    std::vector<Grade> eight;
    for (int i = 0; i < 8; ++i) {
        Grade g(1, 50);
        g.setGradePoints(i < 7 ? 4.0 : 1.0);
        g.setCredits(1.0);
        eight.push_back(g);
    }
    check(same(Transcript(s, "", eight, {}).gpa(), 3.63),
          "a CGPA of exactly 3.625 rounds up to 3.63");
    check(Transcript(s, "", {}, {}).print().find("No graded courses yet") != std::string::npos,
          "a transcript with no grades says so");

    const std::string text = w.transcripts.build(asStudent(1), 1).print();
    check(text.find("Ama Mensah") != std::string::npos &&
              text.find("BSc Computer Science (BSC-CS)") != std::string::npos &&
              text.find("Spring 2026") != std::string::npos &&
              text.find("CGPA               : 3.80") != std::string::npos,
          "a student sees their own transcript with name, programme, semesters and CGPA");
    checkThrows<AccessDeniedError>([&] { w.transcripts.build(asStudent(1), 2); },
                                   "a student cannot see another student's transcript");
    checkThrows<AccessDeniedError>([&] { w.transcripts.build(asLecturer(6), 1); },
                                   "a lecturer cannot see transcripts");
    checkThrows<NotFoundError>([&] { w.transcripts.build(asAdmin(), 42); },
                               "a transcript for an unknown student is refused");
}

void testFeeService() {
    World w(false);
    check(same(w.feeService.balance(asAdmin(), 2), 15000) &&
              same(w.feeService.balance(asStudent(2), 2), 15000),
          "student 2 owes 15,000.00 (seen by an admin and by themself)");
    checkThrows<AccessDeniedError>([&] { w.feeService.balance(asStudent(1), 2); },
                                   "a student cannot see another student's fees");
    checkThrows<AccessDeniedError>([&] { w.feeService.balance(asLecturer(6), 2); },
                                   "a lecturer cannot see fees");

    FeeCharge charge =
        w.feeService.recordCharge(asAdmin(), "00032030", "", "Tuition Fall 2026", 25000);
    check(charge.chargeId() == 3 && charge.semesterName() == "Fall 2026" &&
              same(w.feeService.balance(asAdmin(), 3), 25000),
          "an admin charges a student by index number in the current semester");
    check(w.audit.rows.size() == 1 && w.audit.rows[0].entityType == "fee_charge" &&
              w.audit.rows[0].accountId == 108,
          "the charge is written to the audit log with the admin's account");
    checkThrows<AccessDeniedError>(
        [&] { w.feeService.recordCharge(asStudent(3), "00032030", "", "Tuition", 10); },
        "a student cannot record charges");
    checkThrows<NotFoundError>(
        [&] { w.feeService.recordCharge(asAdmin(), "00032030", "Fall 1999", "Tuition", 10); },
        "a charge for an unknown semester is refused");
    checkThrows<NotFoundError>(
        [&] { w.feeService.recordCharge(asAdmin(), "99999999", "", "Tuition", 10); },
        "a charge for an unknown index number is refused");

    Payment payment =
        w.feeService.recordPayment(asAdmin(), "00022030", 15000, todayDate(), PaymentMethod::Card);
    check(payment.recordedBy() == 8 && same(w.feeService.balance(asAdmin(), 2), 0),
          "a payment clears the balance and records which admin entered it");
    checkThrows<ValidationError>(
        [&] {
            w.feeService.recordPayment(asAdmin(), "00022030", 10, "2999-01-01",
                                       PaymentMethod::Cash);
        },
        "a payment dated in the future is refused");

    w.feeService.recordCharge(asAdmin(), "00032030", "", "Library fine", 0.10);
    w.feeService.recordCharge(asAdmin(), "00032030", "", "Lab fee", 0.20);
    FeeStatement statement = w.feeService.statement(asStudent(3), 3);
    check(statement.charges.size() == 3 && same(statement.totalCharged, 25000.30) &&
              same(statement.balance, 25000.30),
          "fee totals are exact (0.10 + 0.20 adds up to 0.30)");
}

void testGraduationService() {
    World w(true);
    w.grades.graduates.push_back(
        GraduateRow{1, "00012030", "Ama", "Mensah", "BSC-CS", 34, 33.5, 3.75, "Magna", 0});
    check(w.graduation.graduatingList(asAdmin()).size() == 1, "an admin sees the graduating list");
    checkThrows<AccessDeniedError>([&] { w.graduation.graduatingList(asStudent(1)); },
                                   "a student cannot see the graduating list");
    checkThrows<AccessDeniedError>([&] { w.graduation.graduatingList(asLecturer(6)); },
                                   "a lecturer cannot see the graduating list");
}

} // namespace

void testRecords(int& passed, int& failed) {
    passedCount = &passed;
    failedCount = &failed;
    std::cout << "\n-- Records (Favour) --\n";
    testRecordClasses();
    testGradingService();
    testGradeSheet();
    testTranscripts();
    testFeeService();
    testGraduationService();
}
