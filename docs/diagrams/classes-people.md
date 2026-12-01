# Class diagram: people module

Draft class diagram for the people module (Inez). Split into 3 parts so each stays readable. The final UML version is drawn in draw.io for the report.

## 1. Domain classes (UARMSCore/people)

```mermaid
classDiagram
    class Person {
        <<abstract>>
        -int personId_
        -string firstName_
        -string middleName_
        -string lastName_
        -string preferredName_
        -string username_
        -string schoolEmail_
        -string phone_
        -bool isActive_
        +fullName() string
        +displayName() string
        +personType() PersonType*
        +validate() void
    }

    class Student {
        -string indexNumber_
        -Date dateOfBirth_
        -Gender gender_
        -string nationality_
        -string address_
        -string personalEmail_
        -string guardianName_
        -string guardianPhone_
        -string previousSchool_
        -string entryQualification_
        -optional~int~ programmeId_
        -int admissionYear_
        -StudentStatus status_
        +graduationYear() int
        +personType() PersonType
        +validate() void
    }

    class Faculty {
        -string staffNumber_
        -string title_
        -string academicRank_
        -optional~int~ departmentId_
        -string specialization_
        -string office_
        +personType() PersonType
        +validate() void
    }

    class AdminStaff {
        -string staffNumber_
        -string jobTitle_
        -string unit_
        -Date hireDate_
        -string office_
        +personType() PersonType
        +validate() void
    }

    class UserAccount {
        -int accountId_
        -int personId_
        -Role role_
        -string passwordHash_
        -bool mustChangePassword_
        -int failedAttempts_
        -optional~DateTime~ lockedUntil_
        -optional~DateTime~ lastLoginAt_
        -bool isActive_
        +isLocked(now) bool
        +recordFailedLogin(now) void
        +recordSuccessfulLogin(now) void
        +unlock() void
    }

    class Role {
        <<enumeration>>
        Admin
        Faculty
        Student
    }

    class StudentStatus {
        <<enumeration>>
        Active
        Suspended
        Withdrawn
        Graduated
    }

    Person <|-- Student
    Person <|-- Faculty
    Person <|-- AdminStaff
    Person "1" -- "1" UserAccount : logs in with
    UserAccount --> Role
    Student --> StudentStatus
```

## 2. Services and interfaces (UARMSCore)

```mermaid
classDiagram
    class AuthService {
        +login(username, password) Session
        +logout(session) void
        +changePassword(session, oldPw, newPw) void
        +unlockAccount(session, accountId) void
        +resetPassword(session, accountId) string
    }

    class PeopleService {
        +createStudent(session, student) Student
        +updateStudent(session, student) void
        +createFaculty(session, faculty) Faculty
        +createAdminStaff(session, staff) AdminStaff
        +deactivatePerson(session, personId) void
        +findStudents(session, search, page) vector~Student~
        +updateMyContact(session, phone, address, personalEmail) void
    }

    class AccessControl {
        +can(role, permission) bool$
        +require(session, permission) void$
    }

    class Session {
        +UserAccount account
        +string displayName
        +Role role
    }

    class UsernameGenerator {
        +make(preferredName, lastName) string
    }

    class IStudentRepository {
        <<interface>>
        +findById(id) optional~Student~
        +findByIndexNumber(no) optional~Student~
        +search(text, limit, offset) vector~Student~
        +add(student) int
        +update(student) void
    }

    class IUserAccountRepository {
        <<interface>>
        +findByUsername(username) optional~UserAccount~
        +add(account) int
        +update(account) void
    }

    class IPasswordHasher {
        <<interface>>
        +hash(password) string
        +verify(password, hash) bool
    }

    class IAuditLog {
        <<interface>>
        +record(accountId, action, entityType, entityId, details) void
    }

    class IIdGenerator {
        <<interface>>
        +nextIndexNumber(admissionYear) string
        +nextStaffNumber(prefix) string
    }

    AuthService --> IUserAccountRepository
    AuthService --> IPasswordHasher
    AuthService --> IAuditLog
    AuthService ..> Session : creates
    PeopleService --> IStudentRepository
    PeopleService --> IIdGenerator
    PeopleService --> IAuditLog
    PeopleService --> UsernameGenerator
    PeopleService ..> AccessControl : checks
    AuthService ..> AccessControl : checks
```

IFacultyRepository and IAdminStaffRepository follow the same shape as IStudentRepository.

## 3. Data classes (UARMSData)

```mermaid
classDiagram
    class Database {
        -Config config_
        +connect() Connection
    }

    class Repository~T~ {
        <<abstract>>
        #Database& db_
        #mapRow(resultSet) T*
    }

    class MySqlStudentRepository
    class MySqlUserAccountRepository
    class MySqlAuditLog
    class MySqlIdGenerator
    class Argon2PasswordHasher {
        +hash(password) string
        +verify(password, hash) bool
    }

    class AppServices {
        +auth() AuthService&
        +people() PeopleService&
    }

    class IStudentRepository {
        <<interface>>
    }
    class IUserAccountRepository {
        <<interface>>
    }
    class IAuditLog {
        <<interface>>
    }
    class IIdGenerator {
        <<interface>>
    }
    class IPasswordHasher {
        <<interface>>
    }

    Repository~T~ <|-- MySqlStudentRepository
    Repository~T~ <|-- MySqlUserAccountRepository
    IStudentRepository <|.. MySqlStudentRepository
    IUserAccountRepository <|.. MySqlUserAccountRepository
    IAuditLog <|.. MySqlAuditLog
    IIdGenerator <|.. MySqlIdGenerator
    IPasswordHasher <|.. Argon2PasswordHasher
    Repository~T~ --> Database
    AppServices *-- Database
    AppServices *-- MySqlStudentRepository
    AppServices *-- Argon2PasswordHasher
```

`AppServices` builds every repository and service once and hands them to the UIs (the composition root).

## Exceptions (UARMSCore/common)

UarmsException derives from `std::runtime_error`.

```mermaid
classDiagram
    class UarmsException {
        <<exception>>
    }
    UarmsException <|-- ValidationException
    UarmsException <|-- NotFoundException
    UarmsException <|-- AuthException
    UarmsException <|-- PermissionDeniedException
    UarmsException <|-- DatabaseException
    AuthException <|-- InvalidCredentialsException
    AuthException <|-- AccountLockedException
```

## Notes

- **Inheritance:** Student, Faculty and AdminStaff inherit from the abstract Person. `personType()` is pure virtual; `validate()` is virtual, and each subclass adds its own checks before calling `Person::validate()`.
- **Encapsulation:** all fields are private with getters and setters (not shown).
- **Dependency Inversion:** services in Core depend only on interfaces; UARMSData provides the MySQL versions.
- **Every service method takes the Session** and calls `AccessControl::require()` first, so the Core enforces roles even if a UI forgets.
- **Login messages** are always "Invalid username or password", so attackers cannot tell which part was wrong.
- **Naming:** classes `PascalCase`, methods `camelCase`, private fields end in `_`.
