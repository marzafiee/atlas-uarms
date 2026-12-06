-- Atlas UARMS database, part 3. Run the files 00 to 04 in order.
-- Team rules, naming and the full overview: atlas_uarms_schema.sql
-- (that file is these five files joined, with a long header).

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
