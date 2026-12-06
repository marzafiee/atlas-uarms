-- Atlas UARMS database, part 0. Run the files 00 to 04 in order.
-- Team rules, naming and the full overview: atlas_uarms_schema.sql
-- (that file is these five files joined, with a long header).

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
