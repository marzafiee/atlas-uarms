-- =====================================================================
-- 08_reset_demo.sql
-- ---------------------------------------------------------------------
-- Run after: 06_demo_data.sql (run it as root in Workbench).
-- Undoes the two demo moments, so you can practise the demo and then
-- put the data back the way 06 left it:
--   1. Removes the payments recorded in the app for Ewurabena Hagan,
--      so she owes GHS 3,750 again and leaves the graduating list.
--   2. Removes Kofi Boadu's CS313 grade for Fall 2026, so he is back
--      to 34.0 units and leaves the graduating list.
-- Nothing else is changed. audit_log keeps its rows (they can never be
-- changed), so the practice run stays on record.
-- Safe to run more than once.
-- =====================================================================

USE uarms;

-- Workbench "safe updates" blocks these DELETEs; off for this run only.
SET SQL_SAFE_UPDATES = 0;

-- 1. Ewurabena Hagan: 06 dated all her payments before she finished in
--    May 2026. A payment saved in the app gets today's date and time in
--    created_at, so anything created from 1 September 2026 came from
--    the app.
DELETE FROM payments
WHERE student_id = (SELECT person_id FROM persons
                    WHERE username = 'ewurabena.hagan')
  AND created_at >= '2026-09-01';

-- 2. Kofi Boadu: his CS313 grade for Fall 2026 (06 never gives him one).
DELETE FROM grades
WHERE enrollment_id IN (
    SELECT e.enrollment_id
    FROM enrollments e
    JOIN persons p ON p.person_id = e.student_id
    JOIN course_offerings o ON o.offering_id = e.offering_id
    JOIN courses c ON c.course_id = o.course_id
    JOIN semesters s ON s.semester_id = o.semester_id
    WHERE p.username = 'kofi.boadu'
      AND c.code = 'CS313'
      AND s.name = 'Fall 2026');

SET SQL_SAFE_UPDATES = 1;


-- ---------------------------------------------------------------------
-- Checks: compare with the expected results
-- ---------------------------------------------------------------------
-- 1. Graduating list: 6 rows again (the same 6 as after 06).
SELECT index_number, first_name, last_name, credits_earned, gpa, degree_class
FROM v_graduating_list
ORDER BY gpa DESC;

-- 2. Ewurabena Hagan owes 3750.00 and Kofi Boadu has 34.0 units.
SELECT p.username, g.credits_earned, g.gpa, b.balance
FROM persons p
LEFT JOIN v_student_gpa g ON g.student_id = p.person_id
JOIN v_fee_balance b ON b.student_id = p.person_id
WHERE p.username IN ('ewurabena.hagan', 'kofi.boadu')
ORDER BY p.username;
