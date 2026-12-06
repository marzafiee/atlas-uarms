-- =====================================================================
--  ATLAS UARMS: THE FULL DATABASE IN ONE FILE
--  Matches the class diagram (53 classes, 70 relationships) and the
--  tables Inez has already built.
--  Needs MySQL 8.0.30 or newer (we use 8.4).
-- =====================================================================
--
--  WHAT THIS FILE IS
--    The whole uarms database in one script: every table, view,
--    trigger and starting row, plus sample data at the end.
--    It is exactly the same as running the 5 files in the repo's
--    database/ folder (00 to 04) one after the other.
--
--    Use THIS file to read and understand the database, and to build
--    it in one go. When you CHANGE your own tables, edit your own
--    numbered file in the repo (Suzie: 02, Favour: 03), never this
--    one. That way nobody edits the same file and Git never clashes.
--
--  HOW TO USE (MySQL Workbench)
--    1. Connect as root
--    2. File > Open SQL Script > this file
--    3. Click the lightning bolt (run all)
--    4. Scroll to the result tabs at the end and compare them with the
--       expected results written next to each check
--    You can run it as often as you like. It deletes the uarms database
--    and builds it again, so ALL DATA in uarms is lost each time.
--
--  WHAT IS INSIDE (in run order)
--    PART 0  reset + the app's MySQL account          owner: Inez
--    PART 1  people and security                      owner: Inez
--            persons, students, faculty, admin_staff,
--            user_accounts, audit_log, id_counters, 4 triggers
--    PART 2  academics                                owner: Suzie
--            departments, programmes, courses, semesters,
--            course_offerings, enrollments
--    PART 3  records                                  owner: Favour
--            grade_scale, grades, degree_classes, fee_charges,
--            payments, 4 views, grade scale and honours rows
--    PART 4  sample data (fixed IDs)            owners: each their part
--    Total: 18 tables and 4 views.
--
--  WHO OWNS WHAT, AND WHAT YOU DO ON YOUR END
--
--    Inez (People_Inez, Common_Inez, UI_Inez, CompositionRoot_Inez)
--      Tables  : PART 1
--      Classes : Person, Student, Faculty, AdminStaff, UserAccount
--      Services: AuthService, PeopleService
--      C++ data: MySqlStudentRepository, MySqlUserAccountRepository,
--                MySqlAuditLog, Argon2PasswordHasher, Database,
--                Repository<T>, AppServices
--
--    Suzie (Academics_Suzie)
--      Tables  : PART 2, and sample data sections 1 and 3 of PART 4
--      Classes : Department, Programme, Course, Semester,
--                CourseOffering, Enrollment
--      Services: AcademicService, RegistrationService
--      C++ data: MySqlCourseRepository, MySqlEnrollmentRepository
--                (Department, Programme, Semester and CourseOffering
--                get repositories shaped like ICourseRepository)
--      To do   : 1. Build the database with this file
--                2. Read every table card in PART 2
--                3. Write your classes using the column list in each
--                   card (UML attribute -> column is written out)
--                4. Need a new column? Add it in database/02 in the
--                   repo, merge it, and tell the team
--
--    Favour (Records_Favour)
--      Tables  : PART 3, and sample data section 4 of PART 4
--      Classes : GradeScale, Grade, DegreeClass, FeeCharge, Payment,
--                Transcript (no table, it is built from the views)
--      Services: GradingService, FeeService, TranscriptService,
--                GraduationService
--      C++ data: MySqlGradeRepository, MySqlFeeRepository
--      To do   : 1. Build the database with this file
--                2. Read every table card and view in PART 3
--                3. Check the grade scale rows at the end of PART 3
--                   against "Grading Guidelines" in the Ashesi Student
--                   Handbook and fix them in database/03 in the repo.
--                   They are placeholders until then.
--                4. Write your classes using the column list in each
--                   card. Need a new column? Add it in database/03,
--                   merge it, and tell the team
--
--  HOW TO READ A TABLE CARD
--    Every table starts with a comment card like this:
--      UML class   : the class on the diagram this table stores
--      UML -> SQL  : each UML attribute and its column name
--      Not on UML  : real columns the diagram leaves out to stay tidy
--                    (the C++ class still gets a field for each one
--                    it uses)
--      UML links   : each association line on the diagram and the
--                    foreign key column that stores it
--      C++ code    : the repository class that reads and writes it
--      Services    : the service methods that use it
--      Who changes : which role may add or change rows
--
--  HOW A UML CLASS BECOMES A TABLE
--    class Student            ->  table students (plural, snake_case)
--    attribute indexNumber_   ->  column index_number (no trailing _)
--    "1 to *" association     ->  a foreign key column on the "*" side
--    "1 to 0..1" association  ->  a foreign key column that is UNIQUE
--    "inherits" arrow         ->  the child table's primary key is
--                                 also a foreign key to the parent
--                                 (students.person_id -> persons)
--    Transcript               ->  no table: views build it on demand
--
--  UML LINKS AND THEIR FOREIGN KEYS
--    Student, Faculty, AdminStaff inherit Person   person_id -> persons
--    Person "logs in with" UserAccount [1 to 1]    user_accounts.person_id
--    Department "offers" Programme [1 to *]        programmes.department_id
--    Department "owns" Course [1 to *]             courses.department_id
--    Department "employs" Faculty [1 to *]         faculty.department_id
--    Programme "enrols" Student [1 to *]           students.programme_id
--    Course "runs as" CourseOffering [1 to *]      course_offerings.course_id
--    Semester "schedules" CourseOffering [1 to *]  course_offerings.semester_id
--    Faculty "teaches" CourseOffering [1 to *]     course_offerings.lecturer_id
--    Student "has" Enrollment [1 to *]             enrollments.student_id
--    CourseOffering "has" Enrollment [1 to *]      enrollments.offering_id
--    Enrollment "gets" Grade [1 to 0..1]           grades.enrollment_id (UNIQUE)
--    GradeScale "grades" Grade [1 to *]            no FK: matched by score
--    Student "owes" FeeCharge [1 to *]             fee_charges.student_id
--    Semester "bills" FeeCharge [1 to *]           fee_charges.semester_id
--    Student "pays" Payment [1 to *]               payments.student_id
--    Student 1 to * Transcript                     no table: the views
--    Not drawn on the UML: grades.entered_by -> faculty,
--      payments.recorded_by -> admin_staff,
--      audit_log.account_id -> user_accounts
--
--  TEAM RULES
--    1. Read anything, write only your own: you may JOIN any table, but
--       only your own C++ code adds or changes rows in your tables.
--    2. Names are agreed. Do not rename a table or column without
--       telling the team.
--    3. We never delete rows. We switch them off (is_active = FALSE or
--       a status column). The app's MySQL account has no DELETE right.
--    4. Changed a table? Edit your own numbered file in the repo, merge
--       it, post "schema changed" in the chat. Everyone rebuilds.
--    5. Missing a table you need from a teammate? Make a placeholder on
--       your own computer only. Never commit it.
--
--  NAMING AND TYPES
--    Tables     : plural snake_case (course_offerings). Exceptions that
--                 read as one group: faculty, admin_staff, audit_log,
--                 grade_scale
--    Keys       : <singular>_id (course_id); people tables use person_id
--    Links      : student_id -> students(person_id),
--                 lecturer_id -> faculty(person_id)
--    Constraints: fk_ / chk_ / uq_ / idx_ + table + what
--    Every table: created_at and updated_at (audit_log only created_at),
--                 is_active where rows can be switched off,
--                 ON DELETE RESTRICT on every foreign key,
--                 InnoDB, utf8mb4
--    Money      : DECIMAL(10,2), never FLOAT or DOUBLE
--    Scores     : DECIMAL(5,2)    GPA and grade points: DECIMAL(3,2)
--    Credits    : DECIMAL(3,1)    (Ashesi units, e.g. 1.0 or 0.5)
--
--  DECIDED BY THE TEAM
--    Login is persons.username (first.last). school_email is built by
--    MySQL from it. user_accounts holds only security data.
--    Passwords: Argon2id hash from libsodium, never the real password.
--    Gender: MALE or FEMALE.
--    Degree classes: Ashesi's honours with the brief's classes in
--    brackets, e.g. Cum Laude (First Class). Both scales are in the
--    Ashesi Academic Catalog 2026-2027, section 1.6.
--    Graduating list: Ashesi rules from the same catalog, section 1.5:
--    at least 33.5 units, CGPA 2.00 or more, all fees paid.
--    The grade letter is looked up from grade_scale, not stored.
--    One offering per course per semester. One current semester.
--
--  NO LOGINS YET
--    The sample data has no user_accounts rows, because a password
--    hash must come from the app's Argon2PasswordHasher. The app will
--    create the first admin account.
-- =====================================================================


