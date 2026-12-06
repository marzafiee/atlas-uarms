// Atlas UARMS tests for the Academics module. No MySQL needed: the
// services run on small in-memory fakes of the repositories.
// Called from main() in UARMSTests.cpp. Owner: Suzie.

#include "academics/AcademicService.h"
#include "academics/RegistrationService.h"
#include "common/Exceptions.h"

#include <algorithm>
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

// Rows by id, with ids handed out from 1 like AUTO_INCREMENT.
template <typename T> struct Table {
    std::map<int, T> rows;
    int next = 1;

    std::optional<T> byId(int id) const {
        auto it = rows.find(id);
        if (it == rows.end()) {
            return std::nullopt;
        }
        return it->second;
    }
    template <typename Pred> std::optional<T> first(Pred pred) const {
        for (const auto& pair : rows) {
            if (pred(pair.second)) {
                return pair.second;
            }
        }
        return std::nullopt;
    }
    template <typename Pred> std::vector<T> all(Pred pred) const {
        std::vector<T> result;
        for (const auto& pair : rows) {
            if (pred(pair.second)) {
                result.push_back(pair.second);
            }
        }
        return result;
    }
    int insert(int id) { return id == 0 ? next++ : id; }
};

class FakeDepartments : public IDepartmentRepository {
public:
    Table<Department> t;
    std::optional<Department> findById(int id) override { return t.byId(id); }
    std::optional<Department> findByCode(const std::string& code) override {
        return t.first([&](const Department& d) { return d.code() == code; });
    }
    std::vector<Department> findAll(bool activeOnly) override {
        return t.all([&](const Department& d) { return !activeOnly || d.isActive(); });
    }
    int add(Department& d) override {
        d.setDepartmentId(t.insert(0));
        t.rows[d.departmentId()] = d;
        return d.departmentId();
    }
    void update(const Department& d) override { t.rows[d.departmentId()] = d; }
};

class FakeProgrammes : public IProgrammeRepository {
public:
    Table<Programme> t;
    std::optional<Programme> findById(int id) override { return t.byId(id); }
    std::optional<Programme> findByCode(const std::string& code) override {
        return t.first([&](const Programme& p) { return p.code() == code; });
    }
    std::vector<Programme> findAll(bool activeOnly) override {
        return t.all([&](const Programme& p) { return !activeOnly || p.isActive(); });
    }
    std::vector<Programme> forDepartment(int id) override {
        return t.all([&](const Programme& p) { return p.departmentId() == id; });
    }
    int add(Programme& p) override {
        p.setProgrammeId(t.insert(0));
        t.rows[p.programmeId()] = p;
        return p.programmeId();
    }
    void update(const Programme& p) override { t.rows[p.programmeId()] = p; }
};

class FakeCourses : public ICourseRepository {
public:
    Table<Course> t;
    std::optional<Course> findById(int id) override { return t.byId(id); }
    std::optional<Course> findByCode(const std::string& code) override {
        return t.first([&](const Course& c) { return c.code() == code; });
    }
    std::vector<Course> findAll(bool activeOnly) override {
        return t.all([&](const Course& c) { return !activeOnly || c.isActive(); });
    }
    std::vector<Course> forDepartment(int id) override {
        return t.all([&](const Course& c) { return c.departmentId() == id; });
    }
    int add(Course& c) override {
        c.setCourseId(t.insert(0));
        t.rows[c.courseId()] = c;
        return c.courseId();
    }
    void update(const Course& c) override { t.rows[c.courseId()] = c; }
};

class FakeSemesters : public ISemesterRepository {
public:
    Table<Semester> t;
    std::optional<Semester> findById(int id) override { return t.byId(id); }
    std::optional<Semester> findByName(const std::string& name) override {
        return t.first([&](const Semester& s) { return s.name() == name; });
    }
    std::optional<Semester> findCurrent() override {
        return t.first([](const Semester& s) { return s.isCurrent(); });
    }
    std::vector<Semester> findAll(bool activeOnly) override {
        return t.all([&](const Semester& s) { return !activeOnly || s.isActive(); });
    }
    int add(Semester& s) override {
        s.setSemesterId(t.insert(0));
        t.rows[s.semesterId()] = s;
        return s.semesterId();
    }
    void update(const Semester& s) override { t.rows[s.semesterId()] = s; }
    void setCurrent(int id) override {
        for (auto& pair : t.rows) {
            pair.second.setCurrent(pair.first == id);
        }
    }
};

