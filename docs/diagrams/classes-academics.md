# Class diagram: academics module

Draft class diagram for the academics module (Suzie). Same layout as `classes-people.md`. Tables: `database/02_academics_schema.sql`.

## 1. Domain classes (UARMSCore/academics)

```mermaid
classDiagram
    class Department {
        -int departmentId_
        -string code_
        -string name_
        -bool isActive_
        +validate() void
    }

    class Programme {
        -int programmeId_
        -string code_
        -string name_
        -int departmentId_
        -int durationYears_
        -double creditsRequired_
        -bool isActive_
        +validate() void
    }

    class Course {
        -int courseId_
        -string code_
        -string title_
        -double credits_
        -int departmentId_
        -bool isActive_
        +validate() void
    }

    class Semester {
        -int semesterId_
        -string name_
        -string startDate_
        -string endDate_
        -bool isCurrent_
        -bool isActive_
        +contains(date) bool
        +validate() void
    }

    class CourseOffering {
        -int offeringId_
        -int courseId_
        -int semesterId_
        -optional~int~ lecturerId_
        -int capacity_
        -bool isActive_
        +isFull(enrolled) bool
        +seatsLeft(enrolled) int
        +assignLecturer(lecturerId) void
        +removeLecturer() void
        +isTaughtBy(personId) bool
        +validate() void
    }

    class Enrollment {
        -int enrollmentId_
        -int studentId_
        -int offeringId_
        -EnrollmentStatus status_
        -string enrolledAt_
        +isEnrolled() bool
        +drop() void
        +reEnroll() void
        +validate() void
    }

    class EnrollmentStatus {
        <<enumeration>>
        Enrolled
        Dropped
    }

    Department "1" -- "*" Programme : offers
    Department "1" -- "*" Course : owns
    Course "1" -- "*" CourseOffering : runs as
    Semester "1" -- "*" CourseOffering : schedules
    CourseOffering "1" -- "*" Enrollment : has
    Enrollment --> EnrollmentStatus
```

Links to other modules (not drawn above): Department "employs" Faculty, Programme "enrols" Student, Faculty "teaches" CourseOffering, Student "has" Enrollment (Inez); Enrollment "gets" Grade, Semester "bills" FeeCharge (Favour).

## 2. Services, rules and interfaces (UARMSCore/academics)

```mermaid
classDiagram
    class AcademicService {
        +addDepartment(session, department) Department
        +addProgramme(session, programme) Programme
        +addCourse(session, course) Course
        +addSemester(session, semester) Semester
        +setCurrentSemester(session, semesterId) void
        +createOffering(session, offering) CourseOffering
        +assignLecturer(session, offeringId, lecturerId) void
        +deactivateCourse(session, courseId) void
        +myOfferings(session) vector~CourseOffering~
    }

    class RegistrationService {
        +register(session, studentId, offeringId) Enrollment
        +drop(session, studentId, offeringId) Enrollment
        +myCourses(session) vector~Enrollment~
        +classList(session, offeringId) vector~Enrollment~
    }

    class RegistrationRules {
        +registerStudent(studentId, offeringId) Enrollment
        +dropCourse(studentId, offeringId) Enrollment
        +classList(offeringId) vector~Enrollment~
        -requireOpenOffering(offeringId) CourseOffering
    }

    class IDepartmentRepository {
        <<interface>>
        +findById(id) optional~Department~
        +findByCode(code) optional~Department~
        +findAll(activeOnly) vector~Department~
        +add(department) int
        +update(department) void
    }

    class IProgrammeRepository {
        <<interface>>
        +findById(id) optional~Programme~
        +findByCode(code) optional~Programme~
        +findAll(activeOnly) vector~Programme~
        +forDepartment(departmentId) vector~Programme~
        +add(programme) int
        +update(programme) void
    }

    class ICourseRepository {
        <<interface>>
        +findById(id) optional~Course~
        +findByCode(code) optional~Course~
        +findAll(activeOnly) vector~Course~
        +forDepartment(departmentId) vector~Course~
        +add(course) int
        +update(course) void
    }

    class ISemesterRepository {
        <<interface>>
        +findById(id) optional~Semester~
        +findCurrent() optional~Semester~
        +findAll(activeOnly) vector~Semester~
        +add(semester) int
        +update(semester) void
        +setCurrent(semesterId) void
    }

    class IOfferingRepository {
        <<interface>>
        +findById(id) optional~CourseOffering~
        +find(courseId, semesterId) optional~CourseOffering~
        +forSemester(semesterId) vector~CourseOffering~
        +forLecturer(lecturerId, semesterId) vector~CourseOffering~
        +add(offering) int
        +update(offering) void
    }

    class IEnrollmentRepository {
        <<interface>>
        +findById(id) optional~Enrollment~
        +find(studentId, offeringId) optional~Enrollment~
        +forStudent(studentId) vector~Enrollment~
        +forOffering(offeringId) vector~Enrollment~
        +countFor(offeringId) int
        +add(enrollment) int
        +update(enrollment) void
    }

    AcademicService --> IDepartmentRepository
    AcademicService --> IProgrammeRepository
    AcademicService --> ICourseRepository
    AcademicService --> ISemesterRepository
    AcademicService --> IOfferingRepository
    RegistrationService --> RegistrationRules
    RegistrationRules --> ISemesterRepository
    RegistrationRules --> IOfferingRepository
    RegistrationRules --> IEnrollmentRepository
    AcademicService ..> AccessControl : checks
    RegistrationService ..> AccessControl : checks
    AcademicService --> IAuditLog
    RegistrationService --> IAuditLog
```

