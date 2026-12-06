-- Atlas UARMS database, part 2. Run the files 00 to 04 in order.
-- Team rules, naming and the full overview: atlas_uarms_schema.sql
-- (that file is these five files joined, with a long header).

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