class FakeOfferings : public IOfferingRepository {
public:
    Table<CourseOffering> t;
    std::optional<CourseOffering> findById(int id) override { return t.byId(id); }
    std::optional<CourseOffering> find(int courseId, int semesterId) override {
        return t.first([&](const CourseOffering& o) {
            return o.courseId() == courseId && o.semesterId() == semesterId;
        });
    }
    std::vector<CourseOffering> forSemester(int semesterId) override {
        return t.all([&](const CourseOffering& o) { return o.semesterId() == semesterId; });
    }
    std::vector<CourseOffering> forLecturer(int lecturerId, int semesterId) override {
        return t.all([&](const CourseOffering& o) {
            return o.isTaughtBy(lecturerId) && o.semesterId() == semesterId;
        });
    }
    int add(CourseOffering& o) override {
        o.setOfferingId(t.insert(0));
        t.rows[o.offeringId()] = o;
        return o.offeringId();
    }
    void update(const CourseOffering& o) override { t.rows[o.offeringId()] = o; }
};

class FakeEnrollments : public IEnrollmentRepository {
public:
    Table<Enrollment> t;
    std::optional<Enrollment> findById(int id) override { return t.byId(id); }
    std::optional<Enrollment> find(int studentId, int offeringId) override {
        return t.first([&](const Enrollment& e) {
            return e.studentId() == studentId && e.offeringId() == offeringId;
        });
    }
    std::vector<Enrollment> forStudent(int studentId) override {
        return t.all([&](const Enrollment& e) { return e.studentId() == studentId; });
    }
    std::vector<Enrollment> forOffering(int offeringId) override {
        return t.all(
            [&](const Enrollment& e) { return e.offeringId() == offeringId && e.isEnrolled(); });
    }
    int countFor(int offeringId) override {
        return static_cast<int>(forOffering(offeringId).size());
    }
    int add(Enrollment& e) override {
        e.setEnrollmentId(t.insert(0));
        t.rows[e.enrollmentId()] = e;
        return e.enrollmentId();
    }
    void update(const Enrollment& e) override { t.rows[e.enrollmentId()] = e; }
};

class FakeStudents : public IStudentRepository {
public:
    std::map<int, Student> rows;
    std::optional<Student> findById(int id) override {
        auto it = rows.find(id);
        if (it == rows.end()) {
            return std::nullopt;
        }
        return it->second;
    }
    std::optional<Student> findByIndexNumber(const std::string& index) override {
        for (auto& pair : rows) {
            if (pair.second.indexNumber() == index) {
                return pair.second;
            }
        }
        return std::nullopt;
    }
    std::vector<Student> search(const std::string&, int, int) override { return {}; }
    int add(Student& s) override {
        rows[s.personId()] = s;
        return s.personId();
    }
    void update(const Student& s) override { rows[s.personId()] = s; }
};

class FakeFaculty : public IFacultyRepository {
public:
    std::map<int, Faculty> rows;
    std::optional<Faculty> findById(int id) override {
        auto it = rows.find(id);
        if (it == rows.end()) {
            return std::nullopt;
        }
        return it->second;
    }
    std::optional<Faculty> findByStaffNumber(const std::string& number) override {
        for (auto& pair : rows) {
            if (pair.second.staffNumber() == number) {
                return pair.second;
            }
        }
        return std::nullopt;
    }
    std::vector<Faculty> search(const std::string&, int, int) override { return {}; }
    int add(Faculty& f) override {
        rows[f.personId()] = f;
        return f.personId();
    }
    void update(const Faculty& f) override { rows[f.personId()] = f; }
};

class FakeAudit : public IAuditLog {
public:
    std::vector<std::string> actions;
    void record(int, const std::string& action, const std::string& entityType, int,
                const std::string&) override {
        actions.push_back(action + " " + entityType);
    }
    bool has(const std::string& entry) const {
        return std::find(actions.begin(), actions.end(), entry) != actions.end();
    }
};

// ---- the sample university (same as database/04_seed.sql) ------------