`AccessControl`, `Session` and `IAuditLog` come from Inez's part (see `classes-people.md`).

## 3. Data classes (UARMSData/academics)

```mermaid
classDiagram
    class Repository~T~ {
        <<abstract>>
        #Database& db_
        #mapRow(resultSet) T*
    }

    class MySqlDepartmentRepository
    class MySqlProgrammeRepository
    class MySqlCourseRepository
    class MySqlSemesterRepository
    class MySqlOfferingRepository
    class MySqlEnrollmentRepository

    Repository~T~ <|-- MySqlDepartmentRepository
    Repository~T~ <|-- MySqlProgrammeRepository
    Repository~T~ <|-- MySqlCourseRepository
    Repository~T~ <|-- MySqlSemesterRepository
    Repository~T~ <|-- MySqlOfferingRepository
    Repository~T~ <|-- MySqlEnrollmentRepository
    IDepartmentRepository <|.. MySqlDepartmentRepository
    IProgrammeRepository <|.. MySqlProgrammeRepository
    ICourseRepository <|.. MySqlCourseRepository
    ISemesterRepository <|.. MySqlSemesterRepository
    IOfferingRepository <|.. MySqlOfferingRepository
    IEnrollmentRepository <|.. MySqlEnrollmentRepository
```

## Notes

- **Status:** the domain classes, the six interfaces and `RegistrationRules` are built. The two services and the MySQL repositories wait for `Session`, `AccessControl`, `IAuditLog`, `Database` and `Repository<T>`.
- **Who may do what:** ADMIN manages departments, programmes, courses, semesters and offerings. A STUDENT registers and drops only for themself; ADMIN can do it for anyone. FACULTY see class lists only for offerings they teach (`CourseOffering::isTaughtBy`).
- **Registration rules** (`RegistrationRules`): the offering must exist, be active and be in the current semester; the student must not already be registered; the offering must not be full. A student who dropped and comes back gets their old row back, because MySQL allows one row per student per offering. Dropping only works in the current semester.
- **Never delete:** there is no `remove()` on any repository. Courses and offerings are switched off with `isActive_`; enrollments are dropped with `status_`.
- **Seats:** `MySqlEnrollmentRepository` must check capacity and insert in one transaction that locks the offering row (`SELECT ... FOR UPDATE`), so two students cannot take the last seat.
- **Types for now:** dates are `"YYYY-MM-DD"` strings and credits are `double` until the team agrees on a shared `Date` type. `validate()` throws `std::invalid_argument` until the `common/` exceptions exist.
- **Naming:** classes `PascalCase`, methods `camelCase`, private fields end in `_`.
