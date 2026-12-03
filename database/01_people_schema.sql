-- Atlas UARMS database, part 1. Run the files 00 to 04 in order.
-- Team rules, naming and the full overview: atlas_uarms_schema.sql
-- (that file is these five files joined, with a long header).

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