Student makeStudent(int id, const std::string& first, const std::string& last,
                    const std::string& index) {
    Student s;
    s.setPersonId(id);
    s.setFirstName(first);
    s.setLastName(last);
    s.setPreferredName(first);
    s.setIndexNumber(index);
    s.setStatus(StudentStatus::Active);
    return s;
}

Faculty makeLecturer(int id, const std::string& first, const std::string& last,
                     const std::string& staffNumber) {
    Faculty f;
    f.setPersonId(id);
    f.setFirstName(first);
    f.setLastName(last);
    f.setPreferredName(first);
    f.setTitle("Dr.");
    f.setStaffNumber(staffNumber);
    return f;
}

Session sessionFor(int personId, Role role) {
    Session s;
    s.personId = personId;
    s.accountId = personId + 100;
    s.role = role;
    return s;
}

struct University {
    FakeDepartments departments;
    FakeProgrammes programmes;
    FakeCourses courses;
    FakeSemesters semesters;
    FakeOfferings offerings;
    FakeEnrollments enrollments;
    FakeStudents students;
    FakeFaculty faculty;
    FakeAudit audit;
    AcademicService academics{departments, programmes,  courses, semesters,
                              offerings,   enrollments, faculty, audit};
    RegistrationService registration{semesters, offerings, enrollments, courses,
                                     students,  faculty,   audit};

    Session admin = sessionFor(8, Role::Admin);
    Session kofi = sessionFor(6, Role::Faculty);  // FAC0001
    Session abena = sessionFor(7, Role::Faculty); // FAC0002
    Session ama = sessionFor(1, Role::Student);
    Session kwame = sessionFor(2, Role::Student);

    University() {
        students.rows[1] = makeStudent(1, "Ama", "Mensah", "00012030");
        students.rows[2] = makeStudent(2, "Kwame", "Asante", "00022030");
        students.rows[3] = makeStudent(3, "Efua", "Darko", "00032030");
        faculty.rows[6] = makeLecturer(6, "Kofi", "Adjei", "FAC0001");
        faculty.rows[7] = makeLecturer(7, "Abena", "Quaye", "FAC0002");

        academics.addDepartment(admin, Department(0, "CSIS", "Computer Science"));
        academics.addCourse(admin, Course(0, "CS313", "Intermediate Programming", 1.0, 1));
        academics.addCourse(admin, Course(0, "CS222", "Data Structures", 1.0, 1));
        academics.addCourse(admin, Course(0, "MATH221", "Statistics", 0.5, 1));
        academics.addSemester(admin, Semester(0, "Spring 2026", "2026-01-12", "2026-05-08"));
        academics.addSemester(admin, Semester(0, "Fall 2026", "2026-08-24", "2026-12-18"));
        academics.setCurrentSemester(admin, "Fall 2026");
        academics.createOffering(admin, "CS313", "Fall 2026", 2);
        academics.assignLecturer(admin, "CS313", "Fall 2026", "FAC0001");
        academics.createOffering(admin, "CS222", "Fall 2026", 30);
        academics.createOffering(admin, "CS222", "Spring 2026", 30);
    }
};

// ---- tests ------------------------------------------------------------

void testDomainClasses() {
    std::cout << "\n-- Academics: classes --\n";
    checkThrows<ValidationError>([] { Course(0, "CS1", "Title", 0.0, 1).validate(); },
                                 "a course needs credits above 0");
    checkThrows<ValidationError>([] { Course(0, " ", "Title", 1.0, 1).validate(); },
                                 "a course needs a code");
    checkThrows<ValidationError>([] { Programme(0, "P", "Name", 1, 9).validate(); },
                                 "a programme lasts 1 to 8 years");
    checkThrows<ValidationError>([] { Semester(0, "S", "2026-12-18", "2026-08-24").validate(); },
                                 "a semester must end after it starts");
    checkThrows<ValidationError>([] { Semester(0, "S", "2026-02-30", "2026-05-08").validate(); },
                                 "a semester date must be a real day");

    Semester fall(1, "Fall 2026", "2026-08-24", "2026-12-18");
    check(fall.contains("2026-08-24") && fall.contains("2026-12-18") &&
              !fall.contains("2027-01-04"),
          "Semester::contains() includes the first and last day");

    CourseOffering offering(1, 1, 1, 40, 6);
    check(!offering.isFull(39) && offering.isFull(40) && offering.seatsLeft(38) == 2,
          "CourseOffering::isFull() and seatsLeft() count seats");
    check(offering.isTaughtBy(6) && !offering.isTaughtBy(7), "isTaughtBy() checks the lecturer");

    Enrollment enrollment(1, 1, 1);
    enrollment.drop();
    check(!enrollment.isEnrolled(), "drop() keeps the row and marks it DROPPED");
    checkThrows<ValidationError>([&] { enrollment.drop(); }, "dropping twice is refused");
    enrollment.reEnroll();
    check(enrollment.isEnrolled(), "reEnroll() brings a dropped course back");
    check(enrollmentStatusFromString(toString(EnrollmentStatus::Dropped)) ==
              EnrollmentStatus::Dropped,
          "EnrollmentStatus converts to and from MySQL text");
}

