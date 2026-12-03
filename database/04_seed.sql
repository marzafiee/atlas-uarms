-- Atlas UARMS database, part 4. Run the files 00 to 04 in order.
-- Team rules, naming and the full overview: atlas_uarms_schema.sql
-- (that file is these five files joined, with a long header).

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
