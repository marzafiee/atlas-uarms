-- =====================================================================
-- 07_demo_data.sql
-- ---------------------------------------------------------------------
-- Run after: 05_ashesi_programmes.sql (05 is optional: this
-- file adds any department, course or offering it needs).
-- Demo data for the presentation: past semesters, lecturers, students
-- in every year, full transcripts, fees and payments.
--
-- Lecturers:
--   Real Ashesi faculty (names from ashesi.edu.gh faculty profiles).
--   A real lecturer only teaches a course that their own profile lists
--   under "Courses Taught" (or the course their profile says they lead).
--   Courses with no such lecturer get a made-up one:
--     Adaeze Okafor, Edem Gbedemah, Fiifi Quansah, Kojo Amissah, Nana Sarpong, Selorm Kpodo, Yaa Frimpong
--   CS313 stays with Dr. Kofi Adjei from 04_seed.sql (also made up).
-- Students, grades, fees and payments are all made up.
-- Courses and plans: Ashesi Academic Catalog 2025-2026 (section 2.2 and
--   4.4: the Computer Science and MIS 4-year plans).
--
-- What the demo shows:
--   Graduating list: 6 students (Summa, Magna, Cum Laude, no honours).
--   Ewurabena Hagan has 35 units but owes GHS 3,750: record her
--     payment and she joins the list.
--   Kofi Boadu failed CS313 in Fall 2024 and is retaking it now with
--     Dr. Kofi Adjei: enter his grade and he joins the list.
--   Fees: some students owe money for Fall 2026, one is in credit.
--   Enter grades: Fall 2026 classes have students with no grade yet.
--
-- Safe to run more than once: people are matched by username, courses
-- and semesters by code and name, and nothing is added twice.
-- No user_accounts here (passwords need the app's hasher): give a demo
-- person a login in the app, Accounts > Create login.
-- =====================================================================

USE uarms;

-- Workbench "safe updates" blocks UPDATE with a JOIN; off for this run only.
SET SQL_SAFE_UPDATES = 0;


-- ---------------------------------------------------------------------
-- Step 1: departments (the same as 05_ashesi_programmes.sql)
-- ---------------------------------------------------------------------
INSERT INTO departments (code, name) VALUES
    ('CSIS', 'Computer Science and Information Systems'),
    ('BA',   'Business Administration'),
    ('ECON', 'Economics'),
    ('ENG',  'Engineering'),
    ('HSS',  'Humanities and Social Sciences'),
    ('LAW',  'Law')
ON DUPLICATE KEY UPDATE department_id = department_id;

-- The catalog value (05_ashesi_programmes.sql does the same).
UPDATE programmes SET credits_required = 35.0
WHERE code = 'BSC-CS' AND credits_required = 33.5;

INSERT INTO programmes (code, name, department_id, duration_years, credits_required)
SELECT 'BSC-MIS', 'BSc Management Information Systems', department_id, 4, 34.5
FROM departments WHERE code = 'CSIS'
ON DUPLICATE KEY UPDATE programme_id = programme_id;


-- ---------------------------------------------------------------------
-- Step 2: the courses the demo needs (a code that is already there is
-- left exactly as it is)
-- ---------------------------------------------------------------------
DROP TEMPORARY TABLE IF EXISTS demo_courses;
CREATE TEMPORARY TABLE demo_courses (
    code VARCHAR(20), title VARCHAR(150), credits DECIMAL(3,1), dept VARCHAR(20));
INSERT INTO demo_courses VALUES
    ('BUSA100', 'Principles of Economics', 1.00, 'BA'),
    ('BUSA161A', 'Foundations of Design and Entrepreneurship I', 1.00, 'BA'),
    ('BUSA162', 'Foundations of Design and Entrepreneurship II', 1.00, 'BA'),
    ('BUSA210', 'Financial Accounting', 1.00, 'BA'),
    ('BUSA224', 'Finance for Non-Finance Managers', 1.00, 'BA'),
    ('BUSA405', 'Competitive Strategy', 1.00, 'BA'),
    ('BUSA423', 'International Finance', 1.00, 'BA'),
    ('CS111', 'Introduction to Computing and Information Systems', 1.00, 'CSIS'),
    ('CS212', 'Computer Programming for CS', 1.00, 'CSIS'),
    ('CS213', 'Object-Oriented Programming', 1.00, 'CSIS'),
    ('CS221', 'Discrete Structures and Theory', 1.00, 'CSIS'),
    ('CS222', 'Data Structures and Algorithms', 1.00, 'CSIS'),
    ('CS254', 'Introduction to Artificial Intelligence', 1.00, 'CSIS'),
    ('CS313', 'Intermediate Computer Programming', 1.00, 'CSIS'),
    ('CS314', 'Human-Computer Interaction', 1.00, 'CSIS'),
    ('CS323', 'Database Systems', 1.00, 'CSIS'),
    ('CS331', 'Computer Organization and Architecture', 1.00, 'CSIS'),
    ('CS341', 'Web Technologies', 1.00, 'CSIS'),
    ('CS361', 'Introduction to Modelling and Simulation', 0.50, 'CSIS'),
    ('CS415', 'Software Engineering', 1.00, 'CSIS'),
    ('CS424', 'Advanced Database Systems', 1.00, 'CSIS'),
    ('CS432', 'Networks and Data Communications', 1.00, 'CSIS'),
    ('CS435', 'Operating Systems', 1.00, 'CSIS'),
    ('CS441', 'Mobile Application Development', 1.00, 'CSIS'),
    ('CS442', 'E-Commerce', 1.00, 'CSIS'),
    ('CS452', 'Machine Learning', 1.00, 'CSIS'),
    ('CS456', 'Algorithm Design and Analysis', 1.00, 'CSIS'),
    ('CS458', 'Internet of Things', 1.00, 'CSIS'),
    ('CS459', 'Natural Language Processing', 1.00, 'CSIS'),
    ('CS461', 'Data Science', 1.00, 'CSIS'),
    ('ENGL112', 'Written and Oral Communication', 1.00, 'HSS'),
    ('ENGL113', 'Text and Meaning', 1.00, 'HSS'),
    ('IS333', 'IT Infrastructure and Systems Administration', 1.00, 'CSIS'),
    ('IS351', 'Systems Analysis and Design', 1.00, 'CSIS'),
    ('IS362', 'IS Project Management', 1.00, 'CSIS'),
    ('IS371', 'Technology and Ethics', 1.00, 'CSIS'),
    ('IS451', 'Information and Systems Security', 1.00, 'CSIS'),
    ('MATH121', 'Pre-Calculus I', 1.00, 'CSIS'),
    ('MATH122', 'Pre-Calculus II', 1.00, 'CSIS'),
    ('MATH141', 'Calculus I', 1.00, 'CSIS'),
    ('MATH142', 'Calculus II', 1.00, 'CSIS'),
    ('MATH212', 'Linear Algebra', 1.00, 'CSIS'),
    ('MATH221', 'Statistics and Probability', 1.00, 'CSIS'),
    ('MATH233', 'Quantitative Methods', 1.00, 'CSIS'),
    ('SOAN111', 'Leadership Seminar I', 0.50, 'HSS'),
    ('SOAN211', 'Leadership Seminar II', 0.50, 'HSS'),
    ('SOAN311', 'Leadership Seminar III', 0.50, 'HSS'),
    ('SOAN325', 'Research Methods', 1.00, 'HSS'),
    ('SOAN411', 'Leadership Seminar IV: Leadership as Service', 1.00, 'HSS');

INSERT INTO courses (code, title, credits, department_id)
SELECT d.code, d.title, d.credits, dep.department_id
FROM demo_courses d
JOIN departments dep ON dep.code = d.dept
ON DUPLICATE KEY UPDATE course_id = course_id;


-- ---------------------------------------------------------------------
-- Step 3: semesters. Fall 2026 stays the current one.
-- ---------------------------------------------------------------------
INSERT INTO semesters (name, start_date, end_date, is_current) VALUES
    ('Fall 2022', '2022-08-22', '2022-12-16', FALSE),
    ('Spring 2023', '2023-01-16', '2023-05-12', FALSE),
    ('Fall 2023', '2023-08-21', '2023-12-15', FALSE),
    ('Spring 2024', '2024-01-15', '2024-05-10', FALSE),
    ('Fall 2024', '2024-08-26', '2024-12-20', FALSE),
    ('Spring 2025', '2025-01-13', '2025-05-09', FALSE),
    ('Fall 2025', '2025-08-25', '2025-12-19', FALSE),
    ('Spring 2026', '2026-01-12', '2026-05-08', FALSE)
ON DUPLICATE KEY UPDATE semester_id = semester_id;

-- Only if Fall 2026 is missing (it is in 04_seed.sql). It becomes the
-- current semester only if there is no current one yet.
INSERT INTO semesters (name, start_date, end_date, is_current)
SELECT 'Fall 2026', '2026-08-24', '2026-12-18',
       NOT EXISTS (SELECT 1 FROM semesters WHERE is_current)
FROM DUAL
WHERE NOT EXISTS (SELECT 1 FROM semesters WHERE name = 'Fall 2026');


-- ---------------------------------------------------------------------
-- Step 4: lecturers
-- Staff numbers continue from id_counters, like the app does.
-- ---------------------------------------------------------------------
DROP TEMPORARY TABLE IF EXISTS demo_faculty;
CREATE TEMPORARY TABLE demo_faculty (
    sort_order INT, username VARCHAR(80), title VARCHAR(20), first_name VARCHAR(50),
    middle_name VARCHAR(50), last_name VARCHAR(50), academic_rank VARCHAR(40),
    dept VARCHAR(20), specialization VARCHAR(100));
INSERT INTO demo_faculty VALUES
    (1, 'albert.dede', 'Dr.', 'Albert', NULL, 'Dede', 'Lecturer', 'CSIS', 'Computer Engineering'),
    (2, 'alimsiwen.ayaawan', 'Dr.', 'Alimsiwen', 'Elijah', 'Ayaawan', 'Lecturer', 'HSS', 'English'),
    (3, 'anthony.esselanderson', 'Dr.', 'Anthony', NULL, 'Essel-Anderson', 'Lecturer', 'BA', 'Accounting and Finance'),
    (4, 'ayorkor.korsah', 'Dr.', 'Ayorkor', NULL, 'Korsah', 'Associate Professor', 'CSIS', 'Robotics and Artificial Intelligence'),
    (5, 'charles.adjetey', 'Mr.', 'Charles', NULL, 'Adjetey', 'Lecturer', 'CSIS', 'Computer Networks'),
    (6, 'daniel.addo', 'Dr.', 'Daniel', NULL, 'Addo', 'Lecturer', 'CSIS', 'Software Engineering'),
    (7, 'david.adjeponyamoah', 'Dr.', 'David', 'Ebo', 'Adjepon-Yamoah', 'Lecturer', 'CSIS', 'Software Engineering'),
    (8, 'david.sampah', 'Mr.', 'David', NULL, 'Sampah', 'Lecturer', 'CSIS', 'Information Systems Design'),
    (9, 'dennis.owusu', 'Mr.', 'Dennis', 'Asamoah', 'Owusu', 'Lecturer', 'CSIS', 'Machine Learning and NLP'),
    (10, 'enock.opoku', 'Mr.', 'Enock', NULL, 'Opoku', 'Lecturer', 'CSIS', 'Statistics'),
    (11, 'govindha.yeluripati', 'Dr.', 'Govindha', 'Ramaiah', 'Yeluripati', 'Lecturer', 'CSIS', 'Computer Science and Engineering'),
    (12, 'hassana.mahama', 'Ms.', 'Hassana', NULL, 'Mahama', 'Lecturer', 'HSS', 'French and Comparative Literature'),
    (13, 'jewel.thompson', 'Ms.', 'Jewel', NULL, 'Thompson', 'Lecturer', 'BA', 'Entrepreneurship'),
    (14, 'joseph.adjei', 'Dr.', 'Joseph', 'Kwame', 'Adjei', 'Associate Professor', 'CSIS', 'Information Systems'),
    (15, 'joseph.otoo', 'Dr.', 'Joseph', NULL, 'Otoo', 'Senior Lecturer', 'CSIS', 'Applied Statistics'),
    (16, 'kwabena.bamfo', 'Mr.', 'Kwabena', NULL, 'Bamfo', 'Lecturer', 'CSIS', 'Artificial Intelligence'),
    (17, 'kwadwo.osafomaafo', 'Mr.', 'Kwadwo', 'Gyamfi', 'Osafo-Maafo', 'Lecturer', 'CSIS', 'Computer Science and Engineering'),
    (18, 'kwaku.asante', 'Mr.', 'Kwaku', NULL, 'Asante', 'Lecturer', 'ECON', 'Economics'),
    (19, 'nathan.amanquah', 'Dr.', 'Nathan', NULL, 'Amanquah', 'Associate Professor', 'ENG', 'Embedded Systems and IoT'),
    (20, 'sampson.asare', 'Mr.', 'Sampson', NULL, 'Asare', 'Senior Lecturer', 'CSIS', 'Algorithms and Graphics'),
    (21, 'adaeze.okafor', 'Dr.', 'Adaeze', NULL, 'Okafor', 'Lecturer', 'BA', 'Economics'),
    (22, 'edem.gbedemah', 'Mr.', 'Edem', NULL, 'Gbedemah', 'Lecturer', 'CSIS', 'IT Infrastructure'),
    (23, 'fiifi.quansah', 'Mr.', 'Fiifi', NULL, 'Quansah', 'Lecturer', 'BA', 'Finance and Strategy'),
    (24, 'kofi.adjei', 'Dr.', 'Kofi', NULL, 'Adjei', 'Senior Lecturer', 'CSIS', NULL),
    (25, 'kojo.amissah', 'Dr.', 'Kojo', NULL, 'Amissah', 'Lecturer', 'CSIS', 'Mathematics'),
    (26, 'nana.sarpong', 'Mrs.', 'Nana', 'Akua', 'Sarpong', 'Lecturer', 'HSS', 'Leadership'),
    (27, 'selorm.kpodo', 'Mr.', 'Selorm', NULL, 'Kpodo', 'Lecturer', 'CSIS', 'Human-Computer Interaction'),
    (28, 'yaa.frimpong', 'Dr.', 'Yaa', 'Agyeiwaa', 'Frimpong', 'Lecturer', 'HSS', 'Social Research');

INSERT INTO persons (person_type, first_name, middle_name, last_name, preferred_name, username)
SELECT 'FACULTY', d.first_name, d.middle_name, d.last_name, d.first_name, d.username
FROM demo_faculty d
WHERE NOT EXISTS (SELECT 1 FROM persons p WHERE p.username = d.username);

SET @next_fac = (SELECT next_value FROM id_counters WHERE counter_name = 'FAC');
INSERT INTO faculty (person_id, staff_number, title, academic_rank, department_id, specialization)
SELECT p.person_id,
       CONCAT('FAC', LPAD(@next_fac + ROW_NUMBER() OVER (ORDER BY d.sort_order) - 1, 4, '0')),
       d.title, d.academic_rank, dep.department_id, d.specialization
FROM demo_faculty d
JOIN persons p ON p.username = d.username
LEFT JOIN departments dep ON dep.code = d.dept
WHERE NOT EXISTS (SELECT 1 FROM faculty f WHERE f.person_id = p.person_id);

UPDATE id_counters
SET next_value = GREATEST(next_value,
        (SELECT COALESCE(MAX(CAST(SUBSTRING(staff_number, 4) AS UNSIGNED)), 0) + 1 FROM faculty))
WHERE counter_name = 'FAC';


-- ---------------------------------------------------------------------
-- Step 5: a finance officer, who records the payments
-- ---------------------------------------------------------------------
INSERT INTO persons (person_type, first_name, last_name, preferred_name, username)
SELECT 'ADMIN', 'Comfort', 'Asamoah', 'Comfort', 'comfort.asamoah'
FROM DUAL
WHERE NOT EXISTS (SELECT 1 FROM persons WHERE username = 'comfort.asamoah');

INSERT INTO admin_staff (person_id, staff_number, job_title, unit, hire_date)
SELECT p.person_id,
       CONCAT('ADM', LPAD((SELECT next_value FROM id_counters WHERE counter_name = 'ADM'), 4, '0')),
       'Finance Officer', 'Finance', '2019-09-02'
FROM persons p
WHERE p.username = 'comfort.asamoah'
  AND NOT EXISTS (SELECT 1 FROM admin_staff a WHERE a.person_id = p.person_id);

UPDATE id_counters
SET next_value = GREATEST(next_value,
        (SELECT COALESCE(MAX(CAST(SUBSTRING(staff_number, 4) AS UNSIGNED)), 0) + 1 FROM admin_staff))
WHERE counter_name = 'ADM';


-- ---------------------------------------------------------------------
-- Step 6: students. Index numbers continue from id_counters and end in
-- the year they graduate (admission year + 4), like the app does.
-- ---------------------------------------------------------------------
DROP TEMPORARY TABLE IF EXISTS demo_students;
CREATE TEMPORARY TABLE demo_students (
    sort_order INT, username VARCHAR(80), first_name VARCHAR(50), middle_name VARCHAR(50),
    last_name VARCHAR(50), preferred_name VARCHAR(50), gender VARCHAR(10),
    nationality VARCHAR(60), date_of_birth DATE, programme VARCHAR(20), admission_year INT,
    previous_school VARCHAR(120), entry_qualification VARCHAR(60), guardian_name VARCHAR(100),
    phone VARCHAR(20), guardian_phone VARCHAR(20));
INSERT INTO demo_students VALUES
    (1, 'abena.ampofo', 'Abena', 'Serwaa', 'Ampofo', 'Abena', 'FEMALE', 'Ghanaian', '2004-03-11', 'BSC-CS', 2022, 'Wesley Girls'' High School', 'WASSCE', 'Kwame Ampofo', '+233 20 555 0101', '+233 24 555 0201'),
    (2, 'kwabena.oseibonsu', 'Kwabena', NULL, 'Osei-Bonsu', 'Kwabena', 'MALE', 'Ghanaian', '2004-07-02', 'BSC-CS', 2022, 'Prempeh College', 'WASSCE', 'Grace Osei-Bonsu', '+233 20 555 0102', '+233 24 555 0202'),
    (3, 'chiamaka.eze', 'Chiamaka', 'Adaora', 'Eze', 'Chiamaka', 'FEMALE', 'Nigerian', '2004-01-25', 'BSC-CS', 2022, 'Queen''s College, Lagos', 'WASSCE', 'Ngozi Eze', '+233 20 555 0103', '+233 24 555 0203'),
    (4, 'tendai.moyo', 'Tendai', NULL, 'Moyo', 'Tendai', 'MALE', 'Zimbabwean', '2003-10-19', 'BSC-CS', 2022, 'Prince Edward School', 'A Level', 'Rudo Moyo', '+233 20 555 0104', '+233 24 555 0204'),
    (5, 'ewurabena.hagan', 'Ewurabena', NULL, 'Hagan', 'Ewurabena', 'FEMALE', 'Ghanaian', '2004-05-30', 'BSC-CS', 2022, 'Holy Child School', 'WASSCE', 'Joseph Hagan', '+233 20 555 0105', '+233 24 555 0205'),
    (6, 'kofi.boadu', 'Kofi', 'Mensah', 'Boadu', 'Kofi', 'MALE', 'Ghanaian', '2004-02-14', 'BSC-CS', 2022, 'Mfantsipim School', 'WASSCE', 'Afua Boadu', '+233 20 555 0106', '+233 24 555 0206'),
    (7, 'akosua.nyarko', 'Akosua', NULL, 'Nyarko', 'Akosua', 'FEMALE', 'Ghanaian', '2004-09-08', 'BSC-MIS', 2022, 'Aburi Girls Senior High School', 'WASSCE', 'Yaw Nyarko', '+233 20 555 0107', '+233 24 555 0207'),
    (8, 'daniel.kwarteng', 'Daniel', 'Kojo', 'Kwarteng', 'Daniel', 'MALE', 'Ghanaian', '2003-12-01', 'BSC-MIS', 2022, 'Achimota School', 'WASSCE', 'Esther Kwarteng', '+233 20 555 0108', '+233 24 555 0208'),
    (9, 'amara.okonkwo', 'Amara', NULL, 'Okonkwo', 'Amara', 'FEMALE', 'Nigerian', '2005-04-17', 'BSC-CS', 2023, 'Loyola Jesuit College', 'WASSCE', 'Chidi Okonkwo', '+233 20 555 0109', '+233 24 555 0209'),
    (10, 'jeanpaul.habimana', 'Jean-Paul', NULL, 'Habimana', 'Jean-Paul', 'MALE', 'Rwandan', '2005-06-23', 'BSC-CS', 2023, 'Lycee de Kigali', 'A Level', 'Claudine Uwase', '+233 20 555 0110', '+233 24 555 0210'),
    (11, 'selasi.kumah', 'Selasi', NULL, 'Kumah', 'Selasi', 'MALE', 'Ghanaian', '2005-02-09', 'BSC-CS', 2023, 'Mawuli School', 'WASSCE', 'Dela Kumah', '+233 20 555 0111', '+233 24 555 0211'),
    (12, 'wanjiru.kamau', 'Wanjiru', NULL, 'Kamau', 'Wanjiru', 'FEMALE', 'Kenyan', '2005-08-12', 'BSC-CS', 2023, 'Alliance Girls High School', 'KCSE', 'Peter Kamau', '+233 20 555 0112', '+233 24 555 0212'),
    (13, 'nii.tetteh', 'Nii', 'Armah', 'Tetteh', 'Nii', 'MALE', 'Ghanaian', '2006-03-03', 'BSC-CS', 2024, 'Accra Academy', 'WASSCE', 'Naa Tetteh', '+233 20 555 0113', '+233 24 555 0213'),
    (14, 'adwoa.asante', 'Adwoa', 'Pokuaa', 'Asante', 'Adwoa', 'FEMALE', 'Ghanaian', '2006-11-27', 'BSC-CS', 2024, 'St. Louis Senior High School', 'WASSCE', 'Kwasi Asante', '+233 20 555 0114', '+233 24 555 0214'),
    (15, 'ibrahim.alhassan', 'Ibrahim', NULL, 'Alhassan', 'Ibrahim', 'MALE', 'Ghanaian', '2006-01-15', 'BSC-CS', 2024, 'Tamale Senior High School', 'WASSCE', 'Fuseini Alhassan', '+233 20 555 0115', '+233 24 555 0215'),
    (16, 'mariam.diallo', 'Mariam', NULL, 'Diallo', 'Mariam', 'FEMALE', 'Senegalese', '2006-05-05', 'BSC-CS', 2024, 'Lycee Seydina Limamou Laye', 'Baccalaureat', 'Aminata Diallo', '+233 20 555 0116', '+233 24 555 0216'),
    (17, 'elikem.ahadzi', 'Elikem', NULL, 'Ahadzi', 'Elikem', 'MALE', 'Ghanaian', '2007-02-20', 'BSC-CS', 2025, 'Keta Senior High Technical School', 'WASSCE', 'Mawuena Ahadzi', '+233 20 555 0117', '+233 24 555 0217'),
    (18, 'naa.lamptey', 'Naa', 'Adjeley', 'Lamptey', 'Naa', 'FEMALE', 'Ghanaian', '2007-07-14', 'BSC-MIS', 2025, 'Accra Girls Senior High School', 'WASSCE', 'Nii Lamptey', '+233 20 555 0118', '+233 24 555 0218'),
    (19, 'thabo.nkosi', 'Thabo', NULL, 'Nkosi', 'Thabo', 'MALE', 'South African', '2007-04-04', 'BSC-CS', 2025, 'King Edward VII School', 'NSC', 'Lerato Nkosi', '+233 20 555 0119', '+233 24 555 0219'),
    (20, 'afia.danso', 'Afia', 'Boatemaa', 'Danso', 'Afia', 'FEMALE', 'Ghanaian', '2008-01-09', 'BSC-CS', 2026, 'Ghana National College', 'WASSCE', 'Kwadwo Danso', '+233 20 555 0120', '+233 24 555 0220'),
    (21, 'kelechi.obi', 'Kelechi', NULL, 'Obi', 'Kelechi', 'MALE', 'Nigerian', '2008-03-28', 'BSC-CS', 2026, 'Kings College, Lagos', 'WASSCE', 'Ifeoma Obi', '+233 20 555 0121', '+233 24 555 0221'),
    (22, 'esi.arthur', 'Esi', NULL, 'Arthur', 'Esi', 'FEMALE', 'Ghanaian', '2008-06-16', 'BSC-MIS', 2026, 'Wesley Girls'' High School', 'WASSCE', 'John Arthur', '+233 20 555 0122', '+233 24 555 0222');

INSERT INTO persons (person_type, first_name, middle_name, last_name, preferred_name, username, phone)
SELECT 'STUDENT', d.first_name, d.middle_name, d.last_name, d.preferred_name, d.username, d.phone
FROM demo_students d
WHERE NOT EXISTS (SELECT 1 FROM persons p WHERE p.username = d.username);

SET @next_student = (SELECT next_value FROM id_counters WHERE counter_name = 'STUDENT');
INSERT INTO students (person_id, index_number, date_of_birth, gender, nationality,
                      guardian_name, guardian_phone, previous_school, entry_qualification,
                      programme_id, admission_year, status)
SELECT p.person_id,
       CONCAT(LPAD(@next_student + ROW_NUMBER() OVER (ORDER BY d.sort_order) - 1, 4, '0'),
              d.admission_year + 4),
       d.date_of_birth, d.gender, d.nationality, d.guardian_name, d.guardian_phone,
       d.previous_school, d.entry_qualification, pr.programme_id, d.admission_year, 'ACTIVE'
FROM demo_students d
JOIN persons p ON p.username = d.username
JOIN programmes pr ON pr.code = d.programme
WHERE NOT EXISTS (SELECT 1 FROM students s WHERE s.person_id = p.person_id);

UPDATE id_counters
SET next_value = GREATEST(next_value,
        (SELECT COALESCE(MAX(CAST(LEFT(index_number, 4) AS UNSIGNED)), 0) + 1 FROM students))
WHERE counter_name = 'STUDENT';


-- ---------------------------------------------------------------------
-- Step 7: course offerings, each with its lecturer
-- Past semesters: added. Fall 2026: added if missing; a Fall 2026
-- offering that has no lecturer yet gets the one below. A lecturer
-- someone already chose is never changed.
-- ---------------------------------------------------------------------
DROP TEMPORARY TABLE IF EXISTS demo_offerings;
CREATE TEMPORARY TABLE demo_offerings (
    course_code VARCHAR(20), semester_name VARCHAR(40), lecturer VARCHAR(80));
INSERT INTO demo_offerings VALUES
    ('BUSA161A', 'Fall 2022', 'jewel.thompson'),
    ('CS111', 'Fall 2022', 'kwabena.bamfo'),
    ('ENGL112', 'Fall 2022', 'alimsiwen.ayaawan'),
    ('MATH121', 'Fall 2022', 'enock.opoku'),
    ('MATH141', 'Fall 2022', 'joseph.otoo'),
    ('BUSA162', 'Spring 2023', 'jewel.thompson'),
    ('CS212', 'Spring 2023', 'ayorkor.korsah'),
    ('ENGL113', 'Spring 2023', 'alimsiwen.ayaawan'),
    ('MATH122', 'Spring 2023', 'enock.opoku'),
    ('MATH142', 'Spring 2023', 'joseph.otoo'),
    ('SOAN111', 'Spring 2023', 'nana.sarpong'),
    ('BUSA100', 'Fall 2023', 'adaeze.okafor'),
    ('BUSA161A', 'Fall 2023', 'jewel.thompson'),
    ('CS111', 'Fall 2023', 'kwabena.bamfo'),
    ('CS213', 'Fall 2023', 'govindha.yeluripati'),
    ('CS221', 'Fall 2023', 'kwadwo.osafomaafo'),
    ('ENGL112', 'Fall 2023', 'hassana.mahama'),
    ('MATH141', 'Fall 2023', 'joseph.otoo'),
    ('MATH221', 'Fall 2023', 'joseph.otoo'),
    ('SOAN211', 'Fall 2023', 'nana.sarpong'),
    ('BUSA162', 'Spring 2024', 'jewel.thompson'),
    ('CS212', 'Spring 2024', 'daniel.addo'),
    ('CS222', 'Spring 2024', 'govindha.yeluripati'),
    ('CS254', 'Spring 2024', 'ayorkor.korsah'),
    ('CS323', 'Spring 2024', 'david.sampah'),
    ('ENGL113', 'Spring 2024', 'alimsiwen.ayaawan'),
    ('MATH142', 'Spring 2024', 'joseph.otoo'),
    ('MATH212', 'Spring 2024', 'kojo.amissah'),
    ('MATH233', 'Spring 2024', 'enock.opoku'),
    ('SOAN111', 'Spring 2024', 'nana.sarpong'),
    ('SOAN311', 'Spring 2024', 'nana.sarpong'),
    ('BUSA100', 'Fall 2024', 'adaeze.okafor'),
    ('BUSA161A', 'Fall 2024', 'jewel.thompson'),
    ('BUSA224', 'Fall 2024', 'fiifi.quansah'),
    ('CS111', 'Fall 2024', 'kwabena.bamfo'),
    ('CS213', 'Fall 2024', 'daniel.addo'),
    ('CS221', 'Fall 2024', 'kwadwo.osafomaafo'),
    ('CS313', 'Fall 2024', 'kofi.adjei'),
    ('CS341', 'Fall 2024', 'david.sampah'),
    ('CS456', 'Fall 2024', 'sampson.asare'),
    ('ENGL112', 'Fall 2024', 'alimsiwen.ayaawan'),
    ('IS351', 'Fall 2024', 'joseph.adjei'),
    ('MATH141', 'Fall 2024', 'joseph.otoo'),
    ('MATH221', 'Fall 2024', 'enock.opoku'),
    ('SOAN211', 'Fall 2024', 'nana.sarpong'),
    ('SOAN411', 'Fall 2024', 'nana.sarpong'),
    ('BUSA162', 'Spring 2025', 'jewel.thompson'),
    ('CS212', 'Spring 2025', 'ayorkor.korsah'),
    ('CS222', 'Spring 2025', 'ayorkor.korsah'),
    ('CS254', 'Spring 2025', 'kwabena.bamfo'),
    ('CS314', 'Spring 2025', 'selorm.kpodo'),
    ('CS323', 'Spring 2025', 'joseph.adjei'),
    ('CS331', 'Spring 2025', 'albert.dede'),
    ('CS361', 'Spring 2025', 'kojo.amissah'),
    ('CS415', 'Spring 2025', 'david.adjeponyamoah'),
    ('ENGL113', 'Spring 2025', 'alimsiwen.ayaawan'),
    ('IS333', 'Spring 2025', 'edem.gbedemah'),
    ('IS362', 'Spring 2025', 'joseph.adjei'),
    ('IS371', 'Spring 2025', 'david.sampah'),
    ('MATH142', 'Spring 2025', 'joseph.otoo'),
    ('MATH212', 'Spring 2025', 'kojo.amissah'),
    ('SOAN111', 'Spring 2025', 'nana.sarpong'),
    ('SOAN311', 'Spring 2025', 'nana.sarpong'),
    ('SOAN325', 'Spring 2025', 'yaa.frimpong'),
    ('BUSA100', 'Fall 2025', 'adaeze.okafor'),
    ('BUSA161A', 'Fall 2025', 'jewel.thompson'),
    ('BUSA210', 'Fall 2025', 'anthony.esselanderson'),
    ('BUSA224', 'Fall 2025', 'fiifi.quansah'),
    ('CS111', 'Fall 2025', 'kwabena.bamfo'),
    ('CS213', 'Fall 2025', 'david.adjeponyamoah'),
    ('CS221', 'Fall 2025', 'kwadwo.osafomaafo'),
    ('CS313', 'Fall 2025', 'kofi.adjei'),
    ('CS341', 'Fall 2025', 'david.sampah'),
    ('CS435', 'Fall 2025', 'kwadwo.osafomaafo'),
    ('CS442', 'Fall 2025', 'david.sampah'),
    ('CS456', 'Fall 2025', 'sampson.asare'),
    ('CS458', 'Fall 2025', 'nathan.amanquah'),
    ('CS461', 'Fall 2025', 'kwabena.bamfo'),
    ('ENGL112', 'Fall 2025', 'hassana.mahama'),
    ('IS451', 'Fall 2025', 'govindha.yeluripati'),
    ('MATH121', 'Fall 2025', 'enock.opoku'),
    ('MATH141', 'Fall 2025', 'joseph.otoo'),
    ('MATH221', 'Fall 2025', 'joseph.otoo'),
    ('SOAN211', 'Fall 2025', 'nana.sarpong'),
    ('SOAN411', 'Fall 2025', 'nana.sarpong'),
    ('BUSA162', 'Spring 2026', 'jewel.thompson'),
    ('BUSA405', 'Spring 2026', 'fiifi.quansah'),
    ('BUSA423', 'Spring 2026', 'anthony.esselanderson'),
    ('CS212', 'Spring 2026', 'daniel.addo'),
    ('CS222', 'Spring 2026', 'govindha.yeluripati'),
    ('CS254', 'Spring 2026', 'ayorkor.korsah'),
    ('CS314', 'Spring 2026', 'selorm.kpodo'),
    ('CS323', 'Spring 2026', 'david.sampah'),
    ('CS331', 'Spring 2026', 'albert.dede'),
    ('CS361', 'Spring 2026', 'kojo.amissah'),
    ('CS415', 'Spring 2026', 'david.adjeponyamoah'),
    ('CS424', 'Spring 2026', 'kwadwo.osafomaafo'),
    ('CS432', 'Spring 2026', 'charles.adjetey'),
    ('CS441', 'Spring 2026', 'david.sampah'),
    ('CS452', 'Spring 2026', 'dennis.owusu'),
    ('CS459', 'Spring 2026', 'dennis.owusu'),
    ('ENGL113', 'Spring 2026', 'alimsiwen.ayaawan'),
    ('MATH122', 'Spring 2026', 'enock.opoku'),
    ('MATH142', 'Spring 2026', 'joseph.otoo'),
    ('MATH212', 'Spring 2026', 'kojo.amissah'),
    ('SOAN111', 'Spring 2026', 'nana.sarpong'),
    ('SOAN311', 'Spring 2026', 'nana.sarpong'),
    ('SOAN325', 'Spring 2026', 'yaa.frimpong'),
    ('BUSA100', 'Fall 2026', 'adaeze.okafor'),
    ('BUSA161A', 'Fall 2026', 'jewel.thompson'),
    ('BUSA224', 'Fall 2026', 'fiifi.quansah'),
    ('CS111', 'Fall 2026', 'kwabena.bamfo'),
    ('CS213', 'Fall 2026', 'govindha.yeluripati'),
    ('CS221', 'Fall 2026', 'kwadwo.osafomaafo'),
    ('CS313', 'Fall 2026', 'kofi.adjei'),
    ('CS341', 'Fall 2026', 'david.sampah'),
    ('CS435', 'Fall 2026', 'charles.adjetey'),
    ('CS456', 'Fall 2026', 'sampson.asare'),
    ('CS458', 'Fall 2026', 'nathan.amanquah'),
    ('CS461', 'Fall 2026', 'kwabena.bamfo'),
    ('ENGL112', 'Fall 2026', 'alimsiwen.ayaawan'),
    ('MATH121', 'Fall 2026', 'enock.opoku'),
    ('MATH141', 'Fall 2026', 'joseph.otoo'),
    ('MATH221', 'Fall 2026', 'enock.opoku'),
    ('SOAN211', 'Fall 2026', 'nana.sarpong'),
    ('SOAN411', 'Fall 2026', 'nana.sarpong'),
    ('BUSA321', 'Fall 2026', 'anthony.esselanderson'),
    ('BUSA350', 'Fall 2026', 'kwaku.asante'),
    ('CE451', 'Fall 2026', 'nathan.amanquah'),
    ('CS413', 'Fall 2026', 'kwadwo.osafomaafo'),
    ('ECON201', 'Fall 2026', 'kwaku.asante'),
    ('ECON202', 'Fall 2026', 'kwaku.asante');

INSERT INTO course_offerings (course_id, semester_id, lecturer_id, capacity)
SELECT c.course_id, s.semester_id, f.person_id, 60
FROM demo_offerings d
JOIN courses c ON c.code = d.course_code
JOIN semesters s ON s.name = d.semester_name
JOIN persons p ON p.username = d.lecturer
JOIN faculty f ON f.person_id = p.person_id
WHERE d.course_code IN (SELECT code FROM demo_courses)
  AND NOT EXISTS (SELECT 1 FROM course_offerings o
                  WHERE o.course_id = c.course_id AND o.semester_id = s.semester_id);

UPDATE course_offerings o
JOIN courses c ON c.course_id = o.course_id
JOIN semesters s ON s.semester_id = o.semester_id
JOIN demo_offerings d ON d.course_code = c.code AND d.semester_name = s.name
JOIN persons p ON p.username = d.lecturer
JOIN faculty f ON f.person_id = p.person_id
SET o.lecturer_id = f.person_id
WHERE o.lecturer_id IS NULL;


-- ---------------------------------------------------------------------
-- Step 8: registrations and grades
-- A score of NULL = registered in Fall 2026, no grade yet.
-- Grades are entered by the course's lecturer, a few days after the
-- semester ends.
-- ---------------------------------------------------------------------
DROP TEMPORARY TABLE IF EXISTS demo_results;
CREATE TEMPORARY TABLE demo_results (
    username VARCHAR(80), course_code VARCHAR(20), semester_name VARCHAR(40), score DECIMAL(5,2));
INSERT INTO demo_results VALUES
    ('abena.ampofo', 'MATH141', 'Fall 2022', 91.00),
    ('abena.ampofo', 'ENGL112', 'Fall 2022', 94.00),
    ('abena.ampofo', 'BUSA161A', 'Fall 2022', 89.00),
    ('abena.ampofo', 'CS111', 'Fall 2022', 72.00),
    ('abena.ampofo', 'SOAN111', 'Spring 2023', 79.50),
    ('abena.ampofo', 'MATH142', 'Spring 2023', 86.50),
    ('abena.ampofo', 'ENGL113', 'Spring 2023', 85.50),
    ('abena.ampofo', 'BUSA162', 'Spring 2023', 78.00),
    ('abena.ampofo', 'CS212', 'Spring 2023', 78.00),
    ('abena.ampofo', 'SOAN211', 'Fall 2023', 95.00),
    ('abena.ampofo', 'MATH221', 'Fall 2023', 89.50),
    ('abena.ampofo', 'BUSA100', 'Fall 2023', 76.50),
    ('abena.ampofo', 'CS221', 'Fall 2023', 91.50),
    ('abena.ampofo', 'CS213', 'Fall 2023', 95.50),
    ('abena.ampofo', 'SOAN311', 'Spring 2024', 91.50),
    ('abena.ampofo', 'MATH212', 'Spring 2024', 94.50),
    ('abena.ampofo', 'CS222', 'Spring 2024', 87.50),
    ('abena.ampofo', 'CS323', 'Spring 2024', 89.00),
    ('abena.ampofo', 'CS254', 'Spring 2024', 88.50),
    ('abena.ampofo', 'SOAN411', 'Fall 2024', 91.00),
    ('abena.ampofo', 'CS341', 'Fall 2024', 87.00),
    ('abena.ampofo', 'CS456', 'Fall 2024', 94.50),
    ('abena.ampofo', 'CS313', 'Fall 2024', 78.50),
    ('abena.ampofo', 'CS415', 'Spring 2025', 93.50),
    ('abena.ampofo', 'CS331', 'Spring 2025', 88.00),
    ('abena.ampofo', 'SOAN325', 'Spring 2025', 87.00),
    ('abena.ampofo', 'CS361', 'Spring 2025', 88.00),
    ('abena.ampofo', 'CS314', 'Spring 2025', 87.50),
    ('abena.ampofo', 'CS435', 'Fall 2025', 77.00),
    ('abena.ampofo', 'BUSA224', 'Fall 2025', 79.00),
    ('abena.ampofo', 'CS458', 'Fall 2025', 94.50),
    ('abena.ampofo', 'CS461', 'Fall 2025', 89.00),
    ('abena.ampofo', 'CS432', 'Spring 2026', 90.00),
    ('abena.ampofo', 'CS452', 'Spring 2026', 89.50),
    ('abena.ampofo', 'CS459', 'Spring 2026', 90.00),
    ('abena.ampofo', 'CS424', 'Spring 2026', 89.00),
    ('abena.ampofo', 'CS441', 'Spring 2026', 90.50),
    ('kwabena.oseibonsu', 'MATH141', 'Fall 2022', 72.50),
    ('kwabena.oseibonsu', 'ENGL112', 'Fall 2022', 87.50),
    ('kwabena.oseibonsu', 'BUSA161A', 'Fall 2022', 86.50),
    ('kwabena.oseibonsu', 'CS111', 'Fall 2022', 77.00),
    ('kwabena.oseibonsu', 'SOAN111', 'Spring 2023', 79.50),
    ('kwabena.oseibonsu', 'MATH142', 'Spring 2023', 91.00),
    ('kwabena.oseibonsu', 'ENGL113', 'Spring 2023', 90.50),
    ('kwabena.oseibonsu', 'BUSA162', 'Spring 2023', 77.50),
    ('kwabena.oseibonsu', 'CS212', 'Spring 2023', 89.50),
    ('kwabena.oseibonsu', 'SOAN211', 'Fall 2023', 92.00),
    ('kwabena.oseibonsu', 'MATH221', 'Fall 2023', 78.00),
    ('kwabena.oseibonsu', 'BUSA100', 'Fall 2023', 71.50),
    ('kwabena.oseibonsu', 'CS221', 'Fall 2023', 90.00),
    ('kwabena.oseibonsu', 'CS213', 'Fall 2023', 89.00),
    ('kwabena.oseibonsu', 'SOAN311', 'Spring 2024', 79.00),
    ('kwabena.oseibonsu', 'MATH212', 'Spring 2024', 94.50),
    ('kwabena.oseibonsu', 'CS222', 'Spring 2024', 88.00),
    ('kwabena.oseibonsu', 'CS323', 'Spring 2024', 79.00),
    ('kwabena.oseibonsu', 'CS254', 'Spring 2024', 88.00),
    ('kwabena.oseibonsu', 'SOAN411', 'Fall 2024', 86.50),
    ('kwabena.oseibonsu', 'CS341', 'Fall 2024', 78.00),
    ('kwabena.oseibonsu', 'CS456', 'Fall 2024', 94.50),
    ('kwabena.oseibonsu', 'CS313', 'Fall 2024', 79.00),
    ('kwabena.oseibonsu', 'CS415', 'Spring 2025', 79.50),
    ('kwabena.oseibonsu', 'CS331', 'Spring 2025', 72.50),
    ('kwabena.oseibonsu', 'SOAN325', 'Spring 2025', 91.50),
    ('kwabena.oseibonsu', 'CS361', 'Spring 2025', 88.50),
    ('kwabena.oseibonsu', 'CS314', 'Spring 2025', 77.00),
    ('kwabena.oseibonsu', 'CS435', 'Fall 2025', 87.00),
    ('kwabena.oseibonsu', 'BUSA224', 'Fall 2025', 79.50),
    ('kwabena.oseibonsu', 'CS458', 'Fall 2025', 91.50),
    ('kwabena.oseibonsu', 'CS461', 'Fall 2025', 76.00),
    ('kwabena.oseibonsu', 'CS432', 'Spring 2026', 89.50),
    ('kwabena.oseibonsu', 'CS452', 'Spring 2026', 91.50),
    ('kwabena.oseibonsu', 'CS459', 'Spring 2026', 90.50),
    ('kwabena.oseibonsu', 'CS424', 'Spring 2026', 74.00),
    ('kwabena.oseibonsu', 'CS441', 'Spring 2026', 95.00),
    ('chiamaka.eze', 'MATH141', 'Fall 2022', 88.50),
    ('chiamaka.eze', 'ENGL112', 'Fall 2022', 73.50),
    ('chiamaka.eze', 'BUSA161A', 'Fall 2022', 79.50),
    ('chiamaka.eze', 'CS111', 'Fall 2022', 76.50),
    ('chiamaka.eze', 'SOAN111', 'Spring 2023', 95.50),
    ('chiamaka.eze', 'MATH142', 'Spring 2023', 75.50),
    ('chiamaka.eze', 'ENGL113', 'Spring 2023', 74.00),
    ('chiamaka.eze', 'BUSA162', 'Spring 2023', 89.50),
    ('chiamaka.eze', 'CS212', 'Spring 2023', 89.00),
    ('chiamaka.eze', 'SOAN211', 'Fall 2023', 71.00),
    ('chiamaka.eze', 'MATH221', 'Fall 2023', 78.00),
    ('chiamaka.eze', 'BUSA100', 'Fall 2023', 70.50),
    ('chiamaka.eze', 'CS221', 'Fall 2023', 79.00),
    ('chiamaka.eze', 'CS213', 'Fall 2023', 77.50),
    ('chiamaka.eze', 'SOAN311', 'Spring 2024', 95.50),
    ('chiamaka.eze', 'MATH212', 'Spring 2024', 78.00),
    ('chiamaka.eze', 'CS222', 'Spring 2024', 93.00),
    ('chiamaka.eze', 'CS323', 'Spring 2024', 94.50),
    ('chiamaka.eze', 'CS254', 'Spring 2024', 85.50),
    ('chiamaka.eze', 'SOAN411', 'Fall 2024', 77.50),
    ('chiamaka.eze', 'CS341', 'Fall 2024', 87.50),
    ('chiamaka.eze', 'CS456', 'Fall 2024', 74.00),
    ('chiamaka.eze', 'CS313', 'Fall 2024', 91.00),
    ('chiamaka.eze', 'CS415', 'Spring 2025', 72.00),
    ('chiamaka.eze', 'CS331', 'Spring 2025', 77.50),
    ('chiamaka.eze', 'SOAN325', 'Spring 2025', 70.50),
    ('chiamaka.eze', 'CS361', 'Spring 2025', 78.00),
    ('chiamaka.eze', 'CS314', 'Spring 2025', 76.50),
    ('chiamaka.eze', 'CS435', 'Fall 2025', 75.50),
    ('chiamaka.eze', 'BUSA224', 'Fall 2025', 87.50),
    ('chiamaka.eze', 'CS458', 'Fall 2025', 94.50),
    ('chiamaka.eze', 'CS461', 'Fall 2025', 79.00),
    ('chiamaka.eze', 'CS432', 'Spring 2026', 71.50),
    ('chiamaka.eze', 'CS452', 'Spring 2026', 88.50),
    ('chiamaka.eze', 'CS459', 'Spring 2026', 92.00),
    ('chiamaka.eze', 'CS424', 'Spring 2026', 77.50),
    ('chiamaka.eze', 'CS441', 'Spring 2026', 78.50),
    ('tendai.moyo', 'MATH141', 'Fall 2022', 77.00),
    ('tendai.moyo', 'ENGL112', 'Fall 2022', 71.50),
    ('tendai.moyo', 'BUSA161A', 'Fall 2022', 74.00),
    ('tendai.moyo', 'CS111', 'Fall 2022', 67.50),
    ('tendai.moyo', 'SOAN111', 'Spring 2023', 74.00),
    ('tendai.moyo', 'MATH142', 'Spring 2023', 73.00),
    ('tendai.moyo', 'ENGL113', 'Spring 2023', 64.00),
    ('tendai.moyo', 'BUSA162', 'Spring 2023', 67.50),
    ('tendai.moyo', 'CS212', 'Spring 2023', 67.00),
    ('tendai.moyo', 'SOAN211', 'Fall 2023', 70.50),
    ('tendai.moyo', 'MATH221', 'Fall 2023', 73.00),
    ('tendai.moyo', 'BUSA100', 'Fall 2023', 72.00),
    ('tendai.moyo', 'CS221', 'Fall 2023', 62.00),
    ('tendai.moyo', 'CS213', 'Fall 2023', 72.00),
    ('tendai.moyo', 'SOAN311', 'Spring 2024', 72.00),
    ('tendai.moyo', 'MATH212', 'Spring 2024', 66.00),
    ('tendai.moyo', 'CS222', 'Spring 2024', 65.50),
    ('tendai.moyo', 'CS323', 'Spring 2024', 69.00),
    ('tendai.moyo', 'CS254', 'Spring 2024', 76.00),
    ('tendai.moyo', 'SOAN411', 'Fall 2024', 74.00),
    ('tendai.moyo', 'CS341', 'Fall 2024', 61.50),
    ('tendai.moyo', 'CS456', 'Fall 2024', 74.50),
    ('tendai.moyo', 'CS313', 'Fall 2024', 74.50),
    ('tendai.moyo', 'CS415', 'Spring 2025', 73.50),
    ('tendai.moyo', 'CS331', 'Spring 2025', 62.00),
    ('tendai.moyo', 'SOAN325', 'Spring 2025', 78.50),
    ('tendai.moyo', 'CS361', 'Spring 2025', 63.00),
    ('tendai.moyo', 'CS314', 'Spring 2025', 72.50),
    ('tendai.moyo', 'CS435', 'Fall 2025', 72.50),
    ('tendai.moyo', 'BUSA224', 'Fall 2025', 77.50),
    ('tendai.moyo', 'CS458', 'Fall 2025', 68.50),
    ('tendai.moyo', 'CS461', 'Fall 2025', 68.00),
    ('tendai.moyo', 'CS432', 'Spring 2026', 72.50),
    ('tendai.moyo', 'CS452', 'Spring 2026', 66.00),
    ('tendai.moyo', 'CS459', 'Spring 2026', 67.00),
    ('tendai.moyo', 'CS424', 'Spring 2026', 70.50),
    ('tendai.moyo', 'CS441', 'Spring 2026', 73.50),
    ('ewurabena.hagan', 'MATH141', 'Fall 2022', 87.00),
    ('ewurabena.hagan', 'ENGL112', 'Fall 2022', 77.00),
    ('ewurabena.hagan', 'BUSA161A', 'Fall 2022', 74.50),
    ('ewurabena.hagan', 'CS111', 'Fall 2022', 71.50),
    ('ewurabena.hagan', 'SOAN111', 'Spring 2023', 87.50),
    ('ewurabena.hagan', 'MATH142', 'Spring 2023', 92.00),
    ('ewurabena.hagan', 'ENGL113', 'Spring 2023', 72.50),
    ('ewurabena.hagan', 'BUSA162', 'Spring 2023', 89.00),
    ('ewurabena.hagan', 'CS212', 'Spring 2023', 88.00),
    ('ewurabena.hagan', 'SOAN211', 'Fall 2023', 91.00),
    ('ewurabena.hagan', 'MATH221', 'Fall 2023', 95.50),
    ('ewurabena.hagan', 'BUSA100', 'Fall 2023', 78.50),
    ('ewurabena.hagan', 'CS221', 'Fall 2023', 79.00),
    ('ewurabena.hagan', 'CS213', 'Fall 2023', 73.50),
    ('ewurabena.hagan', 'SOAN311', 'Spring 2024', 79.00),
    ('ewurabena.hagan', 'MATH212', 'Spring 2024', 77.00),
    ('ewurabena.hagan', 'CS222', 'Spring 2024', 91.50),
    ('ewurabena.hagan', 'CS323', 'Spring 2024', 78.50),
    ('ewurabena.hagan', 'CS254', 'Spring 2024', 77.50),
    ('ewurabena.hagan', 'SOAN411', 'Fall 2024', 79.00),
    ('ewurabena.hagan', 'CS341', 'Fall 2024', 76.50),
    ('ewurabena.hagan', 'CS456', 'Fall 2024', 77.00),
    ('ewurabena.hagan', 'CS313', 'Fall 2024', 78.50),
    ('ewurabena.hagan', 'CS415', 'Spring 2025', 76.50),
    ('ewurabena.hagan', 'CS331', 'Spring 2025', 73.50),
    ('ewurabena.hagan', 'SOAN325', 'Spring 2025', 76.50),
    ('ewurabena.hagan', 'CS361', 'Spring 2025', 72.00),
    ('ewurabena.hagan', 'CS314', 'Spring 2025', 76.50),
    ('ewurabena.hagan', 'CS435', 'Fall 2025', 95.00),
    ('ewurabena.hagan', 'BUSA224', 'Fall 2025', 92.50),
    ('ewurabena.hagan', 'CS458', 'Fall 2025', 71.50),
    ('ewurabena.hagan', 'CS461', 'Fall 2025', 77.00),
    ('ewurabena.hagan', 'CS432', 'Spring 2026', 86.50),
    ('ewurabena.hagan', 'CS452', 'Spring 2026', 79.00),
    ('ewurabena.hagan', 'CS459', 'Spring 2026', 91.50),
    ('ewurabena.hagan', 'CS424', 'Spring 2026', 78.00),
    ('ewurabena.hagan', 'CS441', 'Spring 2026', 95.00),
    ('kofi.boadu', 'MATH141', 'Fall 2022', 74.00),
    ('kofi.boadu', 'ENGL112', 'Fall 2022', 73.00),
    ('kofi.boadu', 'BUSA161A', 'Fall 2022', 77.50),
    ('kofi.boadu', 'CS111', 'Fall 2022', 74.50),
    ('kofi.boadu', 'SOAN111', 'Spring 2023', 68.50),
    ('kofi.boadu', 'MATH142', 'Spring 2023', 79.00),
    ('kofi.boadu', 'ENGL113', 'Spring 2023', 67.00),
    ('kofi.boadu', 'BUSA162', 'Spring 2023', 72.50),
    ('kofi.boadu', 'CS212', 'Spring 2023', 71.00),
    ('kofi.boadu', 'SOAN211', 'Fall 2023', 77.00),
    ('kofi.boadu', 'MATH221', 'Fall 2023', 72.50),
    ('kofi.boadu', 'BUSA100', 'Fall 2023', 67.50),
    ('kofi.boadu', 'CS221', 'Fall 2023', 76.00),
    ('kofi.boadu', 'CS213', 'Fall 2023', 79.00),
    ('kofi.boadu', 'SOAN311', 'Spring 2024', 66.50),
    ('kofi.boadu', 'MATH212', 'Spring 2024', 67.50),
    ('kofi.boadu', 'CS222', 'Spring 2024', 73.00),
    ('kofi.boadu', 'CS323', 'Spring 2024', 72.00),
    ('kofi.boadu', 'CS254', 'Spring 2024', 73.50),
    ('kofi.boadu', 'SOAN411', 'Fall 2024', 73.50),
    ('kofi.boadu', 'CS341', 'Fall 2024', 77.50),
    ('kofi.boadu', 'CS456', 'Fall 2024', 71.00),
    ('kofi.boadu', 'CS313', 'Fall 2024', 41.00),
    ('kofi.boadu', 'CS415', 'Spring 2025', 74.50),
    ('kofi.boadu', 'CS331', 'Spring 2025', 77.00),
    ('kofi.boadu', 'SOAN325', 'Spring 2025', 77.50),
    ('kofi.boadu', 'CS361', 'Spring 2025', 78.50),
    ('kofi.boadu', 'CS314', 'Spring 2025', 71.00),
    ('kofi.boadu', 'CS435', 'Fall 2025', 73.00),
    ('kofi.boadu', 'BUSA224', 'Fall 2025', 64.00),
    ('kofi.boadu', 'CS458', 'Fall 2025', 71.00),
    ('kofi.boadu', 'CS461', 'Fall 2025', 79.00),
    ('kofi.boadu', 'CS432', 'Spring 2026', 74.00),
    ('kofi.boadu', 'CS452', 'Spring 2026', 78.00),
    ('kofi.boadu', 'CS459', 'Spring 2026', 70.50),
    ('kofi.boadu', 'CS424', 'Spring 2026', 79.00),
    ('kofi.boadu', 'CS441', 'Spring 2026', 76.00),
    ('akosua.nyarko', 'MATH121', 'Fall 2022', 92.50),
    ('akosua.nyarko', 'ENGL112', 'Fall 2022', 94.00),
    ('akosua.nyarko', 'BUSA161A', 'Fall 2022', 72.00),
    ('akosua.nyarko', 'CS111', 'Fall 2022', 95.50),
    ('akosua.nyarko', 'SOAN111', 'Spring 2023', 90.00),
    ('akosua.nyarko', 'MATH122', 'Spring 2023', 86.00),
    ('akosua.nyarko', 'ENGL113', 'Spring 2023', 95.00),
    ('akosua.nyarko', 'BUSA162', 'Spring 2023', 76.00),
    ('akosua.nyarko', 'CS212', 'Spring 2023', 77.50),
    ('akosua.nyarko', 'SOAN211', 'Fall 2023', 89.50),
    ('akosua.nyarko', 'MATH221', 'Fall 2023', 77.50),
    ('akosua.nyarko', 'BUSA100', 'Fall 2023', 94.00),
    ('akosua.nyarko', 'CS221', 'Fall 2023', 87.50),
    ('akosua.nyarko', 'CS213', 'Fall 2023', 87.00),
    ('akosua.nyarko', 'SOAN311', 'Spring 2024', 78.00),
    ('akosua.nyarko', 'MATH233', 'Spring 2024', 79.00),
    ('akosua.nyarko', 'CS222', 'Spring 2024', 71.50),
    ('akosua.nyarko', 'CS323', 'Spring 2024', 67.00),
    ('akosua.nyarko', 'CS254', 'Spring 2024', 92.00),
    ('akosua.nyarko', 'SOAN411', 'Fall 2024', 78.50),
    ('akosua.nyarko', 'CS341', 'Fall 2024', 72.50),
    ('akosua.nyarko', 'IS351', 'Fall 2024', 71.00),
    ('akosua.nyarko', 'BUSA224', 'Fall 2024', 73.50),
    ('akosua.nyarko', 'IS362', 'Spring 2025', 71.00),
    ('akosua.nyarko', 'IS333', 'Spring 2025', 76.50),
    ('akosua.nyarko', 'SOAN325', 'Spring 2025', 77.00),
    ('akosua.nyarko', 'IS371', 'Spring 2025', 94.00),
    ('akosua.nyarko', 'CS442', 'Fall 2025', 76.00),
    ('akosua.nyarko', 'IS451', 'Fall 2025', 71.00),
    ('akosua.nyarko', 'BUSA210', 'Fall 2025', 93.00),
    ('akosua.nyarko', 'CS461', 'Fall 2025', 71.00),
    ('akosua.nyarko', 'BUSA405', 'Spring 2026', 78.00),
    ('akosua.nyarko', 'CS314', 'Spring 2026', 91.00),
    ('akosua.nyarko', 'CS441', 'Spring 2026', 91.50),
    ('akosua.nyarko', 'CS424', 'Spring 2026', 77.00),
    ('akosua.nyarko', 'BUSA423', 'Spring 2026', 74.00),
    ('daniel.kwarteng', 'MATH121', 'Fall 2022', 73.00),
    ('daniel.kwarteng', 'ENGL112', 'Fall 2022', 66.50),
    ('daniel.kwarteng', 'BUSA161A', 'Fall 2022', 66.50),
    ('daniel.kwarteng', 'CS111', 'Fall 2022', 74.00),
    ('daniel.kwarteng', 'SOAN111', 'Spring 2023', 68.00),
    ('daniel.kwarteng', 'MATH122', 'Spring 2023', 68.50),
    ('daniel.kwarteng', 'ENGL113', 'Spring 2023', 73.50),
    ('daniel.kwarteng', 'BUSA162', 'Spring 2023', 65.50),
    ('daniel.kwarteng', 'CS212', 'Spring 2023', 74.00),
    ('daniel.kwarteng', 'SOAN211', 'Fall 2023', 73.00),
    ('daniel.kwarteng', 'MATH221', 'Fall 2023', 74.50),
    ('daniel.kwarteng', 'BUSA100', 'Fall 2023', 66.00),
    ('daniel.kwarteng', 'CS221', 'Fall 2023', 69.00),
    ('daniel.kwarteng', 'CS213', 'Fall 2023', 73.00),
    ('daniel.kwarteng', 'SOAN311', 'Spring 2024', 69.50),
    ('daniel.kwarteng', 'MATH233', 'Spring 2024', 69.00),
    ('daniel.kwarteng', 'CS222', 'Spring 2024', 59.00),
    ('daniel.kwarteng', 'CS323', 'Spring 2024', 66.00),
    ('daniel.kwarteng', 'CS254', 'Spring 2024', 67.50),
    ('daniel.kwarteng', 'SOAN411', 'Fall 2024', 72.50),
    ('daniel.kwarteng', 'CS341', 'Fall 2024', 63.50),
    ('daniel.kwarteng', 'IS351', 'Fall 2024', 72.00),
    ('daniel.kwarteng', 'BUSA224', 'Fall 2024', 62.50),
    ('daniel.kwarteng', 'IS362', 'Spring 2025', 69.00),
    ('daniel.kwarteng', 'IS333', 'Spring 2025', 66.00),
    ('daniel.kwarteng', 'SOAN325', 'Spring 2025', 72.50),
    ('daniel.kwarteng', 'IS371', 'Spring 2025', 72.00),
    ('daniel.kwarteng', 'CS442', 'Fall 2025', 67.00),
    ('daniel.kwarteng', 'IS451', 'Fall 2025', 66.00),
    ('daniel.kwarteng', 'BUSA210', 'Fall 2025', 73.00),
    ('daniel.kwarteng', 'CS461', 'Fall 2025', 69.00),
    ('daniel.kwarteng', 'BUSA405', 'Spring 2026', 66.50),
    ('daniel.kwarteng', 'CS314', 'Spring 2026', 67.00),
    ('daniel.kwarteng', 'CS441', 'Spring 2026', 66.00),
    ('daniel.kwarteng', 'CS424', 'Spring 2026', 67.50),
    ('daniel.kwarteng', 'BUSA423', 'Spring 2026', 71.50),
    ('amara.okonkwo', 'MATH141', 'Fall 2023', 92.50),
    ('amara.okonkwo', 'ENGL112', 'Fall 2023', 76.50),
    ('amara.okonkwo', 'BUSA161A', 'Fall 2023', 76.00),
    ('amara.okonkwo', 'CS111', 'Fall 2023', 90.00),
    ('amara.okonkwo', 'SOAN111', 'Spring 2024', 79.50),
    ('amara.okonkwo', 'MATH142', 'Spring 2024', 75.50),
    ('amara.okonkwo', 'ENGL113', 'Spring 2024', 78.00),
    ('amara.okonkwo', 'BUSA162', 'Spring 2024', 71.50),
    ('amara.okonkwo', 'CS212', 'Spring 2024', 77.50),
    ('amara.okonkwo', 'SOAN211', 'Fall 2024', 70.50),
    ('amara.okonkwo', 'MATH221', 'Fall 2024', 77.00),
    ('amara.okonkwo', 'BUSA100', 'Fall 2024', 76.50),
    ('amara.okonkwo', 'CS221', 'Fall 2024', 73.50),
    ('amara.okonkwo', 'CS213', 'Fall 2024', 73.00),
    ('amara.okonkwo', 'SOAN311', 'Spring 2025', 76.50),
    ('amara.okonkwo', 'MATH212', 'Spring 2025', 91.00),
    ('amara.okonkwo', 'CS222', 'Spring 2025', 78.00),
    ('amara.okonkwo', 'CS323', 'Spring 2025', 71.00),
    ('amara.okonkwo', 'CS254', 'Spring 2025', 78.00),
    ('amara.okonkwo', 'SOAN411', 'Fall 2025', 72.00),
    ('amara.okonkwo', 'CS341', 'Fall 2025', 94.50),
    ('amara.okonkwo', 'CS456', 'Fall 2025', 73.50),
    ('amara.okonkwo', 'CS313', 'Fall 2025', 89.50),
    ('amara.okonkwo', 'CS415', 'Spring 2026', 67.50),
    ('amara.okonkwo', 'CS331', 'Spring 2026', 71.00),
    ('amara.okonkwo', 'SOAN325', 'Spring 2026', 72.50),
    ('amara.okonkwo', 'CS361', 'Spring 2026', 90.50),
    ('amara.okonkwo', 'CS314', 'Spring 2026', 71.50),
    ('amara.okonkwo', 'CS435', 'Fall 2026', NULL),
    ('amara.okonkwo', 'BUSA224', 'Fall 2026', NULL),
    ('amara.okonkwo', 'CS458', 'Fall 2026', NULL),
    ('amara.okonkwo', 'CS461', 'Fall 2026', NULL),
    ('jeanpaul.habimana', 'MATH141', 'Fall 2023', 86.00),
    ('jeanpaul.habimana', 'ENGL112', 'Fall 2023', 66.50),
    ('jeanpaul.habimana', 'BUSA161A', 'Fall 2023', 68.00),
    ('jeanpaul.habimana', 'CS111', 'Fall 2023', 72.00),
    ('jeanpaul.habimana', 'SOAN111', 'Spring 2024', 64.50),
    ('jeanpaul.habimana', 'MATH142', 'Spring 2024', 64.00),
    ('jeanpaul.habimana', 'ENGL113', 'Spring 2024', 66.50),
    ('jeanpaul.habimana', 'BUSA162', 'Spring 2024', 78.00),
    ('jeanpaul.habimana', 'CS212', 'Spring 2024', 79.00),
    ('jeanpaul.habimana', 'SOAN211', 'Fall 2024', 76.00),
    ('jeanpaul.habimana', 'MATH221', 'Fall 2024', 78.50),
    ('jeanpaul.habimana', 'BUSA100', 'Fall 2024', 69.00),
    ('jeanpaul.habimana', 'CS221', 'Fall 2024', 79.00),
    ('jeanpaul.habimana', 'CS213', 'Fall 2024', 69.00),
    ('jeanpaul.habimana', 'SOAN311', 'Spring 2025', 69.00),
    ('jeanpaul.habimana', 'MATH212', 'Spring 2025', 66.00),
    ('jeanpaul.habimana', 'CS222', 'Spring 2025', 75.50),
    ('jeanpaul.habimana', 'CS323', 'Spring 2025', 69.00),
    ('jeanpaul.habimana', 'CS254', 'Spring 2025', 67.50),
    ('jeanpaul.habimana', 'SOAN411', 'Fall 2025', 74.50),
    ('jeanpaul.habimana', 'CS341', 'Fall 2025', 74.00),
    ('jeanpaul.habimana', 'CS456', 'Fall 2025', 76.50),
    ('jeanpaul.habimana', 'CS313', 'Fall 2025', 60.50),
    ('jeanpaul.habimana', 'CS415', 'Spring 2026', 71.50),
    ('jeanpaul.habimana', 'CS331', 'Spring 2026', 72.50),
    ('jeanpaul.habimana', 'SOAN325', 'Spring 2026', 74.00),
    ('jeanpaul.habimana', 'CS361', 'Spring 2026', 72.50),
    ('jeanpaul.habimana', 'CS314', 'Spring 2026', 70.50),
    ('jeanpaul.habimana', 'CS435', 'Fall 2026', NULL),
    ('jeanpaul.habimana', 'BUSA224', 'Fall 2026', NULL),
    ('jeanpaul.habimana', 'CS458', 'Fall 2026', NULL),
    ('jeanpaul.habimana', 'CS461', 'Fall 2026', NULL),
    ('selasi.kumah', 'MATH141', 'Fall 2023', 69.00),
    ('selasi.kumah', 'ENGL112', 'Fall 2023', 69.00),
    ('selasi.kumah', 'BUSA161A', 'Fall 2023', 61.50),
    ('selasi.kumah', 'CS111', 'Fall 2023', 65.50),
    ('selasi.kumah', 'SOAN111', 'Spring 2024', 67.00),
    ('selasi.kumah', 'MATH142', 'Spring 2024', 71.50),
    ('selasi.kumah', 'ENGL113', 'Spring 2024', 71.50),
    ('selasi.kumah', 'BUSA162', 'Spring 2024', 69.00),
    ('selasi.kumah', 'CS212', 'Spring 2024', 71.50),
    ('selasi.kumah', 'SOAN211', 'Fall 2024', 69.50),
    ('selasi.kumah', 'MATH221', 'Fall 2024', 64.00),
    ('selasi.kumah', 'BUSA100', 'Fall 2024', 57.50),
    ('selasi.kumah', 'CS221', 'Fall 2024', 67.00),
    ('selasi.kumah', 'CS213', 'Fall 2024', 67.00),
    ('selasi.kumah', 'SOAN311', 'Spring 2025', 68.50),
    ('selasi.kumah', 'MATH212', 'Spring 2025', 66.50),
    ('selasi.kumah', 'CS222', 'Spring 2025', 63.00),
    ('selasi.kumah', 'CS323', 'Spring 2025', 58.50),
    ('selasi.kumah', 'CS254', 'Spring 2025', 67.50),
    ('selasi.kumah', 'SOAN411', 'Fall 2025', 66.00),
    ('selasi.kumah', 'CS341', 'Fall 2025', 70.50),
    ('selasi.kumah', 'CS456', 'Fall 2025', 64.00),
    ('selasi.kumah', 'CS313', 'Fall 2025', 66.00),
    ('selasi.kumah', 'CS415', 'Spring 2026', 64.50),
    ('selasi.kumah', 'CS331', 'Spring 2026', 63.50),
    ('selasi.kumah', 'SOAN325', 'Spring 2026', 67.00),
    ('selasi.kumah', 'CS361', 'Spring 2026', 62.00),
    ('selasi.kumah', 'CS314', 'Spring 2026', 73.50),
    ('selasi.kumah', 'CS435', 'Fall 2026', NULL),
    ('selasi.kumah', 'BUSA224', 'Fall 2026', NULL),
    ('selasi.kumah', 'CS458', 'Fall 2026', NULL),
    ('selasi.kumah', 'CS461', 'Fall 2026', NULL),
    ('wanjiru.kamau', 'MATH141', 'Fall 2023', 89.00),
    ('wanjiru.kamau', 'ENGL112', 'Fall 2023', 91.50),
    ('wanjiru.kamau', 'BUSA161A', 'Fall 2023', 92.00),
    ('wanjiru.kamau', 'CS111', 'Fall 2023', 89.50),
    ('wanjiru.kamau', 'SOAN111', 'Spring 2024', 77.50),
    ('wanjiru.kamau', 'MATH142', 'Spring 2024', 71.00),
    ('wanjiru.kamau', 'ENGL113', 'Spring 2024', 79.00),
    ('wanjiru.kamau', 'BUSA162', 'Spring 2024', 94.50),
    ('wanjiru.kamau', 'CS212', 'Spring 2024', 79.00),
    ('wanjiru.kamau', 'SOAN211', 'Fall 2024', 90.00),
    ('wanjiru.kamau', 'MATH221', 'Fall 2024', 73.00),
    ('wanjiru.kamau', 'BUSA100', 'Fall 2024', 77.50),
    ('wanjiru.kamau', 'CS221', 'Fall 2024', 89.00),
    ('wanjiru.kamau', 'CS213', 'Fall 2024', 75.50),
    ('wanjiru.kamau', 'SOAN311', 'Spring 2025', 90.50),
    ('wanjiru.kamau', 'MATH212', 'Spring 2025', 87.50),
    ('wanjiru.kamau', 'CS222', 'Spring 2025', 94.00),
    ('wanjiru.kamau', 'CS323', 'Spring 2025', 95.50),
    ('wanjiru.kamau', 'CS254', 'Spring 2025', 92.00),
    ('wanjiru.kamau', 'SOAN411', 'Fall 2025', 90.00),
    ('wanjiru.kamau', 'CS341', 'Fall 2025', 93.00),
    ('wanjiru.kamau', 'CS456', 'Fall 2025', 87.50),
    ('wanjiru.kamau', 'CS313', 'Fall 2025', 71.00),
    ('wanjiru.kamau', 'CS415', 'Spring 2026', 77.00),
    ('wanjiru.kamau', 'CS331', 'Spring 2026', 87.50),
    ('wanjiru.kamau', 'SOAN325', 'Spring 2026', 94.00),
    ('wanjiru.kamau', 'CS361', 'Spring 2026', 76.50),
    ('wanjiru.kamau', 'CS314', 'Spring 2026', 77.00),
    ('wanjiru.kamau', 'CS435', 'Fall 2026', NULL),
    ('wanjiru.kamau', 'BUSA224', 'Fall 2026', NULL),
    ('wanjiru.kamau', 'CS458', 'Fall 2026', NULL),
    ('wanjiru.kamau', 'CS461', 'Fall 2026', NULL),
    ('nii.tetteh', 'MATH141', 'Fall 2024', 67.00),
    ('nii.tetteh', 'ENGL112', 'Fall 2024', 86.00),
    ('nii.tetteh', 'BUSA161A', 'Fall 2024', 76.00),
    ('nii.tetteh', 'CS111', 'Fall 2024', 77.00),
    ('nii.tetteh', 'SOAN111', 'Spring 2025', 72.00),
    ('nii.tetteh', 'MATH142', 'Spring 2025', 72.00),
    ('nii.tetteh', 'ENGL113', 'Spring 2025', 73.00),
    ('nii.tetteh', 'BUSA162', 'Spring 2025', 73.50),
    ('nii.tetteh', 'CS212', 'Spring 2025', 66.50),
    ('nii.tetteh', 'SOAN211', 'Fall 2025', 73.50),
    ('nii.tetteh', 'MATH221', 'Fall 2025', 73.50),
    ('nii.tetteh', 'BUSA100', 'Fall 2025', 65.50),
    ('nii.tetteh', 'CS221', 'Fall 2025', 74.50),
    ('nii.tetteh', 'CS213', 'Fall 2025', 73.00),
    ('nii.tetteh', 'SOAN311', 'Spring 2026', 74.00),
    ('nii.tetteh', 'MATH212', 'Spring 2026', 93.50),
    ('nii.tetteh', 'CS222', 'Spring 2026', 73.00),
    ('nii.tetteh', 'CS323', 'Spring 2026', 74.00),
    ('nii.tetteh', 'CS254', 'Spring 2026', 90.00),
    ('nii.tetteh', 'SOAN411', 'Fall 2026', NULL),
    ('nii.tetteh', 'CS341', 'Fall 2026', NULL),
    ('nii.tetteh', 'CS456', 'Fall 2026', NULL),
    ('nii.tetteh', 'CS313', 'Fall 2026', NULL),
    ('adwoa.asante', 'MATH141', 'Fall 2024', 87.50),
    ('adwoa.asante', 'ENGL112', 'Fall 2024', 71.50),
    ('adwoa.asante', 'BUSA161A', 'Fall 2024', 87.00),
    ('adwoa.asante', 'CS111', 'Fall 2024', 90.50),
    ('adwoa.asante', 'SOAN111', 'Spring 2025', 94.50),
    ('adwoa.asante', 'MATH142', 'Spring 2025', 79.00),
    ('adwoa.asante', 'ENGL113', 'Spring 2025', 72.50),
    ('adwoa.asante', 'BUSA162', 'Spring 2025', 89.00),
    ('adwoa.asante', 'CS212', 'Spring 2025', 70.50),
    ('adwoa.asante', 'SOAN211', 'Fall 2025', 78.00),
    ('adwoa.asante', 'MATH221', 'Fall 2025', 73.50),
    ('adwoa.asante', 'BUSA100', 'Fall 2025', 76.50),
    ('adwoa.asante', 'CS221', 'Fall 2025', 94.50),
    ('adwoa.asante', 'CS213', 'Fall 2025', 92.50),
    ('adwoa.asante', 'SOAN311', 'Spring 2026', 73.50),
    ('adwoa.asante', 'MATH212', 'Spring 2026', 79.00),
    ('adwoa.asante', 'CS222', 'Spring 2026', 94.00),
    ('adwoa.asante', 'CS323', 'Spring 2026', 92.50),
    ('adwoa.asante', 'CS254', 'Spring 2026', 88.00),
    ('adwoa.asante', 'SOAN411', 'Fall 2026', NULL),
    ('adwoa.asante', 'CS341', 'Fall 2026', NULL),
    ('adwoa.asante', 'CS456', 'Fall 2026', NULL),
    ('adwoa.asante', 'CS313', 'Fall 2026', NULL),
    ('ibrahim.alhassan', 'MATH141', 'Fall 2024', 71.00),
    ('ibrahim.alhassan', 'ENGL112', 'Fall 2024', 70.50),
    ('ibrahim.alhassan', 'BUSA161A', 'Fall 2024', 77.00),
    ('ibrahim.alhassan', 'CS111', 'Fall 2024', 68.50),
    ('ibrahim.alhassan', 'SOAN111', 'Spring 2025', 68.50),
    ('ibrahim.alhassan', 'MATH142', 'Spring 2025', 63.00),
    ('ibrahim.alhassan', 'ENGL113', 'Spring 2025', 73.50),
    ('ibrahim.alhassan', 'BUSA162', 'Spring 2025', 67.00),
    ('ibrahim.alhassan', 'CS212', 'Spring 2025', 76.50),
    ('ibrahim.alhassan', 'SOAN211', 'Fall 2025', 66.00),
    ('ibrahim.alhassan', 'MATH221', 'Fall 2025', 64.50),
    ('ibrahim.alhassan', 'BUSA100', 'Fall 2025', 69.00),
    ('ibrahim.alhassan', 'CS221', 'Fall 2025', 66.00),
    ('ibrahim.alhassan', 'CS213', 'Fall 2025', 78.00),
    ('ibrahim.alhassan', 'SOAN311', 'Spring 2026', 66.50),
    ('ibrahim.alhassan', 'MATH212', 'Spring 2026', 73.00),
    ('ibrahim.alhassan', 'CS222', 'Spring 2026', 78.00),
    ('ibrahim.alhassan', 'CS323', 'Spring 2026', 73.50),
    ('ibrahim.alhassan', 'CS254', 'Spring 2026', 68.00),
    ('ibrahim.alhassan', 'SOAN411', 'Fall 2026', NULL),
    ('ibrahim.alhassan', 'CS341', 'Fall 2026', NULL),
    ('ibrahim.alhassan', 'CS456', 'Fall 2026', NULL),
    ('ibrahim.alhassan', 'CS313', 'Fall 2026', NULL),
    ('mariam.diallo', 'MATH141', 'Fall 2024', 74.00),
    ('mariam.diallo', 'ENGL112', 'Fall 2024', 89.50),
    ('mariam.diallo', 'BUSA161A', 'Fall 2024', 92.50),
    ('mariam.diallo', 'CS111', 'Fall 2024', 74.00),
    ('mariam.diallo', 'SOAN111', 'Spring 2025', 68.00),
    ('mariam.diallo', 'MATH142', 'Spring 2025', 72.00),
    ('mariam.diallo', 'ENGL113', 'Spring 2025', 73.50),
    ('mariam.diallo', 'BUSA162', 'Spring 2025', 79.00),
    ('mariam.diallo', 'CS212', 'Spring 2025', 79.00),
    ('mariam.diallo', 'SOAN211', 'Fall 2025', 73.50),
    ('mariam.diallo', 'MATH221', 'Fall 2025', 78.50),
    ('mariam.diallo', 'BUSA100', 'Fall 2025', 73.50),
    ('mariam.diallo', 'CS221', 'Fall 2025', 78.50),
    ('mariam.diallo', 'CS213', 'Fall 2025', 77.50),
    ('mariam.diallo', 'SOAN311', 'Spring 2026', 73.00),
    ('mariam.diallo', 'MATH212', 'Spring 2026', 72.50),
    ('mariam.diallo', 'CS222', 'Spring 2026', 77.50),
    ('mariam.diallo', 'CS323', 'Spring 2026', 73.00),
    ('mariam.diallo', 'CS254', 'Spring 2026', 76.00),
    ('mariam.diallo', 'SOAN411', 'Fall 2026', NULL),
    ('mariam.diallo', 'CS341', 'Fall 2026', NULL),
    ('mariam.diallo', 'CS456', 'Fall 2026', NULL),
    ('mariam.diallo', 'CS313', 'Fall 2026', NULL),
    ('elikem.ahadzi', 'MATH141', 'Fall 2025', 71.50),
    ('elikem.ahadzi', 'ENGL112', 'Fall 2025', 73.00),
    ('elikem.ahadzi', 'BUSA161A', 'Fall 2025', 76.00),
    ('elikem.ahadzi', 'CS111', 'Fall 2025', 94.00),
    ('elikem.ahadzi', 'SOAN111', 'Spring 2026', 78.00),
    ('elikem.ahadzi', 'MATH142', 'Spring 2026', 72.50),
    ('elikem.ahadzi', 'ENGL113', 'Spring 2026', 78.00),
    ('elikem.ahadzi', 'BUSA162', 'Spring 2026', 77.50),
    ('elikem.ahadzi', 'CS212', 'Spring 2026', 74.00),
    ('elikem.ahadzi', 'SOAN211', 'Fall 2026', NULL),
    ('elikem.ahadzi', 'MATH221', 'Fall 2026', NULL),
    ('elikem.ahadzi', 'BUSA100', 'Fall 2026', NULL),
    ('elikem.ahadzi', 'CS221', 'Fall 2026', NULL),
    ('elikem.ahadzi', 'CS213', 'Fall 2026', NULL),
    ('naa.lamptey', 'MATH121', 'Fall 2025', 66.50),
    ('naa.lamptey', 'ENGL112', 'Fall 2025', 72.50),
    ('naa.lamptey', 'BUSA161A', 'Fall 2025', 73.00),
    ('naa.lamptey', 'CS111', 'Fall 2025', 79.00),
    ('naa.lamptey', 'SOAN111', 'Spring 2026', 74.00),
    ('naa.lamptey', 'MATH122', 'Spring 2026', 77.00),
    ('naa.lamptey', 'ENGL113', 'Spring 2026', 70.50),
    ('naa.lamptey', 'BUSA162', 'Spring 2026', 73.50),
    ('naa.lamptey', 'CS212', 'Spring 2026', 65.50),
    ('naa.lamptey', 'SOAN211', 'Fall 2026', NULL),
    ('naa.lamptey', 'MATH221', 'Fall 2026', NULL),
    ('naa.lamptey', 'BUSA100', 'Fall 2026', NULL),
    ('naa.lamptey', 'CS221', 'Fall 2026', NULL),
    ('naa.lamptey', 'CS213', 'Fall 2026', NULL),
    ('thabo.nkosi', 'MATH141', 'Fall 2025', 77.00),
    ('thabo.nkosi', 'ENGL112', 'Fall 2025', 91.50),
    ('thabo.nkosi', 'BUSA161A', 'Fall 2025', 95.50),
    ('thabo.nkosi', 'CS111', 'Fall 2025', 77.50),
    ('thabo.nkosi', 'SOAN111', 'Spring 2026', 87.50),
    ('thabo.nkosi', 'MATH142', 'Spring 2026', 71.50),
    ('thabo.nkosi', 'ENGL113', 'Spring 2026', 86.50),
    ('thabo.nkosi', 'BUSA162', 'Spring 2026', 93.50),
    ('thabo.nkosi', 'CS212', 'Spring 2026', 93.00),
    ('thabo.nkosi', 'SOAN211', 'Fall 2026', NULL),
    ('thabo.nkosi', 'MATH221', 'Fall 2026', NULL),
    ('thabo.nkosi', 'BUSA100', 'Fall 2026', NULL),
    ('thabo.nkosi', 'CS221', 'Fall 2026', NULL),
    ('thabo.nkosi', 'CS213', 'Fall 2026', NULL),
    ('afia.danso', 'MATH141', 'Fall 2026', NULL),
    ('afia.danso', 'ENGL112', 'Fall 2026', NULL),
    ('afia.danso', 'BUSA161A', 'Fall 2026', NULL),
    ('afia.danso', 'CS111', 'Fall 2026', NULL),
    ('kelechi.obi', 'MATH141', 'Fall 2026', NULL),
    ('kelechi.obi', 'ENGL112', 'Fall 2026', NULL),
    ('kelechi.obi', 'BUSA161A', 'Fall 2026', NULL),
    ('kelechi.obi', 'CS111', 'Fall 2026', NULL),
    ('esi.arthur', 'MATH121', 'Fall 2026', NULL),
    ('esi.arthur', 'ENGL112', 'Fall 2026', NULL),
    ('esi.arthur', 'BUSA161A', 'Fall 2026', NULL),
    ('esi.arthur', 'CS111', 'Fall 2026', NULL),
    ('kofi.boadu', 'CS313', 'Fall 2026', NULL);

INSERT INTO enrollments (student_id, offering_id, status, enrolled_at)
SELECT p.person_id, o.offering_id, 'ENROLLED',
       TIMESTAMP(DATE_SUB(s.start_date, INTERVAL 10 DAY), '09:30:00')
FROM demo_results r
JOIN persons p ON p.username = r.username
JOIN courses c ON c.code = r.course_code
JOIN semesters s ON s.name = r.semester_name
JOIN course_offerings o ON o.course_id = c.course_id AND o.semester_id = s.semester_id
WHERE NOT EXISTS (SELECT 1 FROM enrollments e
                  WHERE e.student_id = p.person_id AND e.offering_id = o.offering_id);

-- The same rows again, now for the grades (a temporary table can be
-- read only once per statement, so it is copied first).
DROP TEMPORARY TABLE IF EXISTS demo_scores;
CREATE TEMPORARY TABLE demo_scores AS
SELECT * FROM demo_results WHERE score IS NOT NULL;

-- Grades are dated 5 days after the semester ends (or today, if that
-- is still in the future, as for Fall 2026).
INSERT INTO grades (enrollment_id, score, entered_by, created_at, updated_at)
SELECT e.enrollment_id, r.score, o.lecturer_id,
       LEAST(TIMESTAMP(DATE_ADD(s.end_date, INTERVAL 5 DAY), '14:00:00'), NOW()),
       LEAST(TIMESTAMP(DATE_ADD(s.end_date, INTERVAL 5 DAY), '14:00:00'), NOW())
FROM demo_scores r
JOIN persons p ON p.username = r.username
JOIN courses c ON c.code = r.course_code
JOIN semesters s ON s.name = r.semester_name
JOIN course_offerings o ON o.course_id = c.course_id AND o.semester_id = s.semester_id
JOIN enrollments e ON e.student_id = p.person_id AND e.offering_id = o.offering_id
WHERE o.lecturer_id IS NOT NULL
  AND NOT EXISTS (SELECT 1 FROM grades g WHERE g.enrollment_id = e.enrollment_id);


-- ---------------------------------------------------------------------
-- Step 9: fees (GHS). Tuition each semester:
--   2022/23 19,000   2023/24 21,000   2024/25 22,500
--   2025/26 24,000   2026/27 25,000 (as in 04_seed.sql)
-- ---------------------------------------------------------------------
DROP TEMPORARY TABLE IF EXISTS demo_charges;
CREATE TEMPORARY TABLE demo_charges (
    username VARCHAR(80), semester_name VARCHAR(40), description VARCHAR(150),
    amount DECIMAL(10,2), charged_on DATE);
INSERT INTO demo_charges VALUES
    ('abena.ampofo', 'Fall 2022', 'Tuition Fall 2022', 19000.00, '2022-07-18'),
    ('abena.ampofo', 'Spring 2023', 'Tuition Spring 2023', 19000.00, '2022-12-12'),
    ('abena.ampofo', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('abena.ampofo', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('abena.ampofo', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('abena.ampofo', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('abena.ampofo', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('abena.ampofo', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('abena.ampofo', 'Spring 2026', 'Graduation fee Class of 2026', 1500.00, '2026-03-02'),
    ('kwabena.oseibonsu', 'Fall 2022', 'Tuition Fall 2022', 19000.00, '2022-07-18'),
    ('kwabena.oseibonsu', 'Spring 2023', 'Tuition Spring 2023', 19000.00, '2022-12-12'),
    ('kwabena.oseibonsu', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('kwabena.oseibonsu', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('kwabena.oseibonsu', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('kwabena.oseibonsu', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('kwabena.oseibonsu', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('kwabena.oseibonsu', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('kwabena.oseibonsu', 'Spring 2026', 'Graduation fee Class of 2026', 1500.00, '2026-03-02'),
    ('chiamaka.eze', 'Fall 2022', 'Tuition Fall 2022', 19000.00, '2022-07-18'),
    ('chiamaka.eze', 'Spring 2023', 'Tuition Spring 2023', 19000.00, '2022-12-12'),
    ('chiamaka.eze', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('chiamaka.eze', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('chiamaka.eze', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('chiamaka.eze', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('chiamaka.eze', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('chiamaka.eze', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('chiamaka.eze', 'Spring 2026', 'Graduation fee Class of 2026', 1500.00, '2026-03-02'),
    ('tendai.moyo', 'Fall 2022', 'Tuition Fall 2022', 19000.00, '2022-07-18'),
    ('tendai.moyo', 'Spring 2023', 'Tuition Spring 2023', 19000.00, '2022-12-12'),
    ('tendai.moyo', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('tendai.moyo', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('tendai.moyo', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('tendai.moyo', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('tendai.moyo', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('tendai.moyo', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('tendai.moyo', 'Spring 2026', 'Graduation fee Class of 2026', 1500.00, '2026-03-02'),
    ('ewurabena.hagan', 'Fall 2022', 'Tuition Fall 2022', 19000.00, '2022-07-18'),
    ('ewurabena.hagan', 'Spring 2023', 'Tuition Spring 2023', 19000.00, '2022-12-12'),
    ('ewurabena.hagan', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('ewurabena.hagan', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('ewurabena.hagan', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('ewurabena.hagan', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('ewurabena.hagan', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('ewurabena.hagan', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('ewurabena.hagan', 'Spring 2026', 'Graduation fee Class of 2026', 1500.00, '2026-03-02'),
    ('kofi.boadu', 'Fall 2022', 'Tuition Fall 2022', 19000.00, '2022-07-18'),
    ('kofi.boadu', 'Spring 2023', 'Tuition Spring 2023', 19000.00, '2022-12-12'),
    ('kofi.boadu', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('kofi.boadu', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('kofi.boadu', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('kofi.boadu', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('kofi.boadu', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('kofi.boadu', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('kofi.boadu', 'Spring 2026', 'Graduation fee Class of 2026', 1500.00, '2026-03-02'),
    ('akosua.nyarko', 'Fall 2022', 'Tuition Fall 2022', 19000.00, '2022-07-18'),
    ('akosua.nyarko', 'Spring 2023', 'Tuition Spring 2023', 19000.00, '2022-12-12'),
    ('akosua.nyarko', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('akosua.nyarko', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('akosua.nyarko', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('akosua.nyarko', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('akosua.nyarko', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('akosua.nyarko', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('akosua.nyarko', 'Spring 2026', 'Graduation fee Class of 2026', 1500.00, '2026-03-02'),
    ('daniel.kwarteng', 'Fall 2022', 'Tuition Fall 2022', 19000.00, '2022-07-18'),
    ('daniel.kwarteng', 'Spring 2023', 'Tuition Spring 2023', 19000.00, '2022-12-12'),
    ('daniel.kwarteng', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('daniel.kwarteng', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('daniel.kwarteng', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('daniel.kwarteng', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('daniel.kwarteng', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('daniel.kwarteng', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('daniel.kwarteng', 'Spring 2026', 'Graduation fee Class of 2026', 1500.00, '2026-03-02'),
    ('amara.okonkwo', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('amara.okonkwo', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('amara.okonkwo', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('amara.okonkwo', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('amara.okonkwo', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('amara.okonkwo', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('amara.okonkwo', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('jeanpaul.habimana', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('jeanpaul.habimana', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('jeanpaul.habimana', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('jeanpaul.habimana', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('jeanpaul.habimana', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('jeanpaul.habimana', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('jeanpaul.habimana', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('selasi.kumah', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('selasi.kumah', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('selasi.kumah', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('selasi.kumah', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('selasi.kumah', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('selasi.kumah', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('selasi.kumah', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('wanjiru.kamau', 'Fall 2023', 'Tuition Fall 2023', 21000.00, '2023-07-17'),
    ('wanjiru.kamau', 'Spring 2024', 'Tuition Spring 2024', 21000.00, '2023-12-11'),
    ('wanjiru.kamau', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('wanjiru.kamau', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('wanjiru.kamau', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('wanjiru.kamau', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('wanjiru.kamau', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('nii.tetteh', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('nii.tetteh', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('nii.tetteh', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('nii.tetteh', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('nii.tetteh', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('adwoa.asante', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('adwoa.asante', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('adwoa.asante', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('adwoa.asante', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('adwoa.asante', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('ibrahim.alhassan', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('ibrahim.alhassan', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('ibrahim.alhassan', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('ibrahim.alhassan', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('ibrahim.alhassan', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('mariam.diallo', 'Fall 2024', 'Tuition Fall 2024', 22500.00, '2024-07-22'),
    ('mariam.diallo', 'Spring 2025', 'Tuition Spring 2025', 22500.00, '2024-12-09'),
    ('mariam.diallo', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('mariam.diallo', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('mariam.diallo', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('elikem.ahadzi', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('elikem.ahadzi', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('elikem.ahadzi', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('naa.lamptey', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('naa.lamptey', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('naa.lamptey', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('thabo.nkosi', 'Fall 2025', 'Tuition Fall 2025', 24000.00, '2025-07-21'),
    ('thabo.nkosi', 'Spring 2026', 'Tuition Spring 2026', 24000.00, '2025-12-08'),
    ('thabo.nkosi', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('afia.danso', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('kelechi.obi', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('esi.arthur', 'Fall 2026', 'Tuition Fall 2026', 25000.00, '2026-07-20'),
    ('kofi.boadu', 'Fall 2026', 'Course retake fee CS313 Fall 2026', 6250.00, '2026-07-20');

INSERT INTO fee_charges (student_id, semester_id, description, amount, created_at, updated_at)
SELECT p.person_id, s.semester_id, d.description, d.amount,
       TIMESTAMP(d.charged_on, '08:00:00'), TIMESTAMP(d.charged_on, '08:00:00')
FROM demo_charges d
JOIN persons p ON p.username = d.username
JOIN semesters s ON s.name = d.semester_name
WHERE NOT EXISTS (SELECT 1 FROM fee_charges fc
                  WHERE fc.student_id = p.person_id AND fc.semester_id = s.semester_id
                    AND fc.description = d.description);

DROP TEMPORARY TABLE IF EXISTS demo_payments;
CREATE TEMPORARY TABLE demo_payments (
    username VARCHAR(80), amount DECIMAL(10,2), paid_on DATE, method VARCHAR(20));
INSERT INTO demo_payments VALUES
    ('abena.ampofo', 19000.00, '2022-08-18', 'CASH'),
    ('abena.ampofo', 19000.00, '2022-12-30', 'MOBILE_MONEY'),
    ('abena.ampofo', 21000.00, '2023-08-08', 'BANK'),
    ('abena.ampofo', 21000.00, '2023-12-31', 'BANK'),
    ('abena.ampofo', 22500.00, '2024-08-09', 'BANK'),
    ('abena.ampofo', 22500.00, '2024-12-27', 'CASH'),
    ('abena.ampofo', 24000.00, '2025-08-17', 'MOBILE_MONEY'),
    ('abena.ampofo', 24000.00, '2025-12-28', 'BANK'),
    ('abena.ampofo', 1500.00, '2026-04-15', 'MOBILE_MONEY'),
    ('kwabena.oseibonsu', 11400.00, '2022-08-03', 'CASH'),
    ('kwabena.oseibonsu', 7600.00, '2022-09-26', 'CASH'),
    ('kwabena.oseibonsu', 19000.00, '2023-01-06', 'CASH'),
    ('kwabena.oseibonsu', 12600.00, '2023-08-13', 'MOBILE_MONEY'),
    ('kwabena.oseibonsu', 8400.00, '2023-10-07', 'CARD'),
    ('kwabena.oseibonsu', 12600.00, '2024-01-01', 'CARD'),
    ('kwabena.oseibonsu', 8400.00, '2024-02-27', 'MOBILE_MONEY'),
    ('kwabena.oseibonsu', 22500.00, '2024-08-12', 'CARD'),
    ('kwabena.oseibonsu', 22500.00, '2025-01-04', 'BANK'),
    ('kwabena.oseibonsu', 24000.00, '2025-08-05', 'BANK'),
    ('kwabena.oseibonsu', 14400.00, '2025-12-31', 'CARD'),
    ('kwabena.oseibonsu', 9600.00, '2026-02-12', 'CASH'),
    ('kwabena.oseibonsu', 1500.00, '2026-04-12', 'MOBILE_MONEY'),
    ('kwabena.oseibonsu', 500.00, '2026-04-28', 'MOBILE_MONEY'),
    ('chiamaka.eze', 11400.00, '2022-08-06', 'MOBILE_MONEY'),
    ('chiamaka.eze', 7600.00, '2022-10-09', 'MOBILE_MONEY'),
    ('chiamaka.eze', 19000.00, '2023-01-08', 'BANK'),
    ('chiamaka.eze', 21000.00, '2023-08-12', 'BANK'),
    ('chiamaka.eze', 21000.00, '2023-12-28', 'MOBILE_MONEY'),
    ('chiamaka.eze', 22500.00, '2024-08-14', 'MOBILE_MONEY'),
    ('chiamaka.eze', 22500.00, '2025-01-07', 'MOBILE_MONEY'),
    ('chiamaka.eze', 24000.00, '2025-08-13', 'BANK'),
    ('chiamaka.eze', 24000.00, '2026-01-06', 'MOBILE_MONEY'),
    ('chiamaka.eze', 1500.00, '2026-04-07', 'BANK'),
    ('tendai.moyo', 19000.00, '2022-08-02', 'BANK'),
    ('tendai.moyo', 11400.00, '2022-12-31', 'MOBILE_MONEY'),
    ('tendai.moyo', 7600.00, '2023-02-27', 'CARD'),
    ('tendai.moyo', 21000.00, '2023-08-16', 'CASH'),
    ('tendai.moyo', 21000.00, '2024-01-01', 'CASH'),
    ('tendai.moyo', 22500.00, '2024-08-09', 'MOBILE_MONEY'),
    ('tendai.moyo', 13500.00, '2024-12-25', 'BANK'),
    ('tendai.moyo', 9000.00, '2025-02-17', 'CASH'),
    ('tendai.moyo', 24000.00, '2025-08-22', 'CASH'),
    ('tendai.moyo', 24000.00, '2025-12-23', 'CARD'),
    ('tendai.moyo', 1500.00, '2026-04-08', 'CASH'),
    ('ewurabena.hagan', 19000.00, '2022-08-15', 'BANK'),
    ('ewurabena.hagan', 19000.00, '2022-12-28', 'BANK'),
    ('ewurabena.hagan', 12600.00, '2023-08-07', 'CASH'),
    ('ewurabena.hagan', 8400.00, '2023-10-06', 'BANK'),
    ('ewurabena.hagan', 21000.00, '2024-01-12', 'MOBILE_MONEY'),
    ('ewurabena.hagan', 22500.00, '2024-08-21', 'MOBILE_MONEY'),
    ('ewurabena.hagan', 13500.00, '2025-01-07', 'CASH'),
    ('ewurabena.hagan', 9000.00, '2025-02-18', 'BANK'),
    ('ewurabena.hagan', 24000.00, '2025-08-13', 'MOBILE_MONEY'),
    ('ewurabena.hagan', 21750.00, '2026-01-08', 'MOBILE_MONEY'),
    ('kofi.boadu', 19000.00, '2022-08-07', 'CARD'),
    ('kofi.boadu', 19000.00, '2023-01-10', 'CASH'),
    ('kofi.boadu', 12600.00, '2023-08-05', 'BANK'),
    ('kofi.boadu', 8400.00, '2023-09-30', 'BANK'),
    ('kofi.boadu', 21000.00, '2024-01-10', 'CASH'),
    ('kofi.boadu', 22500.00, '2024-08-15', 'BANK'),
    ('kofi.boadu', 22500.00, '2024-12-24', 'CARD'),
    ('kofi.boadu', 24000.00, '2025-08-19', 'BANK'),
    ('kofi.boadu', 14400.00, '2025-12-29', 'BANK'),
    ('kofi.boadu', 9600.00, '2026-02-26', 'MOBILE_MONEY'),
    ('kofi.boadu', 1500.00, '2026-04-03', 'BANK'),
    ('kofi.boadu', 6250.00, '2026-08-14', 'MOBILE_MONEY'),
    ('akosua.nyarko', 19000.00, '2022-08-14', 'BANK'),
    ('akosua.nyarko', 19000.00, '2023-01-13', 'MOBILE_MONEY'),
    ('akosua.nyarko', 12600.00, '2023-08-04', 'BANK'),
    ('akosua.nyarko', 8400.00, '2023-09-22', 'BANK'),
    ('akosua.nyarko', 12600.00, '2023-12-29', 'MOBILE_MONEY'),
    ('akosua.nyarko', 8400.00, '2024-02-26', 'MOBILE_MONEY'),
    ('akosua.nyarko', 13500.00, '2024-08-12', 'MOBILE_MONEY'),
    ('akosua.nyarko', 9000.00, '2024-10-13', 'MOBILE_MONEY'),
    ('akosua.nyarko', 22500.00, '2024-12-27', 'BANK'),
    ('akosua.nyarko', 14400.00, '2025-08-19', 'MOBILE_MONEY'),
    ('akosua.nyarko', 9600.00, '2025-10-14', 'MOBILE_MONEY'),
    ('akosua.nyarko', 24000.00, '2025-12-25', 'MOBILE_MONEY'),
    ('akosua.nyarko', 1500.00, '2026-03-27', 'BANK'),
    ('daniel.kwarteng', 19000.00, '2022-08-10', 'MOBILE_MONEY'),
    ('daniel.kwarteng', 19000.00, '2023-01-01', 'CASH'),
    ('daniel.kwarteng', 21000.00, '2023-08-16', 'BANK'),
    ('daniel.kwarteng', 12600.00, '2024-01-04', 'BANK'),
    ('daniel.kwarteng', 8400.00, '2024-02-23', 'BANK'),
    ('daniel.kwarteng', 22500.00, '2024-08-20', 'BANK'),
    ('daniel.kwarteng', 22500.00, '2025-01-10', 'BANK'),
    ('daniel.kwarteng', 14400.00, '2025-08-14', 'BANK'),
    ('daniel.kwarteng', 9600.00, '2025-09-24', 'MOBILE_MONEY'),
    ('daniel.kwarteng', 24000.00, '2025-12-24', 'MOBILE_MONEY'),
    ('daniel.kwarteng', 1500.00, '2026-03-29', 'MOBILE_MONEY'),
    ('amara.okonkwo', 21000.00, '2023-08-03', 'BANK'),
    ('amara.okonkwo', 12600.00, '2023-12-29', 'CARD'),
    ('amara.okonkwo', 8400.00, '2024-02-24', 'MOBILE_MONEY'),
    ('amara.okonkwo', 22500.00, '2024-08-16', 'CASH'),
    ('amara.okonkwo', 13500.00, '2024-12-29', 'MOBILE_MONEY'),
    ('amara.okonkwo', 9000.00, '2025-02-27', 'BANK'),
    ('amara.okonkwo', 24000.00, '2025-08-11', 'BANK'),
    ('amara.okonkwo', 14400.00, '2025-12-28', 'BANK'),
    ('amara.okonkwo', 9600.00, '2026-02-18', 'CARD'),
    ('amara.okonkwo', 25000.00, '2026-08-15', 'MOBILE_MONEY'),
    ('jeanpaul.habimana', 12600.00, '2023-08-11', 'CARD'),
    ('jeanpaul.habimana', 8400.00, '2023-09-24', 'CASH'),
    ('jeanpaul.habimana', 21000.00, '2024-01-02', 'CASH'),
    ('jeanpaul.habimana', 13500.00, '2024-08-17', 'CASH'),
    ('jeanpaul.habimana', 9000.00, '2024-10-14', 'CASH'),
    ('jeanpaul.habimana', 22500.00, '2024-12-29', 'CARD'),
    ('jeanpaul.habimana', 24000.00, '2025-08-22', 'BANK'),
    ('jeanpaul.habimana', 14400.00, '2025-12-30', 'BANK'),
    ('jeanpaul.habimana', 9600.00, '2026-02-12', 'BANK'),
    ('jeanpaul.habimana', 15000.00, '2026-08-16', 'BANK'),
    ('selasi.kumah', 21000.00, '2023-08-05', 'CARD'),
    ('selasi.kumah', 12600.00, '2023-12-31', 'CARD'),
    ('selasi.kumah', 8400.00, '2024-03-02', 'CASH'),
    ('selasi.kumah', 22500.00, '2024-08-15', 'MOBILE_MONEY'),
    ('selasi.kumah', 13500.00, '2024-12-26', 'CASH'),
    ('selasi.kumah', 9000.00, '2025-02-19', 'MOBILE_MONEY'),
    ('selasi.kumah', 24000.00, '2025-08-19', 'CARD'),
    ('selasi.kumah', 24000.00, '2025-12-31', 'CASH'),
    ('wanjiru.kamau', 12600.00, '2023-08-14', 'CASH'),
    ('wanjiru.kamau', 8400.00, '2023-09-22', 'CASH'),
    ('wanjiru.kamau', 21000.00, '2024-01-10', 'MOBILE_MONEY'),
    ('wanjiru.kamau', 22500.00, '2024-08-14', 'MOBILE_MONEY'),
    ('wanjiru.kamau', 22500.00, '2024-12-31', 'MOBILE_MONEY'),
    ('wanjiru.kamau', 24000.00, '2025-08-14', 'MOBILE_MONEY'),
    ('wanjiru.kamau', 14400.00, '2026-01-03', 'BANK'),
    ('wanjiru.kamau', 9600.00, '2026-02-22', 'MOBILE_MONEY'),
    ('wanjiru.kamau', 25000.00, '2026-08-10', 'MOBILE_MONEY'),
    ('nii.tetteh', 13500.00, '2024-08-10', 'BANK'),
    ('nii.tetteh', 9000.00, '2024-10-03', 'BANK'),
    ('nii.tetteh', 22500.00, '2024-12-31', 'BANK'),
    ('nii.tetteh', 14400.00, '2025-08-06', 'MOBILE_MONEY'),
    ('nii.tetteh', 9600.00, '2025-10-04', 'CARD'),
    ('nii.tetteh', 24000.00, '2026-01-03', 'BANK'),
    ('nii.tetteh', 15000.00, '2026-08-15', 'CARD'),
    ('nii.tetteh', 10000.00, '2026-10-11', 'BANK'),
    ('adwoa.asante', 13500.00, '2024-08-10', 'MOBILE_MONEY'),
    ('adwoa.asante', 9000.00, '2024-10-12', 'CASH'),
    ('adwoa.asante', 22500.00, '2025-01-02', 'MOBILE_MONEY'),
    ('adwoa.asante', 24000.00, '2025-08-13', 'CARD'),
    ('adwoa.asante', 24000.00, '2025-12-24', 'BANK'),
    ('adwoa.asante', 20000.00, '2026-08-09', 'BANK'),
    ('ibrahim.alhassan', 22500.00, '2024-08-15', 'CASH'),
    ('ibrahim.alhassan', 22500.00, '2025-01-05', 'CASH'),
    ('ibrahim.alhassan', 24000.00, '2025-08-13', 'BANK'),
    ('ibrahim.alhassan', 14400.00, '2025-12-28', 'BANK'),
    ('ibrahim.alhassan', 9600.00, '2026-02-27', 'CASH'),
    ('ibrahim.alhassan', 25000.00, '2026-08-09', 'CARD'),
    ('mariam.diallo', 22500.00, '2024-08-23', 'BANK'),
    ('mariam.diallo', 22500.00, '2025-01-02', 'CASH'),
    ('mariam.diallo', 24000.00, '2025-08-12', 'MOBILE_MONEY'),
    ('mariam.diallo', 24000.00, '2025-12-29', 'CASH'),
    ('mariam.diallo', 25000.00, '2026-08-18', 'BANK'),
    ('elikem.ahadzi', 24000.00, '2025-08-20', 'MOBILE_MONEY'),
    ('elikem.ahadzi', 14400.00, '2026-01-01', 'CASH'),
    ('elikem.ahadzi', 9600.00, '2026-02-26', 'BANK'),
    ('elikem.ahadzi', 25000.00, '2026-08-17', 'BANK'),
    ('naa.lamptey', 14400.00, '2025-08-18', 'CASH'),
    ('naa.lamptey', 9600.00, '2025-09-27', 'CARD'),
    ('naa.lamptey', 24000.00, '2026-01-09', 'MOBILE_MONEY'),
    ('naa.lamptey', 12500.00, '2026-08-12', 'BANK'),
    ('thabo.nkosi', 24000.00, '2025-08-22', 'MOBILE_MONEY'),
    ('thabo.nkosi', 14400.00, '2025-12-28', 'MOBILE_MONEY'),
    ('thabo.nkosi', 9600.00, '2026-02-11', 'BANK'),
    ('thabo.nkosi', 25000.00, '2026-08-17', 'BANK'),
    ('afia.danso', 25000.00, '2026-08-05', 'CARD'),
    ('kelechi.obi', 12500.00, '2026-08-14', 'MOBILE_MONEY'),
    ('esi.arthur', 25000.00, '2026-08-16', 'MOBILE_MONEY');

INSERT INTO payments (student_id, amount, paid_on, method, recorded_by, created_at, updated_at)
SELECT p.person_id, d.amount, d.paid_on, d.method, a.person_id,
       TIMESTAMP(d.paid_on, '11:00:00'), TIMESTAMP(d.paid_on, '11:00:00')
FROM demo_payments d
JOIN persons p ON p.username = d.username
JOIN persons ap ON ap.username = 'comfort.asamoah'
JOIN admin_staff a ON a.person_id = ap.person_id
WHERE NOT EXISTS (SELECT 1 FROM payments x
                  WHERE x.student_id = p.person_id AND x.amount = d.amount
                    AND x.paid_on = d.paid_on);


-- ---------------------------------------------------------------------
-- Clean up
-- ---------------------------------------------------------------------
DROP TEMPORARY TABLE IF EXISTS demo_courses, demo_faculty, demo_students,
    demo_offerings, demo_results, demo_scores, demo_charges, demo_payments;
SET SQL_SAFE_UPDATES = 1;


-- ---------------------------------------------------------------------
-- Checks: compare with the expected results
-- ---------------------------------------------------------------------
-- 1. Graduating list: 6 rows. Abena Ampofo Summa Cum Laude, Kwabena
--    Osei-Bonsu Magna, Chiamaka Eze and Akosua Nyarko Cum Laude,
--    Tendai Moyo and Daniel Kwarteng Bachelor (no honours).
SELECT index_number, first_name, last_name, programme_code, credits_earned, gpa,
       degree_class, balance
FROM v_graduating_list
ORDER BY gpa DESC;

-- 2. Demo students: CGPA, units and balance
SELECT p.username, s.index_number, g.gpa, g.credits_earned, b.balance
FROM persons p
JOIN students s ON s.person_id = p.person_id
LEFT JOIN v_student_gpa g ON g.student_id = p.person_id
JOIN v_fee_balance b ON b.student_id = p.person_id
WHERE p.username IN ('abena.ampofo', 'kwabena.oseibonsu', 'chiamaka.eze', 'tendai.moyo', 'ewurabena.hagan', 'kofi.boadu', 'akosua.nyarko', 'daniel.kwarteng', 'amara.okonkwo', 'jeanpaul.habimana', 'selasi.kumah', 'wanjiru.kamau', 'nii.tetteh', 'adwoa.asante', 'ibrahim.alhassan', 'mariam.diallo', 'elikem.ahadzi', 'naa.lamptey', 'thabo.nkosi', 'afia.danso', 'kelechi.obi', 'esi.arthur')
ORDER BY s.admission_year, p.last_name;

-- 3. Fall 2026 classes with their lecturer and how many are graded
SELECT c.code, CONCAT(lp.first_name, ' ', lp.last_name) AS lecturer,
       COUNT(e.enrollment_id) AS students, COUNT(g.grade_id) AS graded
FROM course_offerings o
JOIN courses c ON c.course_id = o.course_id
JOIN semesters s ON s.semester_id = o.semester_id AND s.name = 'Fall 2026'
LEFT JOIN persons lp ON lp.person_id = o.lecturer_id
LEFT JOIN enrollments e ON e.offering_id = o.offering_id AND e.status = 'ENROLLED'
LEFT JOIN grades g ON g.enrollment_id = e.enrollment_id
GROUP BY c.code, lecturer
HAVING students > 0
ORDER BY c.code;
