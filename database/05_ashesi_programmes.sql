-- =====================================================================
-- 05_ashesi_programmes.sql                             Owner: Inez
-- ---------------------------------------------------------------------
-- Run after: 04_seed.sql
-- Adds Ashesi's real departments and undergraduate programmes.
--
-- Source: Ashesi Academic Catalog 2025-2026 (sections 1.4 and 1.7) and
-- ashesi.edu.gh/academics (department and programme names).
--
-- Units needed to graduate are for the standard maths track. Students
-- on the Pre-Calculus or Calculus 1 and 2 track need 1 unit more.
--
-- Safe to run more than once. Rows are matched by their code:
--   new code      -> the row is added
--   existing code -> the row is updated to the values below
-- So it also works on a database that already has data in it.
--
-- Graduate degrees (MSc, MPhil, MAS, MBA) are left out on purpose:
-- they do not use Ashesi units, and our graduation and honours rules
-- are for the bachelor's degree.
-- =====================================================================

USE uarms;


-- ---------------------------------------------------------------------
-- Step 1: departments
-- (Executive Education is left out: it has no degree programmes.)
-- ---------------------------------------------------------------------
INSERT INTO departments (code, name) VALUES
    ('CSIS', 'Computer Science and Information Systems'),
    ('BA',   'Business Administration'),
    ('ECON', 'Economics'),
    ('ENG',  'Engineering'),
    ('HSS',  'Humanities and Social Sciences'),
    ('LAW',  'Law')
AS new
ON DUPLICATE KEY UPDATE name = new.name;


-- ---------------------------------------------------------------------
-- Step 2: look up each department's id once, so the programmes below
-- stay easy to read
-- ---------------------------------------------------------------------
SET @csis = (SELECT department_id FROM departments WHERE code = 'CSIS');
SET @ba   = (SELECT department_id FROM departments WHERE code = 'BA');
SET @econ = (SELECT department_id FROM departments WHERE code = 'ECON');
SET @eng  = (SELECT department_id FROM departments WHERE code = 'ENG');
SET @law  = (SELECT department_id FROM departments WHERE code = 'LAW');


-- ---------------------------------------------------------------------
-- Step 3: programmes
-- Columns: code, name, department, years, units needed to graduate
-- BSC-CS is already in 04_seed.sql with 33.5 units. The catalog says
-- Computer Science needs 35, so this updates it to 35.0.
-- LLB: the catalog gives 143 credit hours. 143 / 4 = 35.75 units,
-- rounded up to 36.0 because the column keeps one decimal place.
-- ---------------------------------------------------------------------
INSERT INTO programmes (code, name, department_id, duration_years, credits_required) VALUES
    ('BSC-CS',    'BSc Computer Science',                       @csis, 4, 35.0),
    ('BSC-MIS',   'BSc Management Information Systems',         @csis, 4, 34.5),
    ('BSC-BA',    'BSc Business Administration',                @ba,   4, 33.5),
    ('BSC-ECON',  'BSc Economics',                              @econ, 4, 34.5),
    ('BSC-CE',    'BSc Computer Engineering',                   @eng,  4, 36.0),
    ('BSC-EEE',   'BSc Electrical and Electronic Engineering',  @eng,  4, 37.0),
    ('BSC-ME',    'BSc Mechanical Engineering',                 @eng,  4, 37.0),
    ('BSC-MTE',   'BSc Mechatronic Engineering',                @eng,  4, 38.0),
    ('BSC-BIOE',  'BSc Biological Engineering',                 @eng,  4, 39.0),
    ('LLB-LPP',   'LLB Law with Public Policy',                 @law,  4, 36.0)
AS new
ON DUPLICATE KEY UPDATE
    name             = new.name,
    department_id    = new.department_id,
    duration_years   = new.duration_years,
    credits_required = new.credits_required;


-- ---------------------------------------------------------------------
-- Check: you should see 6 departments and the 10 programmes above
-- (plus any you added yourself in the app)
-- ---------------------------------------------------------------------
SELECT code, name FROM departments ORDER BY code;

SELECT p.code, p.name, d.code AS department, p.duration_years, p.credits_required
FROM programmes AS p
JOIN departments AS d ON d.department_id = p.department_id
ORDER BY d.code, p.code;