-- #####################################################################
-- PART 0: RESET AND THE APP ACCOUNT
-- Owner: Inez
-- UML: the MySQL box under the class Database (Data_Repositories).
-- Database::connect() opens a connection to this schema as uarms_app.
-- (In the repo this part is database/00_reset.sql)
-- #####################################################################

DROP SCHEMA IF EXISTS uarms;
CREATE SCHEMA uarms CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci;
USE uarms;

-- ---------------------------------------------------------------------
-- The app's own MySQL account (Security constraint: least privilege)
-- ---------------------------------------------------------------------
-- The C++ app never logs in to MySQL as root. It uses uarms_app, which
-- can only read, add and change rows inside uarms. It has no DELETE
-- right, because we deactivate records (is_active, status) instead of
-- deleting them. It also cannot create, change or drop tables.
-- The account survives a reset, so running this file again is safe.
-- It is made for both localhost and 127.0.0.1, because MySQL treats
-- them as two separate accounts.
-- PASSWORD: replace CHANGE_ME below with your own password before you
-- run this, and put the same password in db.ini on your computer
-- (db.ini is not in Git). Never commit your real password.
-- If you already made uarms_app earlier, it keeps your old password.
CREATE USER IF NOT EXISTS 'uarms_app'@'localhost' IDENTIFIED BY 'CHANGE_ME';
CREATE USER IF NOT EXISTS 'uarms_app'@'127.0.0.1' IDENTIFIED BY 'CHANGE_ME';
-- Remove any older, wider rights first (for example DELETE), then give
-- exactly these three.
REVOKE IF EXISTS ALL PRIVILEGES ON uarms.* FROM 'uarms_app'@'localhost', 'uarms_app'@'127.0.0.1';
GRANT SELECT, INSERT, UPDATE ON uarms.* TO 'uarms_app'@'localhost', 'uarms_app'@'127.0.0.1';


-- #####################################################################
-- PART 1: PEOPLE AND SECURITY
-- Owner: Inez
-- UML package People_Inez: Person, Student, Faculty, AdminStaff,
-- UserAccount. Used by AuthService and PeopleService through
-- MySqlStudentRepository, MySqlUserAccountRepository, MySqlAuditLog.
-- (In the repo this part is database/01_people_schema.sql)
-- #####################################################################

USE uarms;


