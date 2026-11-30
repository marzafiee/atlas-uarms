# Atlas UARMS

University Academic Record Management System for CS313 Intermediate Computer Programming.

Atlas UARMS keeps student, staff and academic records in one place: people, programmes, courses, registration, grades, fees, transcripts and the graduating list. It is written in Visual C++ with a MySQL database.

> Status: in development. Setup and architecture are in place; modules are being built.

## Features

- Secure login with three roles: Admin, Faculty and Student
- Argon2id password hashing, account lockout and an audit log
- Student, faculty and admin staff records with generated index and staff numbers
- Programmes, courses and course registration
- Grades, GPA, fees, transcripts and the graduating list
- Console interface first, then a Windows Forms interface

## Quick start

See [SETUP.md](SETUP.md) to install the tools and build the project.

## Architecture

```mermaid
graph TD
    Cli[UARMSCli: console menus] --> Data
    App[UARMSApp: Windows Forms] --> Data
    Tests[UARMSTests: tests] --> Data
    Cli --> Core
    App --> Core
    Tests --> Core
    Data[UARMSData: MySQL repositories, password hashing, AppServices] --> Core[UARMSCore: classes, rules, services, interfaces]
    Data --> DB[(MySQL 8.4)]
```

UARMSCore holds the classes and rules and never talks to MySQL directly. It defines interfaces (for example `IStudentRepository`), and UARMSData implements them. The console and Windows Forms apps both start from one front door, `AppServices`.

## Project structure

```
src/UARMS/
  UARMS.slnx
  UARMSCore/   common/  people/  academics/  records/
  UARMSData/   db/      people/  academics/  records/
  UARMSCli/
  UARMSApp/
  UARMSTests/
```

## Tech stack

Visual C++ (C++17), C++/CLI Windows Forms (.NET Framework 4.8), MySQL 8.4, MySQL Connector/C++ 26.10, libsodium (via vcpkg).

## Team

| Member | Area |
| --- | --- |
| Inez Agbenu | Users, login, security, architecture, integration |
| Member 2 | Academic structure and registration |
| Favour Amourzang Fri Fon | Grades, fees, transcripts, graduating list |

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).
