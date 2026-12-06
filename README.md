<div align="center">

# Atlas UARMS

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![C++/CLI Windows Forms](https://img.shields.io/badge/UI-C%2B%2B%2FCLI%20Windows%20Forms-512BD4)
![.NET Framework 4.8](https://img.shields.io/badge/.NET%20Framework-4.8-512BD4)
![MySQL 8.4](https://img.shields.io/badge/MySQL-8.4-4479A1?logo=mysql&logoColor=white)
![Visual Studio 2022 or 2026](https://img.shields.io/badge/Visual%20Studio-2022%20%7C%202026-5C2D91)
![Windows x64](https://img.shields.io/badge/platform-Windows%20x64-0078D6)
![193 tests passing](https://img.shields.io/badge/tests-193%20passing-brightgreen)

**A complete academic records system for universities**, built in C++ for Windows with a MySQL database.

Atlas UARMS (University Academic Records Management System) keeps a registry's records in one place: students, lecturers and admin staff, departments, programmes, courses and semesters, course registration, grades, transcripts, fees and the graduating list. It comes with a Windows Forms app, a console app and a fully scripted database.

</div>

## Table of contents

- [Features](#features)
- [Requirements](#requirements)
- [Getting started](#getting-started)
- [Database scripts](#database-scripts)
- [Architecture](#architecture)
- [Project structure](#project-structure)
- [Documentation](#documentation)
- [Troubleshooting](#troubleshooting)
- [Contributors](#contributors)
- [Acknowledgements](#acknowledgements)

## Features

- **Three roles:** Admin, Faculty and Student, each with its own dashboard and permissions.
- **Secure login:** Argon2id password hashing with libsodium, temporary passwords that must be changed at first sign in, account lockout and an audit log.
- **People:** student, lecturer and admin staff records, with index numbers and staff numbers generated automatically.
- **Academics:** departments, programmes, courses, semesters and course offerings, each class with a lecturer and a capacity.
- **Registration:** students register for and drop courses in the current semester, and the system checks the rules.
- **Records:** grades on Ashesi's grade scale, unit weighted GPA and CGPA, transcripts, fees, payments, statements and the graduating list with degree classes.
- **Nothing with history is deleted:** records are switched off instead. The database also enforces its own rules with foreign keys, CHECK and UNIQUE constraints and triggers.
- **Windows app extras:** Quick jump (Ctrl+K) to any screen, light, dark or Match Windows appearance, and Copy as text for transcripts.
- **Console app** that uses the same core and database, and **193 automated tests**.

## Requirements

| Tool | Version | Notes |
| --- | --- | --- |
| Windows | 10 or 11, 64-bit | |
| Visual Studio | 2026, or 2022 with the latest update | Community edition is fine. See step 1 for the components. |
| MySQL Server and MySQL Workbench | 8.4 | |
| MySQL Connector/C++ | 26.10.0, Windows x64 ZIP | Unzipped to `C:\libs\mysql-connector-cpp` (step 2) |
| libsodium | 1.0.22 | Installed automatically by vcpkg on the first build (step 3) |

## Getting started

[SETUP.md](SETUP.md) has the same steps as a tick-box checklist.

### 1. Install Visual Studio

**Visual Studio 2026:** in the installer, choose the workload **Desktop development with C++**. Then on the **Individual components** tab, tick:

- C++/CLI support (Latest MSVC)
- .NET Framework 4.8 targeting pack
- vcpkg package manager

**Visual Studio 2022:** the project builds on 2022 too, with a few extra steps.

- Open **Visual Studio Installer** > **Update** first. Older versions of 2022 cannot open `.slnx` files.
- **Modify** > **Individual components** and tick:
  - C++/CLI support for v143 build tools (Latest)
  - .NET Framework 4.8 targeting pack
  - vcpkg package manager
- If Visual Studio will not open `UARMS.slnx`: **Tools** > **Options** > **Environment** > **Preview Features** > tick **Use Solution File Persistence Model**, then restart Visual Studio.
- If Visual Studio asks to **Retarget** or **Upgrade** the projects, choose **Cancel** or **No Upgrade**. The projects use the default toolset, so they build on both versions as they are.

### 2. Install MySQL Connector/C++

1. Download **MySQL Connector/C++ 26.10.0**, Windows x64 **ZIP Archive** (not the MSI).
2. Extract it and rename the folder so that these two folders exist:

```
C:\libs\mysql-connector-cpp\include
C:\libs\mysql-connector-cpp\lib64
```

> [!WARNING]
> Windows often extracts into a double folder, like
> `C:\libs\mysql-connector-c++-26.10.0-winx64\mysql-connector-c++-26.10.0-winx64\`.
> Move the **inner** folder, so that `include` and `lib64` sit directly inside `C:\libs\mysql-connector-cpp`.
> If they do not, the build fails with `cannot open include file 'mysql_driver.h'`.

### 3. Turn on vcpkg (once per computer)

In Visual Studio, open **Tools** > **Command Line** > **Developer PowerShell** and run:

```
vcpkg integrate install
```

You do not install libsodium yourself. `src/UARMS/vcpkg.json` lists it, so vcpkg downloads and builds it during the first build.

### 4. Build the database

1. Open MySQL Workbench and connect as root.
2. Open `database/00_reset.sql`. It creates the app's MySQL account, `uarms_app`, with the password `CHANGE_ME`. You can replace `CHANGE_ME` (it appears twice) with your own password.
3. Run each script in order with the lightning bolt icon: `00_reset.sql` to `04_seed.sql`. For the demo data, also run `05_ashesi_programmes.sql` and `06_demo_data.sql`. See [Database scripts](#database-scripts).

Or restore the backup instead: run `00_reset.sql`, then **Server** > **Data Import** > **Import from Self-Contained File**, choose `database/backup/uarms_backup.sql`, set the default target schema to `uarms` and select **Start Import**.

### 5. Connect the app to the database

Copy `src/UARMS/db.example.ini` to `src/UARMS/db.ini` (the same folder) and set `password=` to the `uarms_app` password from step 4:

```ini
host=127.0.0.1
port=3306
user=uarms_app
password=CHANGE_ME
schema=uarms
```

`db.ini` is in `.gitignore`, so your password never goes to GitHub.

### 6. Build and run

1. Open `src/UARMS/UARMS.slnx`.
2. In the toolbar, choose **Release** and **x64**. Always build in Release x64.
3. Right-click **UARMSApp** > **Set as Startup Project**.
4. **Build** > **Build Solution**. The first build takes a few minutes because vcpkg downloads libsodium.
5. Press **Ctrl+F5**.

On the very first run there are no accounts, so the app opens **First-time setup**. Create the first admin with a password of your choice (there is no default password). To try the other roles, open **Accounts**, find a person and select **Create login**. The app shows a temporary password, which the person changes at their first sign in.

| Startup project | What it runs |
| --- | --- |
| `UARMSApp` | The Windows Forms app |
| `UARMSCli` | The console app |
| `UARMSTests` | The automated tests. You should see 193 passed. |

## Database scripts

The scripts are in `database/`. Run them as root in MySQL Workbench, in this order. A script only refers to tables made by a script with a lower number.

| Script | What it does |
| --- | --- |
| `00_reset.sql` | Creates an empty `uarms` database and the `uarms_app` account |
| `01_people_schema.sql` | People tables: persons, students, faculty, admin staff, user accounts, audit log, ID counters, and 4 triggers |
| `02_academics_schema.sql` | Departments, programmes, courses, semesters, course offerings and enrollments |
| `03_records_schema.sql` | Grade scale, grades, degree classes, fee charges, payments, and 4 views for the reports |
| `04_seed.sql` | Starting data: 8 sample people, a few grades and a fee |
| `05_ashesi_programmes.sql` | Optional: Ashesi's departments and undergraduate programmes |
| `06_demo_data.sql` | Optional: a full demo dataset with past semesters since 2022, lecturers, students, transcripts, fees and payments |
| `07_reset_demo.sql` | Optional: resets the two demo scenarios (an unpaid balance and a retake grade), so you can run them again |

`atlas_uarms_schema.sql` has all the tables in one file, and `backup/uarms_backup.sql` is a full backup with the demo data. The finished database has 18 tables, 20 foreign keys, 4 views and 4 triggers.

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

UARMSCore holds the classes and rules and never talks to MySQL directly. It defines interfaces (for example `IStudentRepository`), and UARMSData implements them. The console app and the Windows Forms app both start from one front door, `AppServices`.

## Project structure

```
atlas-uarms/
  README.md
  SETUP.md
  database/        00_reset.sql to 07_reset_demo.sql, atlas_uarms_schema.sql, backup/
  docs/            the report, system description, UML and database diagrams (PDF)
    diagrams/      diagram sources and images
  src/UARMS/
    UARMS.slnx
    db.example.ini
    vcpkg.json
    UARMSCore/     common/  people/  academics/  records/
    UARMSData/     db/      people/  academics/  records/
    UARMSCli/
    UARMSApp/      forms/   common/  people/  academics/  records/
    UARMSTests/
```

## Documentation

| Document | What it covers |
| --- | --- |
| [Project Report](docs/Project_Report.pdf) | Design decisions, database, testing, challenges and solutions |
| [System Description](docs/System_Description.pdf) | How each type of user works with the system, step by step |
| [UML Diagrams](docs/UML_Diagrams.pdf) | Use case diagram and 18 class diagrams |
| [Database Diagram](docs/Database_Diagram.pdf) | Entity relationship diagram, every table and relationship, and the rules |

## Troubleshooting

| Problem | Fix |
| --- | --- |
| `cannot open file 'mysqlcppconn.lib'` or `cannot open include file 'mysql_driver.h'` | The Connector path is wrong. Check step 2, especially the double folder. |
| `cannot open file 'MSVCRT.lib'` | In the project's VC++ Directories, Library Directories must end with `$(LibraryPath)`. |
| Build errors about Debug or RuntimeLibrary | Switch the toolbar to **Release** and **x64**. |
| No **vcpkg** page in project Properties | Run step 3, then restart Visual Studio. |
| Red squiggles under `#include <sodium.h>` but the build works | IntelliSense is behind. **Project** > **Rescan Solution**, or restart Visual Studio. |
| `mysqlcppconn-10-vs14.dll was not found` when running | Rebuild the solution. The build copies the DLLs next to the .exe. |
| The app cannot connect to MySQL | Check that `db.ini` is in `src/UARMS`, that its password matches `00_reset.sql`, and that the MySQL service is running. |
| Workbench: `Error Code: 1046. No database selected` | Add `USE uarms;` at the top of the query, or double-click `uarms` in the Schemas list. |
| Workbench Data Export: mysqldump Version Mismatch | **Edit** > **Preferences** > **Administration** > **Path to mysqldump Tool**: choose `C:\Program Files\MySQL\MySQL Server 8.4\bin\mysqldump.exe`. |

## Contributors

| Name | Area | Code and tables |
| --- | --- | --- |
| Eyra Inez Anne-Marie Agbenu ([@marzafiee](https://github.com/marzafiee)) | People, security, architecture and integration | `common`, `db`, `people`, the people tables, AppServices, the console app, the demo data |
| Agatha Suzie Sieyapnji Youyou ([@Sasy2](https://github.com/Sasy2)) | Academics and the Windows app screens | `academics`, the academics tables, the Windows Forms screens |
| Favour Amourzang Fri Fon ([@FavourFriFon](https://github.com/FavourFriFon)) | Records | `records`: grades, GPA, transcripts, fees, payments and the graduating list, the records tables |

## Acknowledgements

- **Jamal-Deen Abdulai**, for his guidance and feedback throughout the project.
- The courses and programme plans in the demo data come from the Ashesi Academic Catalog 2025-2026. Some courses use the names of real Ashesi lecturers who teach them. All students, grades, fees and payments are made up.
- [libsodium](https://libsodium.org) for password hashing and [MySQL Connector/C++](https://dev.mysql.com/doc/connector-cpp/en/) for the database connection.