void testAcademicService() {
    std::cout << "\n-- Academics: AcademicService --\n";
    University u;

    check(u.academics.getCourse(u.ama, " cs313 ").code() == "CS313",
          "course codes are found in any case and spacing");
    checkThrows<AccessDeniedError>(
        [&] { u.academics.addCourse(u.ama, Course(0, "X1", "X", 1.0, 1)); },
        "a student cannot add courses");
    checkThrows<ValidationError>(
        [&] { u.academics.addCourse(u.admin, Course(0, "cs313", "Copy", 1.0, 1)); },
        "a course code can only be used once");
    checkThrows<ValidationError>(
        [&] { u.academics.addCourse(u.admin, Course(0, "X2", "No dept", 1.0, 99)); },
        "a course needs an existing department");
    check(u.audit.has("CREATE course"), "adding a course is written to the audit log");

    check(u.academics.currentSemester(u.ama).name() == "Fall 2026",
          "setCurrentSemester() sets the current semester");
    u.academics.addSemester(u.admin, Semester(0, "Spring 2027", "2027-01-11", "2027-05-07"));
    check(u.academics.currentSemester(u.ama).name() == "Fall 2026",
          "a new semester is not current until it is set");

    checkThrows<ValidationError>(
        [&] { u.academics.createOffering(u.admin, "CS313", "Fall 2026", 10); },
        "one offering per course per semester");
    checkThrows<NotFoundError>(
        [&] { u.academics.createOffering(u.admin, "CS999", "Fall 2026", 10); },
        "offering an unknown course is refused");
    checkThrows<NotFoundError>(
        [&] { u.academics.assignLecturer(u.admin, "CS222", "Fall 2026", "FAC9999"); },
        "assigning an unknown staff number is refused");

    OfferingInfo cs313 = u.academics.getOffering(u.ama, "CS313", "Fall 2026");
    check(cs313.lecturerName == "Dr. Kofi Adjei" && cs313.lecturerStaffNumber == "FAC0001",
          "an offering shows its lecturer by name and staff number");
    check(u.academics.offeringsIn(u.ama, "Fall 2026").size() == 2,
          "the catalogue lists this semester's offerings");
    check(u.academics.myTeaching(u.kofi).size() == 1 && u.academics.myTeaching(u.abena).empty(),
          "a lecturer sees only the courses they teach");

    u.registration.registerForCourse(u.ama, 1, "CS313");
    checkThrows<ValidationError>([&] { u.academics.setCapacity(u.admin, "CS313", "Fall 2026", 0); },
                                 "capacity cannot go below the registered students");
    checkThrows<ValidationError>([&] { u.academics.cancelOffering(u.admin, "CS313", "Fall 2026"); },
                                 "an offering with students cannot be cancelled");
    checkThrows<ValidationError>([&] { u.academics.setCourseActive(u.admin, "CS313", false); },
                                 "a course offered this semester cannot be switched off");

    u.academics.cancelOffering(u.admin, "CS222", "Fall 2026");
    check(u.academics.offeringsIn(u.ama, "Fall 2026").size() == 1,
          "a cancelled offering leaves the catalogue");
    u.academics.createOffering(u.admin, "CS222", "Fall 2026", 25);
    check(u.offerings.t.rows.size() == 3 &&
              u.academics.getOffering(u.ama, "CS222", "Fall 2026").offering.capacity() == 25,
          "offering a cancelled course again reuses its row");

    u.academics.setCourseActive(u.admin, "MATH221", false);
    checkThrows<ValidationError>(
        [&] { u.academics.createOffering(u.admin, "MATH221", "Fall 2026", 10); },
        "a switched-off course cannot be offered");
}

