# Use cases

Draft use case diagram for Atlas UARMS. The final UML version is drawn in draw.io for the report.

## Actors

| Actor | Who |
| --- | --- |
| Admin | Registry staff. Manages people, academic structure, fees and official outputs. |
| Faculty | Lecturers. Work only with their own course offerings. |
| Student | Views their own records and registers for courses. |

All three are a kind of **User**, so they share the User use cases.

## Diagram

```mermaid
flowchart LR
    User(["👤 User"])
    Admin(["👤 Admin"])
    Faculty(["👤 Faculty"])
    Student(["👤 Student"])

    Admin -. is a .-> User
    Faculty -. is a .-> User
    Student -. is a .-> User

    subgraph People["people (Inez)"]
        UC1(["Log in"])
        UC2(["Log out"])
        UC3(["Change password"])
        UC4(["View my profile"])
        UC5(["Edit my contact details"])
        UC6(["Manage students"])
        UC7(["Manage faculty"])
        UC8(["Manage admin staff"])
        UC9(["Unlock account"])
        UC10(["Reset password"])
        UC11(["View audit log"])
    end

    subgraph Academics["academics (Member 2)"]
        UC12(["Manage departments and programmes"])
        UC13(["Manage courses"])
        UC14(["Manage semesters and offerings"])
        UC15(["Assign lecturer to offering"])
        UC16(["Register for courses"])
        UC17(["Drop a course"])
        UC18(["Add or drop a student's registration"])
        UC19(["View my offerings and class lists"])
    end

    subgraph Records["records (Member 3)"]
        UC20(["Enter and edit grades"])
        UC21(["View my grades and GPA"])
        UC22(["Record fee charges and payments"])
        UC23(["View my fee balance"])
        UC24(["View or print transcript"])
        UC25(["Generate graduating list"])
    end

    User --> UC1
    User --> UC2
    User --> UC3
    User --> UC4
    User --> UC5

    Admin --> UC6
    Admin --> UC7
    Admin --> UC8
    Admin --> UC9
    Admin --> UC10
    Admin --> UC11
    Admin --> UC12
    Admin --> UC13
    Admin --> UC14
    Admin --> UC15
    Admin --> UC18
    Admin --> UC22
    Admin --> UC24
    Admin --> UC25

    Faculty --> UC19
    Faculty --> UC20

    Student --> UC16
    Student --> UC17
    Student --> UC21
    Student --> UC23
    Student --> UC24
```

## Rules behind the diagram

- Every use case except **Log in** requires the user to be logged in.
- **Manage** means create, view, edit and deactivate (soft delete). Hard delete only when nothing links to the record.
- **Edit my contact details** covers phone, address and personal email only. Admin edits everything else.
- **Faculty** see and grade only students in their own course offerings.
- **Students** see only their own records. **View or print transcript** is their own transcript; Admin can view any student's.
- **Fees:** Admin records charges and payments; students view their balance.
- **Graduating list:** Admin only.
- **Unlock account:** accounts also unlock by themselves 15 minutes after 5 failed logins.
