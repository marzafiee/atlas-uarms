# ERD: people module

Draft database diagram for the people module (Inez). The other modules link to it through `students.person_id` and `faculty.person_id`.

## Diagram

```mermaid
erDiagram
    persons ||--o| students : "is a"
    persons ||--o| faculty : "is a"
    persons ||--o| admin_staff : "is a"
    persons ||--|| user_accounts : "logs in with"
    user_accounts |o--o{ audit_log : "performs"

    persons {
        INT person_id PK
        ENUM person_type "STUDENT, FACULTY, ADMIN"
        VARCHAR first_name
        VARCHAR middle_name "optional"
        VARCHAR last_name
        VARCHAR preferred_name
        VARCHAR username UK "first.last, admin can change"
        VARCHAR school_email UK "generated: username + @ashesi.edu.gh"
        VARCHAR phone
        BOOLEAN is_active
        DATETIME created_at
        DATETIME updated_at
    }

    students {
        INT person_id PK, FK
        CHAR index_number UK "e.g. 47152026"
        DATE date_of_birth
        ENUM gender
        VARCHAR nationality
        VARCHAR address
        VARCHAR personal_email
        VARCHAR guardian_name
        VARCHAR guardian_phone
        VARCHAR previous_school
        VARCHAR entry_qualification
        INT programme_id FK "programmes (Suzie), optional at first"
        YEAR admission_year
        ENUM status "ACTIVE, SUSPENDED, WITHDRAWN, GRADUATED"
        DATETIME created_at
        DATETIME updated_at
    }

    faculty {
        INT person_id PK, FK
        CHAR staff_number UK "e.g. FAC0001"
        VARCHAR title "Dr., Prof., Mr., Ms."
        VARCHAR academic_rank "Lecturer, Senior Lecturer..."
        INT department_id FK "departments (Suzie), optional at first"
        VARCHAR specialization
        VARCHAR office
        DATETIME created_at
        DATETIME updated_at
    }

    admin_staff {
        INT person_id PK, FK
        CHAR staff_number UK "e.g. ADM0001"
        VARCHAR job_title
        VARCHAR unit
        DATE hire_date
        VARCHAR office
        DATETIME created_at
        DATETIME updated_at
    }

    user_accounts {
        INT account_id PK
        INT person_id FK, UK
        ENUM role "ADMIN, FACULTY, STUDENT"
        VARCHAR password_hash "Argon2id string"
        BOOLEAN must_change_password
        INT failed_attempts
        DATETIME locked_until "NULL when not locked"
        DATETIME last_login_at
        BOOLEAN is_active
        DATETIME created_at
        DATETIME updated_at
    }

    audit_log {
        BIGINT log_id PK
        INT account_id FK "NULL for unknown usernames"
        VARCHAR action "LOGIN_OK, LOGIN_FAIL, LOCKOUT, CREATE, UPDATE, DELETE"
        VARCHAR entity_type "e.g. student"
        INT entity_id
        VARCHAR details
        DATETIME created_at
    }

    id_counters {
        VARCHAR counter_name PK "STUDENT, FAC, ADM"
        INT next_value
        DATETIME created_at
        DATETIME updated_at
    }
```

## How it connects to the other modules

| Other table (owner) | Links to |
| --- | --- |
| programmes (Suzie) | `students.programme_id` points to it |
| departments (Suzie) | `faculty.department_id` points to it |
| course_offerings (Suzie) | its lecturer column points to `faculty.person_id` |
| enrollments (Suzie) | its student column points to `students.person_id` |
| grades, fees, payments (Favour) | their student column points to `students.person_id` |

## Notes

- **Class-table inheritance:** a person has one row in `persons` and one row in exactly one of `students`, `faculty` or `admin_staff`, with the same `person_id`. Both rows are saved in one transaction.
- **Login:** users log in with `persons.username` (`first.last`, from preferred name + last name, lowercase, number added if taken; only an admin can change it). `persons.school_email` is a MySQL generated column, `CONCAT(username, '@ashesi.edu.gh')`, so it can never be out of sync. `persons` holds identity; `user_accounts` holds only security data.
- **Role check:** a trigger makes sure `user_accounts.role` matches `persons.person_type`.
- **Lockout:** 5 wrong passwords set `locked_until` to now + 15 minutes. A successful login resets `failed_attempts` to 0.
- **Numbers:** `id_counters` gives the next index or staff number, updated inside the same transaction as the save.
- **audit_log** has no `updated_at` on purpose: log rows are never edited.
- **academic_rank**, not `rank`: `RANK` is a reserved word in MySQL 8.
- **Soft delete:** `is_active` on `persons` and `user_accounts`; student leaving is shown by `students.status`.