void testRegistrationService() {
    std::cout << "\n-- Academics: RegistrationService --\n";
    University u;

    Enrollment first = u.registration.registerForCourse(u.ama, 1, "cs313");
    check(first.enrollmentId() > 0 && first.isEnrolled(), "a student registers for a course");
    check(u.audit.has("REGISTER enrollment"), "registering is written to the audit log");
    checkThrows<ValidationError>([&] { u.registration.registerForCourse(u.ama, 1, "CS313"); },
                                 "registering twice is refused");
    checkThrows<AccessDeniedError>([&] { u.registration.registerForCourse(u.ama, 2, "CS313"); },
                                   "a student cannot register someone else");
    checkThrows<AccessDeniedError>([&] { u.registration.registerForCourse(u.kofi, 1, "CS222"); },
                                   "a lecturer cannot register students");

    u.registration.registerForCourse(u.admin, 2, "CS313"); // admin for Kwame: now full (2 seats)
    checkThrows<ValidationError>([&] { u.registration.registerForCourse(u.admin, 3, "CS313"); },
                                 "a full course is refused");

    u.registration.dropCourse(u.kwame, 2, "CS313");
    check(u.registration.coursesOf(u.kwame, 2).empty(), "a dropped course leaves my courses");
    u.registration.registerForCourse(u.admin, 3, "CS313"); // Efua takes the freed seat
    checkThrows<ValidationError>([&] { u.registration.registerForCourse(u.kwame, 2, "CS313"); },
                                 "the freed seat is gone again");
    u.registration.dropCourse(u.ama, 1, "CS313");
    Enrollment back = u.registration.registerForCourse(u.kwame, 2, "CS313");
    check(back.enrollmentId() == 2 && u.enrollments.t.rows.size() == 3,
          "coming back after a drop reuses the old row");

    checkThrows<NotFoundError>([&] { u.registration.registerForCourse(u.ama, 1, "MATH221"); },
                               "a course not offered this semester is refused");

    Student suspended = u.students.rows[1];
    suspended.setStatus(StudentStatus::Suspended);
    u.students.rows[1] = suspended;
    checkThrows<ValidationError>([&] { u.registration.registerForCourse(u.ama, 1, "CS222"); },
                                 "a suspended student cannot register");
    suspended.setStatus(StudentStatus::Active);
    u.students.rows[1] = suspended;

    u.registration.registerForCourse(u.ama, 1, "CS222");
    std::vector<RegisteredCourse> mine = u.registration.coursesOf(u.ama, 1);
    check(mine.size() == 1 && mine[0].course.code() == "CS222", "my courses lists what I take");
    checkThrows<AccessDeniedError>([&] { u.registration.coursesOf(u.ama, 2); },
                                   "a student cannot see another student's courses");
    u.academics.setCapacity(u.admin, "CS313", "Fall 2026", 3); // one more seat for Ama
    u.registration.registerForCourse(u.ama, 1, "CS313");
    check(u.registration.currentCredits(u.ama, 1) == 2.0, "registered units add up");

    std::vector<ClassListEntry> list = u.registration.classList(u.kofi, "CS313");
    check(list.size() == 3 && list[0].student.lastName() == "Asante" &&
              list[1].student.lastName() == "Darko" && list[2].student.lastName() == "Mensah",
          "the class list is sorted by surname");
    check(u.registration.classList(u.admin, "CS313").size() == 3,
          "an admin can see any class list");
    checkThrows<AccessDeniedError>([&] { u.registration.classList(u.abena, "CS313"); },
                                   "a lecturer cannot see another lecturer's class list");
    checkThrows<AccessDeniedError>([&] { u.registration.classList(u.ama, "CS313"); },
                                   "a student cannot see class lists");

    u.semesters.setCurrent(0);
    checkThrows<ValidationError>([&] { u.registration.registerForCourse(u.ama, 1, "CS313"); },
                                 "with no current semester registration is closed");
}

} // namespace

// Adds its results to the totals in UARMSTests.cpp.
void testAcademics(int& passed, int& failed) {
    passedCount = &passed;
    failedCount = &failed;
    testDomainClasses();
    testAcademicService();
    testRegistrationService();
}