-- =====================================================================
-- TABLE persons
--   UML class   : Person (abstract)                 package People_Inez
--   What it is  : the details every person has. Person is abstract, so
--                 a row here is always paired with ONE row in students,
--                 faculty or admin_staff that has the same person_id.
--                 This is how the C++ inheritance is stored in MySQL
--                 ("class table inheritance").
--   UML -> SQL  : personId_ -> person_id      firstName_ -> first_name
--                 lastName_ -> last_name      preferredName_ -> preferred_name
--                 username_ -> username       personType() -> person_type
--   Not on UML  : middle_name, school_email, phone, is_active,
--                 created_at, updated_at
--   UML links   : Student, Faculty, AdminStaff inherit from Person
--                   = their person_id points here
--                 Person "logs in with" UserAccount [1 to 1]
--                   = user_accounts.person_id points here
--   C++ code    : MySqlStudentRepository (IStudentRepository) saves the
--                 persons row and the students row in ONE transaction.
--                 MySqlUserAccountRepository::findByUsername() looks up
--                 the username here during login.
--   Services    : PeopleService.createStudent(), updateMyContact(),
--                 deactivatePerson(); AuthService.login()
--   Who changes : ADMIN creates people and deactivates them. A person
--                 may change only their own contact details (phone).
--                 Only ADMIN may change a username.
-- =====================================================================
CREATE TABLE persons (
    person_id      INT AUTO_INCREMENT PRIMARY KEY,
    person_type    ENUM('STUDENT', 'FACULTY', 'ADMIN') NOT NULL,  -- PersonType enum
    first_name     VARCHAR(50) NOT NULL,
    middle_name    VARCHAR(50) NULL,
    last_name      VARCHAR(50) NOT NULL,
    preferred_name VARCHAR(50) NOT NULL,
    -- Login name: preferred name + last name, lowercase, e.g. ama.mensah.
    -- The C++ code adds a number if it is taken (ama.mensah2).
    username       VARCHAR(80) NOT NULL UNIQUE,
    -- MySQL builds the school email from the username by itself, so the
    -- two can never disagree and nobody can type a wrong email.
    school_email   VARCHAR(120)
        GENERATED ALWAYS AS (CONCAT(username, '@ashesi.edu.gh')) STORED UNIQUE,
    phone          VARCHAR(20) NULL,
    -- We never delete people. deactivatePerson() sets this to FALSE.
    is_active      BOOLEAN NOT NULL DEFAULT TRUE,
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    -- Scalability: searching by surname stays fast with many people
    INDEX idx_persons_last_name (last_name)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE students
--   UML class   : Student, inherits Person          package People_Inez
--   What it is  : the student part of a person. person_id is BOTH the
--                 primary key and a foreign key to persons.
--   UML -> SQL  : indexNumber_ -> index_number   programmeId_ -> programme_id
--                 admissionYear_ -> admission_year   status_ -> status
--   Not on UML  : date_of_birth, gender, nationality, address,
--                 personal_email, guardian_name, guardian_phone,
--                 previous_school, entry_qualification, timestamps
--   UML links   : Student inherits Person = person_id -> persons
--                 Programme "enrols" Student [1 to *]
--                   = programme_id -> programmes (Suzie). The foreign key
--                   is added at the end of 02, because programmes does
--                   not exist yet when this file runs. programme_id may
--                   be NULL until a programme is set, so in the database
--                   the Programme end is really 0..1.
--                 Other tables point here: enrollments (Suzie),
--                 fee_charges and payments (Favour) use student_id =
--                 students.person_id.
--   C++ code    : MySqlStudentRepository (IStudentRepository):
--                 findById(id), add(student), update(student)
--   Services    : PeopleService.createStudent()
--                 Student::graduationYear() uses admission_year and the
--                 programme's duration_years.
--   Who changes : ADMIN. A student may change only address and
--                 personal_email (updateMyContact).
-- =====================================================================
CREATE TABLE students (
    person_id           INT PRIMARY KEY,
    index_number        CHAR(8) NOT NULL UNIQUE,     -- 8 digits, from id_counters
    date_of_birth       DATE NOT NULL,
    gender              ENUM('MALE', 'FEMALE') NOT NULL,
    nationality         VARCHAR(60) NOT NULL,
    address             VARCHAR(200) NULL,
    personal_email      VARCHAR(120) NULL,
    guardian_name       VARCHAR(100) NULL,
    guardian_phone      VARCHAR(20) NULL,
    previous_school     VARCHAR(120) NULL,
    entry_qualification VARCHAR(60) NULL,
    programme_id        INT NULL,                    -- -> programmes (FK added in 02)
    admission_year      YEAR NOT NULL,
    status              ENUM('ACTIVE', 'SUSPENDED', 'WITHDRAWN', 'GRADUATED')
                        NOT NULL DEFAULT 'ACTIVE',   -- StudentStatus enum
    created_at          DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at          DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                        ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_students_person
        FOREIGN KEY (person_id) REFERENCES persons (person_id)
        ON DELETE RESTRICT,
    -- Data integrity: MySQL rejects anything that is not exactly 8 digits
    CONSTRAINT chk_students_index
        CHECK (index_number REGEXP '^[0-9]{8}$'),
    INDEX idx_students_programme (programme_id)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE faculty
--   UML class   : Faculty, inherits Person          package People_Inez
--   What it is  : the lecturer part of a person.
--   UML -> SQL  : staffNumber_ -> staff_number   academicRank_ -> academic_rank
--                 departmentId_ -> department_id
--   Not on UML  : title, specialization, office, timestamps
--   UML links   : Faculty inherits Person = person_id -> persons
--                 Department "employs" Faculty [1 to *]
--                   = department_id -> departments (Suzie), FK added in 02.
--                   May be NULL until a department is set.
--                 Faculty "teaches" CourseOffering [1 to *]
--                   = course_offerings.lecturer_id points here (Suzie)
--                 Not drawn on the UML: grades.entered_by points here
--                 (Favour), to record which lecturer entered a grade.
--   C++ code    : a MySqlFacultyRepository shaped like
--                 IStudentRepository (not drawn on the UML)
--   Services    : PeopleService; AcademicService.assignLecturer()
--   Who changes : ADMIN. A lecturer may change only their own phone.
--   Note        : the column is academic_rank, not rank, because RANK is
--                 a reserved word in MySQL 8.
-- =====================================================================
CREATE TABLE faculty (
    person_id      INT PRIMARY KEY,
    staff_number   CHAR(7) NOT NULL UNIQUE,          -- e.g. FAC0001, from id_counters
    title          VARCHAR(20) NULL,                 -- Dr., Prof., Mr., Ms.
    academic_rank  VARCHAR(40) NOT NULL,             -- Lecturer, Senior Lecturer...
    department_id  INT NULL,                         -- -> departments (FK added in 02)
    specialization VARCHAR(100) NULL,
    office         VARCHAR(40) NULL,
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_faculty_person
        FOREIGN KEY (person_id) REFERENCES persons (person_id)
        ON DELETE RESTRICT,
    CONSTRAINT chk_faculty_staff_number
        CHECK (staff_number REGEXP '^FAC[0-9]{4}$'),
    INDEX idx_faculty_department (department_id)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE admin_staff
--   UML class   : AdminStaff, inherits Person       package People_Inez
--   What it is  : the administrator part of a person (Registry,
--                 Finance...). Admins get the ADMIN role.
--   UML -> SQL  : staffNumber_ -> staff_number   jobTitle_ -> job_title
--                 unit_ -> unit
--   Not on UML  : hire_date, office, timestamps
--   UML links   : AdminStaff inherits Person = person_id -> persons
--                 Not drawn on the UML: payments.recorded_by points here
--                 (Favour), to record which admin entered a payment.
--   C++ code    : a MySqlAdminStaffRepository shaped like
--                 IStudentRepository (not drawn on the UML)
--   Services    : PeopleService
--   Who changes : ADMIN.
-- =====================================================================
CREATE TABLE admin_staff (
    person_id      INT PRIMARY KEY,
    staff_number   CHAR(7) NOT NULL UNIQUE,          -- e.g. ADM0001, from id_counters
    job_title      VARCHAR(80) NOT NULL,             -- e.g. Registrar
    unit           VARCHAR(80) NOT NULL,             -- e.g. Registry, Finance
    hire_date      DATE NULL,
    office         VARCHAR(40) NULL,
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_admin_staff_person
        FOREIGN KEY (person_id) REFERENCES persons (person_id)
        ON DELETE RESTRICT,
    CONSTRAINT chk_admin_staff_number
        CHECK (staff_number REGEXP '^ADM[0-9]{4}$')
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE user_accounts
--   UML class   : UserAccount                       package People_Inez
--   What it is  : the login and security data for one person. Names and
--                 the username live in persons; this table holds ONLY
--                 security data.
--   UML -> SQL  : role_ -> role                passwordHash_ -> password_hash
--                 failedAttempts_ -> failed_attempts
--                 lockedUntil_ -> locked_until
--                 isLocked(now)          = locked_until > now
--                 recordFailedLogin(now) = failed_attempts + 1, and at 5
--                                          set locked_until = now + 15 min
--   Not on UML  : account_id, must_change_password, last_login_at,
--                 is_active, timestamps
--   UML links   : Person "logs in with" UserAccount [1 to 1]
--                   = person_id -> persons. UNIQUE makes it "at most one
--                   account per person". (A person can exist for a short
--                   time before their account, so it is really 0..1.)
--                 audit_log.account_id points here.
--   C++ code    : MySqlUserAccountRepository (IUserAccountRepository):
--                 findByUsername(name), update(account)
--                 Argon2PasswordHasher (IPasswordHasher) makes and checks
--                 password_hash with libsodium.
--   Services    : AuthService.login(), changePassword(), unlockAccount()
--   Who changes : AuthService only (login updates the counters). ADMIN
--                 unlocks and resets passwords. Login needs BOTH
--                 persons.is_active and user_accounts.is_active TRUE.
-- =====================================================================
CREATE TABLE user_accounts (
    account_id           INT AUTO_INCREMENT PRIMARY KEY,
    person_id            INT NOT NULL UNIQUE,
    -- Role enum. Same values and order as persons.person_type, and a
    -- trigger below checks that they match.
    role                 ENUM('STUDENT', 'FACULTY', 'ADMIN') NOT NULL,
    -- The Argon2id string from libsodium, never the real password.
    -- It already contains its own random salt, so there is no salt column.
    password_hash        VARCHAR(255) NOT NULL,
    -- TRUE for new accounts and after an admin reset, so the user must
    -- pick their own password at the next login.
    must_change_password BOOLEAN NOT NULL DEFAULT TRUE,
    failed_attempts      INT NOT NULL DEFAULT 0,
    locked_until         DATETIME NULL,              -- NULL = not locked
    last_login_at        DATETIME NULL,
    is_active            BOOLEAN NOT NULL DEFAULT TRUE,
    created_at           DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at           DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                         ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_user_accounts_person
        FOREIGN KEY (person_id) REFERENCES persons (person_id)
        ON DELETE RESTRICT,
    CONSTRAINT chk_user_accounts_failed
        CHECK (failed_attempts >= 0)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;

-- How login finds an account (MySqlUserAccountRepository::findByUsername):
--   SELECT ua.*, p.preferred_name, p.last_name, p.is_active AS person_active
--   FROM user_accounts ua
--   JOIN persons p ON p.person_id = ua.person_id
--   WHERE p.username = ?;


-- =====================================================================
-- TABLE audit_log
--   UML class   : none. It stores what IAuditLog.record(accountId,
--                 action, ...) is given.            package People_Inez
--   What it is  : a diary of important actions: logins, failed logins,
--                 lockouts, and every create or update. Rows are only
--                 ever added. The two triggers below stop anyone from
--                 editing or deleting them (Security constraint).
--   UML links   : not drawn: account_id -> user_accounts (who did it).
--                 NULL when the username was unknown (failed login).
--   C++ code    : MySqlAuditLog (implements IAuditLog)
--   Services    : AuthService and PeopleService on the UML. In practice
--                 every service that changes data calls record().
--   Note        : no updated_at, because rows never change.
-- =====================================================================
CREATE TABLE audit_log (
    log_id         BIGINT AUTO_INCREMENT PRIMARY KEY,
    account_id     INT NULL,
    action         VARCHAR(30) NOT NULL,             -- LOGIN_OK, LOGIN_FAIL, LOCKOUT, CREATE, UPDATE
    entity_type    VARCHAR(40) NULL,                 -- e.g. student, enrollment, grade
    entity_id      INT NULL,                         -- the id of that row
    details        VARCHAR(255) NULL,                -- short free text, never a password
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT fk_audit_log_account
        FOREIGN KEY (account_id) REFERENCES user_accounts (account_id)
        ON DELETE RESTRICT,
    INDEX idx_audit_log_created (created_at)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE id_counters
--   UML class   : none. A helper used inside the repositories.
--   What it is  : the next free number for index and staff numbers.
--                 One row each: STUDENT, FAC, ADM.
--   C++ code    : MySqlStudentRepository::add() (and the faculty and
--                 admin repositories) do this inside the SAME
--                 transaction as the insert:
--                   SELECT next_value FROM id_counters
--                   WHERE counter_name = 'FAC' FOR UPDATE;
--                   UPDATE id_counters SET next_value = next_value + 1
--                   WHERE counter_name = 'FAC';
--                 FOR UPDATE locks the row, so two admins saving at the
--                 same moment can never get the same number.
-- =====================================================================
CREATE TABLE id_counters (
    counter_name   VARCHAR(20) PRIMARY KEY,          -- STUDENT, FAC, ADM
    next_value     INT NOT NULL DEFAULT 1,
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT chk_id_counters_next
        CHECK (next_value > 0)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;

-- Starting rows. The app needs these to exist, so they live here and
-- not in the sample data file.
INSERT INTO id_counters (counter_name, next_value) VALUES
    ('STUDENT', 1),
    ('FAC',     1),
    ('ADM',     1);


-- =====================================================================
-- TRIGGERS (rules that a CHECK cannot express because they look at
-- another table or at a change)
-- A trigger is a small piece of SQL that MySQL runs by itself just
-- before a row is added or changed. SIGNAL stops the change with an
-- error message. DELIMITER lets the trigger contain ; characters.
-- =====================================================================
DELIMITER $$

-- Data integrity: an account's role must match the person's type
-- (a FACULTY person can only have a FACULTY account).
CREATE TRIGGER trg_user_accounts_role_insert
BEFORE INSERT ON user_accounts
FOR EACH ROW
BEGIN
    IF CAST(NEW.role AS CHAR) <> (SELECT CAST(person_type AS CHAR)
                                  FROM persons
                                  WHERE person_id = NEW.person_id) THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'user_accounts.role must match persons.person_type';
    END IF;
END$$

CREATE TRIGGER trg_user_accounts_role_update
BEFORE UPDATE ON user_accounts
FOR EACH ROW
BEGIN
    IF CAST(NEW.role AS CHAR) <> (SELECT CAST(person_type AS CHAR)
                                  FROM persons
                                  WHERE person_id = NEW.person_id) THEN
        SIGNAL SQLSTATE '45000'
            SET MESSAGE_TEXT = 'user_accounts.role must match persons.person_type';
    END IF;
END$$

-- Security: audit rows can be added but never edited or deleted
CREATE TRIGGER trg_audit_log_no_update
BEFORE UPDATE ON audit_log
FOR EACH ROW
BEGIN
    SIGNAL SQLSTATE '45000'
        SET MESSAGE_TEXT = 'audit_log rows cannot be changed';
END$$

CREATE TRIGGER trg_audit_log_no_delete
BEFORE DELETE ON audit_log
FOR EACH ROW
BEGIN
    SIGNAL SQLSTATE '45000'
        SET MESSAGE_TEXT = 'audit_log rows cannot be deleted';
END$$

DELIMITER ;


-- #####################################################################
-- PART 2: ACADEMICS
-- Owner: Suzie
-- UML package Academics_Suzie: Department, Programme, Course, Semester,
-- CourseOffering, Enrollment. Used by AcademicService and
-- RegistrationService through MySqlCourseRepository and
-- MySqlEnrollmentRepository.
-- (In the repo this part is database/02_academics_schema.sql)
-- #####################################################################

USE uarms;


-- =====================================================================
-- TABLE departments
--   UML class   : Department                        package Academics_Suzie
--   UML -> SQL  : code_ -> code    name_ -> name
--   Not on UML  : department_id, is_active, timestamps
--   UML links   : Department "offers" Programme [1 to *] = programmes.department_id
--                 Department "owns" Course [1 to *]      = courses.department_id
--                 Department "employs" Faculty [1 to *]  = faculty.department_id
--   C++ code    : a MySqlDepartmentRepository shaped like ICourseRepository
--   Services    : AcademicService
--   Who changes : ADMIN.
-- =====================================================================
CREATE TABLE departments (
    department_id  INT AUTO_INCREMENT PRIMARY KEY,
    code           VARCHAR(20) NOT NULL UNIQUE,      -- e.g. CSIS
    name           VARCHAR(100) NOT NULL,            -- e.g. Computer Science and Information Systems
    is_active      BOOLEAN NOT NULL DEFAULT TRUE,
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE programmes
--   UML class   : Programme                         package Academics_Suzie
--   UML -> SQL  : code_ -> code    name_ -> name    durationYears_ -> duration_years
--   Not on UML  : programme_id, credits_required, is_active, timestamps
--   UML links   : Department "offers" Programme [1 to *] = department_id -> departments
--                 Programme "enrols" Student [1 to *]    = students.programme_id
--   C++ code    : a MySqlProgrammeRepository shaped like ICourseRepository
--   Services    : AcademicService; GraduationService reads credits_required
--   Who changes : ADMIN.
-- =====================================================================
CREATE TABLE programmes (
    programme_id     INT AUTO_INCREMENT PRIMARY KEY,
    code             VARCHAR(20) NOT NULL UNIQUE,    -- e.g. BSC-CS
    name             VARCHAR(100) NOT NULL,          -- e.g. BSc Computer Science
    department_id    INT NOT NULL,
    duration_years   INT NOT NULL DEFAULT 4,
    -- Ashesi units needed to graduate. The Ashesi Academic Catalog says
    -- at least 33.5 units; some programmes need more.
    credits_required DECIMAL(4,1) NOT NULL DEFAULT 33.5,
    is_active        BOOLEAN NOT NULL DEFAULT TRUE,
    created_at       DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at       DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                     ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_programmes_department
        FOREIGN KEY (department_id) REFERENCES departments (department_id)
        ON DELETE RESTRICT,
    CONSTRAINT chk_programmes_duration
        CHECK (duration_years BETWEEN 1 AND 8),
    CONSTRAINT chk_programmes_credits
        CHECK (credits_required > 0)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE courses
--   UML class   : Course                            package Academics_Suzie
--   What it is  : a course in the catalogue (CS313), not one run of it.
--                 One run in one semester is a course_offerings row.
--   UML -> SQL  : code_ -> code    title_ -> title    credits_ -> credits
--   Not on UML  : course_id, department_id, is_active, timestamps
--   UML links   : Department "owns" Course [1 to *]    = department_id -> departments
--                 Course "runs as" CourseOffering [1 to *] = course_offerings.course_id
--   C++ code    : MySqlCourseRepository (ICourseRepository):
--                 findByCode(code), add(course)
--   Services    : AcademicService.addCourse()
--   Who changes : ADMIN.
-- =====================================================================
CREATE TABLE courses (
    course_id      INT AUTO_INCREMENT PRIMARY KEY,
    code           VARCHAR(20) NOT NULL UNIQUE,      -- e.g. CS313
    title          VARCHAR(150) NOT NULL,            -- e.g. Intermediate Computer Programming
    credits        DECIMAL(3,1) NOT NULL,            -- Ashesi units, e.g. 1.0 or 0.5
    department_id  INT NOT NULL,
    is_active      BOOLEAN NOT NULL DEFAULT TRUE,
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_courses_department
        FOREIGN KEY (department_id) REFERENCES departments (department_id)
        ON DELETE RESTRICT,
    CONSTRAINT chk_courses_credits
        CHECK (credits > 0)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE semesters
--   UML class   : Semester                          package Academics_Suzie
--   UML -> SQL  : name_ -> name    startDate_ -> start_date    endDate_ -> end_date
--   Not on UML  : semester_id, is_current, current_flag, is_active, timestamps
--   UML links   : Semester "schedules" CourseOffering [1 to *] = course_offerings.semester_id
--                 Semester "bills" FeeCharge [1 to *]          = fee_charges.semester_id (Favour)
--   C++ code    : a MySqlSemesterRepository shaped like ICourseRepository
--   Services    : AcademicService; RegistrationService only lets
--                 students register in the current semester.
--   Who changes : ADMIN.
-- =====================================================================
CREATE TABLE semesters (
    semester_id    INT AUTO_INCREMENT PRIMARY KEY,
    name           VARCHAR(40) NOT NULL UNIQUE,      -- e.g. Fall 2026
    start_date     DATE NOT NULL,
    end_date       DATE NOT NULL,
    is_current     BOOLEAN NOT NULL DEFAULT FALSE,
    -- Data integrity: at most ONE current semester. MySQL fills this
    -- column itself: 1 for the current semester, NULL for the others.
    -- UNIQUE allows many NULLs but only one 1.
    -- To switch semesters, first set is_current = FALSE on the old one,
    -- then TRUE on the new one, in one transaction.
    current_flag   TINYINT
        GENERATED ALWAYS AS (IF(is_current, 1, NULL)) STORED,
    is_active      BOOLEAN NOT NULL DEFAULT TRUE,
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT chk_semesters_dates
        CHECK (end_date > start_date),
    CONSTRAINT uq_semesters_one_current
        UNIQUE (current_flag)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE course_offerings
--   UML class   : CourseOffering                    package Academics_Suzie
--   What it is  : one course running in one semester with one lecturer,
--                 e.g. CS313 in Fall 2026 taught by FAC0001.
--   UML -> SQL  : capacity_ -> capacity
--                 isFull(enrolled) = enrolled >= capacity, where enrolled
--                 comes from IEnrollmentRepository.countFor(offeringId)
--   Not on UML  : offering_id, is_active, timestamps
--   UML links   : Course "runs as" CourseOffering [1 to *]      = course_id -> courses
--                 Semester "schedules" CourseOffering [1 to *]  = semester_id -> semesters
--                 Faculty "teaches" CourseOffering [1 to *]     = lecturer_id -> faculty
--                   lecturer_id is NULL until assignLecturer(), so the
--                   Faculty end is really 0..1.
--                 CourseOffering "has" Enrollment [1 to *]      = enrollments.offering_id
--   C++ code    : a MySqlOfferingRepository shaped like ICourseRepository
--   Services    : AcademicService.createOffering(), assignLecturer();
--                 RegistrationService.classList(). Faculty see only the
--                 offerings where lecturer_id = their person_id.
--   Who changes : ADMIN.
-- =====================================================================
CREATE TABLE course_offerings (
    offering_id    INT AUTO_INCREMENT PRIMARY KEY,
    course_id      INT NOT NULL,
    semester_id    INT NOT NULL,
    lecturer_id    INT NULL,                         -- faculty.person_id
    capacity       INT NOT NULL,
    is_active      BOOLEAN NOT NULL DEFAULT TRUE,
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_course_offerings_course
        FOREIGN KEY (course_id) REFERENCES courses (course_id)
        ON DELETE RESTRICT,
    CONSTRAINT fk_course_offerings_semester
        FOREIGN KEY (semester_id) REFERENCES semesters (semester_id)
        ON DELETE RESTRICT,
    CONSTRAINT fk_course_offerings_lecturer
        FOREIGN KEY (lecturer_id) REFERENCES faculty (person_id)
        ON DELETE RESTRICT,
    CONSTRAINT chk_course_offerings_capacity
        CHECK (capacity > 0),
    -- One offering per course per semester (no sections)
    CONSTRAINT uq_course_offerings_course_semester
        UNIQUE (course_id, semester_id)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE enrollments
--   UML class   : Enrollment                        package Academics_Suzie
--   What it is  : one student registered in one course offering.
--   UML -> SQL  : status_ -> status    enrolledAt_ -> enrolled_at
--                 drop() = set status to DROPPED (the row stays)
--   Not on UML  : enrollment_id, timestamps
--   UML links   : Student "has" Enrollment [1 to *]          = student_id -> students
--                 CourseOffering "has" Enrollment [1 to *]   = offering_id -> course_offerings
--                 Enrollment "gets" Grade [1 to 0..1]        = grades.enrollment_id (Favour)
--   C++ code    : MySqlEnrollmentRepository (IEnrollmentRepository):
--                 add(enrollment), countFor(offeringId):
--                   SELECT COUNT(*) FROM enrollments
--                   WHERE offering_id = ? AND status = 'ENROLLED';
--   Services    : RegistrationService.register(), drop(), classList()
--   Who changes : a STUDENT registers and drops for themself; ADMIN can
--                 add or drop anyone. RegistrationService checks
--                 isFull() before adding.
-- =====================================================================
CREATE TABLE enrollments (
    enrollment_id  INT AUTO_INCREMENT PRIMARY KEY,
    student_id     INT NOT NULL,                     -- students.person_id
    offering_id    INT NOT NULL,
    status         ENUM('ENROLLED', 'DROPPED') NOT NULL DEFAULT 'ENROLLED',  -- EnrollmentStatus enum
    enrolled_at    DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_enrollments_student
        FOREIGN KEY (student_id) REFERENCES students (person_id)
        ON DELETE RESTRICT,
    CONSTRAINT fk_enrollments_offering
        FOREIGN KEY (offering_id) REFERENCES course_offerings (offering_id)
        ON DELETE RESTRICT,
    -- Data integrity: a student cannot register twice for one offering.
    -- If they dropped and come back, set status back to ENROLLED.
    CONSTRAINT uq_enrollments_student_offering
        UNIQUE (student_id, offering_id)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- BACKWARD LINKS: Inez's tables point to Suzie's tables.
-- They are added here because programmes and departments did not exist
-- yet when 01 ran.
-- =====================================================================

-- Programme "enrols" Student [1 to *]
ALTER TABLE students
    ADD CONSTRAINT fk_students_programme
    FOREIGN KEY (programme_id) REFERENCES programmes (programme_id)
    ON DELETE RESTRICT;

-- Department "employs" Faculty [1 to *]
ALTER TABLE faculty
    ADD CONSTRAINT fk_faculty_department
    FOREIGN KEY (department_id) REFERENCES departments (department_id)
    ON DELETE RESTRICT;


-- #####################################################################
-- PART 3: RECORDS
-- Owner: Favour
-- UML package Records_Favour: GradeScale, Grade, DegreeClass, FeeCharge,
-- Payment, Transcript (views only). Used by GradingService, FeeService,
-- TranscriptService and GraduationService through MySqlGradeRepository
-- and MySqlFeeRepository.
-- (In the repo this part is database/03_records_schema.sql)
-- #####################################################################

USE uarms;


-- =====================================================================
-- TABLE grade_scale
--   UML class   : GradeScale                        package Records_Favour
--   What it is  : the grading table. One row per letter, e.g.
--                 A = 80.00 to 84.99 = 4.00 points.
--   UML -> SQL  : letter_ -> letter    minScore_ -> min_score
--                 maxScore_ -> max_score    gradePoints_ -> grade_points
--   Not on UML  : grade_scale_id, timestamps
--   UML links   : GradeScale "grades" Grade [1 to *]
--                   This is NOT a foreign key. A grade is matched to its
--                   row by score: score BETWEEN min_score AND max_score
--                   (see v_student_grades). So the scale must cover 0 to
--                   100 with no gaps. Scores have 2 decimals, so 84.99
--                   followed by 85.00 leaves no gap.
--   C++ code    : MySqlGradeRepository reads it
--   Services    : GradingService, TranscriptService
--   Who changes : set by this script only; the app only reads it.
-- =====================================================================
CREATE TABLE grade_scale (
    grade_scale_id INT AUTO_INCREMENT PRIMARY KEY,
    letter         VARCHAR(2) NOT NULL UNIQUE,       -- e.g. A, B+
    min_score      DECIMAL(5,2) NOT NULL,
    max_score      DECIMAL(5,2) NOT NULL,
    grade_points   DECIMAL(3,2) NOT NULL,            -- e.g. 4.00
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT chk_grade_scale_range
        CHECK (min_score >= 0 AND max_score <= 100 AND min_score <= max_score),
    CONSTRAINT chk_grade_scale_points
        CHECK (grade_points >= 0)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE grades
--   UML class   : Grade                             package Records_Favour
--   What it is  : the final score one student got in one enrollment.
--   UML -> SQL  : score_ -> score
--                 letter_ is NOT stored. MySqlGradeRepository fills it in
--                 from grade_scale (through v_student_grades), so the
--                 letter can never disagree with the score.
--   Not on UML  : grade_id, entered_by, timestamps
--   UML links   : Enrollment "gets" Grade [1 to 0..1]
--                   = enrollment_id -> enrollments. UNIQUE makes it "at
--                   most one grade per enrollment". No row yet = 0.
--                 GradeScale "grades" Grade [1 to *] = matched by score
--                 Not drawn: entered_by -> faculty (who entered it)
--   C++ code    : MySqlGradeRepository (IGradeRepository):
--                 forStudent(studentId), save(grade)
--   Services    : GradingService.enterGrade(); TranscriptService.build();
--                 GraduationService.graduatingList()
--   Who changes : FACULTY, only for offerings they teach. GradingService
--                 checks course_offerings.lecturer_id = session.personId.
--                 A correction is an UPDATE, and it is written to audit_log.
-- =====================================================================
CREATE TABLE grades (
    grade_id       INT AUTO_INCREMENT PRIMARY KEY,
    enrollment_id  INT NOT NULL UNIQUE,              -- one grade per enrollment
    score          DECIMAL(5,2) NOT NULL,            -- 0.00 to 100.00
    entered_by     INT NOT NULL,                     -- faculty.person_id
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_grades_enrollment
        FOREIGN KEY (enrollment_id) REFERENCES enrollments (enrollment_id)
        ON DELETE RESTRICT,
    CONSTRAINT fk_grades_entered_by
        FOREIGN KEY (entered_by) REFERENCES faculty (person_id)
        ON DELETE RESTRICT,
    CONSTRAINT chk_grades_score
        CHECK (score >= 0 AND score <= 100)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE degree_classes
--   UML class   : DegreeClass                       package Records_Favour
--   What it is  : the honours a graduate gets for their CGPA. A student
--                 gets the row with the highest min_gpa that is not
--                 above their CGPA.
--   UML -> SQL  : name_ -> name    minGpa_ -> min_gpa
--   Not on UML  : degree_class_id, timestamps
--   UML links   : Transcript "classifies with" DegreeClass (a "uses"
--                 arrow, so no foreign key)
--   C++ code    : MySqlGradeRepository reads it
--   Services    : TranscriptService, GraduationService
--   Who changes : set by this script only; the app only reads it.
-- =====================================================================
CREATE TABLE degree_classes (
    degree_class_id INT AUTO_INCREMENT PRIMARY KEY,
    name            VARCHAR(40) NOT NULL UNIQUE,     -- e.g. Cum Laude (First Class)
    min_gpa         DECIMAL(3,2) NOT NULL UNIQUE,    -- e.g. 3.70
    created_at      DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at      DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                    ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT chk_degree_classes_gpa
        CHECK (min_gpa >= 0 AND min_gpa <= 4)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE fee_charges
--   UML class   : FeeCharge                         package Records_Favour
--   What it is  : money a student owes, e.g. Tuition Fall 2026.
--   UML -> SQL  : description_ -> description    amount_ -> amount
--   Not on UML  : charge_id, timestamps
--   UML links   : Student "owes" FeeCharge [1 to *]    = student_id -> students
--                 Semester "bills" FeeCharge [1 to *]  = semester_id -> semesters
--   C++ code    : MySqlFeeRepository (IFeeRepository): chargesFor(studentId)
--   Services    : FeeService.recordCharge(), balance()
--   Who changes : ADMIN. A student can only see their own balance.
--   Note        : money is DECIMAL(10,2), never FLOAT or DOUBLE, so
--                 amounts add up exactly. In C++ amount_ can stay a
--                 double for display, but sums are done in SQL.
-- =====================================================================
CREATE TABLE fee_charges (
    charge_id      INT AUTO_INCREMENT PRIMARY KEY,
    student_id     INT NOT NULL,                     -- students.person_id
    semester_id    INT NOT NULL,
    description    VARCHAR(150) NOT NULL,            -- e.g. Tuition Fall 2026
    amount         DECIMAL(10,2) NOT NULL,           -- GHS
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_fee_charges_student
        FOREIGN KEY (student_id) REFERENCES students (person_id)
        ON DELETE RESTRICT,
    CONSTRAINT fk_fee_charges_semester
        FOREIGN KEY (semester_id) REFERENCES semesters (semester_id)
        ON DELETE RESTRICT,
    CONSTRAINT chk_fee_charges_amount
        CHECK (amount > 0)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- TABLE payments
--   UML class   : Payment                           package Records_Favour
--   What it is  : money a student paid.
--   UML -> SQL  : amount_ -> amount    paidOn_ -> paid_on    method_ -> method
--   Not on UML  : payment_id, recorded_by, timestamps
--   UML links   : Student "pays" Payment [1 to *] = student_id -> students
--                 Not drawn: recorded_by -> admin_staff (who entered it)
--   C++ code    : MySqlFeeRepository (IFeeRepository): paymentsFor(studentId)
--   Services    : FeeService.recordPayment(), balance()
--   Who changes : ADMIN.
-- =====================================================================
CREATE TABLE payments (
    payment_id     INT AUTO_INCREMENT PRIMARY KEY,
    student_id     INT NOT NULL,                     -- students.person_id
    amount         DECIMAL(10,2) NOT NULL,           -- GHS
    paid_on        DATE NOT NULL,
    method         ENUM('CASH', 'MOBILE_MONEY', 'BANK', 'CARD') NOT NULL,
    recorded_by    INT NOT NULL,                     -- admin_staff.person_id
    created_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
                   ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT fk_payments_student
        FOREIGN KEY (student_id) REFERENCES students (person_id)
        ON DELETE RESTRICT,
    CONSTRAINT fk_payments_recorded_by
        FOREIGN KEY (recorded_by) REFERENCES admin_staff (person_id)
        ON DELETE RESTRICT,
    CONSTRAINT chk_payments_amount
        CHECK (amount > 0)
) ENGINE = InnoDB DEFAULT CHARSET = utf8mb4 COLLATE = utf8mb4_0900_ai_ci;


-- =====================================================================
-- VIEWS
-- A view is a saved SELECT that you can query like a table. Nothing is
-- copied, so a view is always up to date. The transcript and the
-- graduating list both read v_student_gpa, so they always agree.
-- =====================================================================

-- ---------------------------------------------------------------------
-- v_student_grades: every graded course of every student, with its
-- letter and grade points. One row = one line on a transcript.
--   UML         : Transcript "built from" Grade
--   C++ code    : MySqlGradeRepository::forStudent(studentId)
--                   SELECT * FROM v_student_grades
--                   WHERE student_id = ?
--                   ORDER BY semester_start, course_code;
--                 Each row becomes a Grade object (with letter_ filled in).
-- ---------------------------------------------------------------------
CREATE VIEW v_student_grades AS
SELECT e.student_id,
       e.enrollment_id,
       c.code         AS course_code,
       c.title        AS course_title,
       c.credits,
       s.semester_id,
       s.name         AS semester,
       s.start_date   AS semester_start,
       g.score,
       gs.letter,
       gs.grade_points
FROM grades g
JOIN enrollments e      ON e.enrollment_id = g.enrollment_id
JOIN course_offerings o ON o.offering_id = e.offering_id
JOIN courses c          ON c.course_id = o.course_id
JOIN semesters s        ON s.semester_id = o.semester_id
JOIN grade_scale gs     ON g.score BETWEEN gs.min_score AND gs.max_score
WHERE e.status = 'ENROLLED';

-- ---------------------------------------------------------------------
-- v_student_gpa: CGPA per student, weighted by credits.
--   gpa = sum(grade_points x credits) / sum(credits)
--   credits_earned counts only passed courses (grade_points > 0).
--   UML         : Transcript.gpa() does the same sum in C++ for one
--                 student. This view does it for all students at once,
--                 for the graduating list. A test checks both agree.
-- ---------------------------------------------------------------------
CREATE VIEW v_student_gpa AS
SELECT student_id,
       SUM(credits)                                          AS credits_attempted,
       SUM(CASE WHEN grade_points > 0 THEN credits ELSE 0 END) AS credits_earned,
       ROUND(SUM(grade_points * credits) / SUM(credits), 2)  AS gpa
FROM v_student_grades
GROUP BY student_id;

-- ---------------------------------------------------------------------
-- v_fee_balance: charges minus payments per student.
-- Positive = the student still owes money. 0 or less = fully paid.
--   UML         : FeeService.balance(session, studentId)
--   C++ code    : MySqlFeeRepository
--                   SELECT balance FROM v_fee_balance WHERE student_id = ?;
-- ---------------------------------------------------------------------
CREATE VIEW v_fee_balance AS
SELECT st.person_id AS student_id,
       COALESCE((SELECT SUM(fc.amount) FROM fee_charges fc
                 WHERE fc.student_id = st.person_id), 0)  AS total_charged,
       COALESCE((SELECT SUM(p.amount) FROM payments p
                 WHERE p.student_id = st.person_id), 0)   AS total_paid,
       COALESCE((SELECT SUM(fc.amount) FROM fee_charges fc
                 WHERE fc.student_id = st.person_id), 0)
     - COALESCE((SELECT SUM(p.amount) FROM payments p
                 WHERE p.student_id = st.person_id), 0)   AS balance
FROM students st;

-- ---------------------------------------------------------------------
-- v_graduating_list: active students who meet the graduation rules in
-- the Ashesi Academic Catalog that this system can check:
--   1. enough credits for their programme (credits_required)
--   2. CGPA of 2.00 or higher
--   3. all fees paid (balance 0 or less)
-- (Service learning and internships are not tracked in this system.)
--   UML         : GraduationService.graduatingList(session), ADMIN only
--   C++ code    : SELECT * FROM v_graduating_list ORDER BY last_name;
-- ---------------------------------------------------------------------
CREATE VIEW v_graduating_list AS
SELECT st.person_id    AS student_id,
       st.index_number,
       p.first_name,
       p.last_name,
       pr.code         AS programme_code,
       g.credits_earned,
       pr.credits_required,
       g.gpa,
       (SELECT dc.name
        FROM degree_classes dc
        WHERE dc.min_gpa <= g.gpa
        ORDER BY dc.min_gpa DESC
        LIMIT 1)       AS degree_class,
       fb.balance
FROM students st
JOIN persons p        ON p.person_id = st.person_id
JOIN programmes pr    ON pr.programme_id = st.programme_id
JOIN v_student_gpa g  ON g.student_id = st.person_id
JOIN v_fee_balance fb ON fb.student_id = st.person_id
WHERE st.status = 'ACTIVE'
  AND p.is_active = TRUE
  AND g.credits_earned >= pr.credits_required
  AND g.gpa >= 2.00
  AND fb.balance <= 0;


-- =====================================================================
-- STARTING ROWS (the app needs these, so they live here and not in the
-- sample data file)
-- =====================================================================

-- PLACEHOLDER grade scale. TODO Favour: check every row against the
-- "Grading Guidelines" section of the Ashesi Student Handbook and fix it.
INSERT INTO grade_scale (letter, min_score, max_score, grade_points) VALUES
    ('A+', 85.00, 100.00, 4.00),
    ('A',  80.00,  84.99, 4.00),
    ('B+', 75.00,  79.99, 3.50),
    ('B',  70.00,  74.99, 3.00),
    ('C+', 65.00,  69.99, 2.50),
    ('C',  60.00,  64.99, 2.00),
    ('D+', 55.00,  59.99, 1.50),
    ('D',  50.00,  54.99, 1.00),
    ('E',  45.00,  49.99, 0.50),
    ('F',   0.00,  44.99, 0.00);

-- Degree classes: both scales from the Ashesi Academic Catalog
-- 2026-2027, section 1.6 (Table 1-2), in one name: the Ashesi honour
-- first, then the class named in the brief in brackets.
--   Ashesi honours: Summa Cum Laude 3.85, Magna Cum Laude 3.70,
--     Cum Laude 3.50.
--   Classes (named in the brief, also in the catalog): First Class 3.60,
--     Second Class Upper 2.95, Second Class Lower 2.45, Third Class 2.00.
-- The two scales change at different GPAs, so there is one row for each
-- GPA where either scale changes, and every name is true on both.
-- Example: a CGPA of 3.65 is Cum Laude for Ashesi and First Class in
-- the brief, so it gets "Cum Laude (First Class)".
-- Below 2.00 a student cannot graduate, so there is no row for it.
INSERT INTO degree_classes (name, min_gpa) VALUES
    ('Summa Cum Laude (First Class)',   3.85),
    ('Magna Cum Laude (First Class)',   3.70),
    ('Cum Laude (First Class)',         3.60),
    ('Cum Laude (Second Class Upper)',  3.50),
    ('No honours (Second Class Upper)', 2.95),
    ('No honours (Second Class Lower)', 2.45),
    ('No honours (Third Class)',        2.00);


-- #####################################################################
-- PART 4: SAMPLE DATA
-- Owner: each person, own section
-- Optional. Delete this part if you want an empty database.
-- IDs are fixed so everyone's tests use the same numbers:
--   department 1 = CSIS          programme 1 = BSc Computer Science
--   courses 1-3  = CS313, CS222, MATH221
--   semester 1   = Fall 2026 (the current semester)
--   persons 1-5  = students      persons 6-7 = faculty      person 8 = admin
--   offering 1   = CS313 Fall 2026 taught by person 6
--   offering 2   = CS222 Fall 2026 taught by person 7
--   enrollments 1-5 = students 1-5 in offering 1
--   enrollments 6-7 = students 1-2 in offering 2
-- The sections run in this order because each one needs the rows above
-- it (a student needs a programme, an enrollment needs a student).
-- (In the repo this part is database/04_seed.sql)
-- #####################################################################

USE uarms;


-- ---------------------------------------------------------------------
-- Section 1: academics base (Suzie)
-- ---------------------------------------------------------------------
INSERT INTO departments (department_id, code, name) VALUES
    (1, 'CSIS', 'Computer Science and Information Systems');

INSERT INTO programmes (programme_id, code, name, department_id, duration_years, credits_required) VALUES
    (1, 'BSC-CS', 'BSc Computer Science', 1, 4, 33.5);

INSERT INTO courses (course_id, code, title, credits, department_id) VALUES
    (1, 'CS313',   'Intermediate Computer Programming', 1.0, 1),
    (2, 'CS222',   'Data Structures and Algorithms',    1.0, 1),
    (3, 'MATH221', 'Statistics and Probability',        1.0, 1);

INSERT INTO semesters (semester_id, name, start_date, end_date, is_current) VALUES
    (1, 'Fall 2026', '2026-08-24', '2026-12-18', TRUE);


-- ---------------------------------------------------------------------
-- Section 2: people (Inez)
-- ---------------------------------------------------------------------
INSERT INTO persons (person_id, person_type, first_name, last_name, preferred_name, username) VALUES
    (1, 'STUDENT', 'Ama',    'Mensah',  'Ama',    'ama.mensah'),
    (2, 'STUDENT', 'Kwame',  'Asante',  'Kwame',  'kwame.asante'),
    (3, 'STUDENT', 'Efua',   'Darko',   'Efua',   'efua.darko'),
    (4, 'STUDENT', 'Yaw',    'Boateng', 'Yaw',    'yaw.boateng'),
    (5, 'STUDENT', 'Akua',   'Owusu',   'Akua',   'akua.owusu'),
    (6, 'FACULTY', 'Kofi',   'Adjei',   'Kofi',   'kofi.adjei'),
    (7, 'FACULTY', 'Abena',  'Quaye',   'Abena',  'abena.quaye'),
    (8, 'ADMIN',   'Akosua', 'Badu',    'Akosua', 'akosua.badu');

INSERT INTO students (person_id, index_number, date_of_birth, gender, nationality, programme_id, admission_year) VALUES
    (1, '00012030', '2007-05-14', 'FEMALE', 'Ghanaian', 1, 2026),
    (2, '00022030', '2007-02-03', 'MALE',   'Ghanaian', 1, 2026),
    (3, '00032030', '2006-11-21', 'FEMALE', 'Ghanaian', 1, 2026),
    (4, '00042030', '2007-08-09', 'MALE',   'Ghanaian', 1, 2026),
    (5, '00052030', '2007-01-30', 'FEMALE', 'Ghanaian', 1, 2026);

INSERT INTO faculty (person_id, staff_number, title, academic_rank, department_id) VALUES
    (6, 'FAC0001', 'Dr.', 'Senior Lecturer', 1),
    (7, 'FAC0002', 'Ms.', 'Lecturer',        1);

INSERT INTO admin_staff (person_id, staff_number, job_title, unit) VALUES
    (8, 'ADM0001', 'Registrar', 'Registry');

-- The counters must continue after the sample numbers above
UPDATE id_counters SET next_value = 6 WHERE counter_name = 'STUDENT';
UPDATE id_counters SET next_value = 3 WHERE counter_name = 'FAC';
UPDATE id_counters SET next_value = 2 WHERE counter_name = 'ADM';

-- No user_accounts rows here. password_hash must come from
-- Argon2PasswordHasher, so the app creates accounts (TODO Inez: a
-- "create first admin" step in the app).


-- ---------------------------------------------------------------------
-- Section 3: offerings and registration (Suzie)
-- ---------------------------------------------------------------------
INSERT INTO course_offerings (offering_id, course_id, semester_id, lecturer_id, capacity) VALUES
    (1, 1, 1, 6, 40),
    (2, 2, 1, 7, 30);

INSERT INTO enrollments (enrollment_id, student_id, offering_id) VALUES
    (1, 1, 1), (2, 2, 1), (3, 3, 1), (4, 4, 1), (5, 5, 1),
    (6, 1, 2), (7, 2, 2);


-- ---------------------------------------------------------------------
-- Section 4: records (Favour)
-- ---------------------------------------------------------------------
-- Grades: offering 1 graded by person 6, offering 2 by person 7
INSERT INTO grades (enrollment_id, score, entered_by) VALUES
    (1, 85.00, 6), (2, 72.50, 6), (3, 64.00, 6), (4, 91.00, 6), (5, 40.00, 6),
    (6, 78.00, 7), (7, 66.00, 7);

INSERT INTO fee_charges (student_id, semester_id, description, amount) VALUES
    (1, 1, 'Tuition Fall 2026', 25000.00),
    (2, 1, 'Tuition Fall 2026', 25000.00);

INSERT INTO payments (student_id, amount, paid_on, method, recorded_by) VALUES
    (1, 25000.00, '2026-08-20', 'BANK',         8),
    (2, 10000.00, '2026-08-22', 'MOBILE_MONEY', 8);


-- ---------------------------------------------------------------------
-- Quick checks: run these and compare with the expected results
-- ---------------------------------------------------------------------
SELECT COUNT(*) AS people FROM persons;              -- 8
SELECT * FROM v_student_grades ORDER BY student_id;  -- 7 rows with letters
SELECT * FROM v_student_gpa;                         -- 5 rows, one GPA each
SELECT * FROM v_fee_balance;                         -- student 2 owes 15000.00
SELECT * FROM v_graduating_list;                     -- empty: nobody has 33.5 credits yet

-- Everything was created: should show 18 BASE TABLE rows and 4 VIEW rows
SHOW FULL TABLES;
