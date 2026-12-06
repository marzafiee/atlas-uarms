# Setup

Follow these steps once on your computer. Tick each box as you go.

## 1. Install the tools

- [ ] **Visual Studio Community 2026** (or 2022, see below). In the installer, choose the workload **Desktop development with C++**. Then on the **Individual components** tab, tick:
  - C++/CLI support (Latest MSVC)
  - .NET Framework 4.8 targeting pack
  - vcpkg package manager
- [ ] **MySQL Server 8.4** and **MySQL Workbench**
- [ ] **GitHub Desktop**, signed in to your GitHub account

### Using Visual Studio 2022 instead

The project builds on VS 2022 and VS 2026. On VS 2022:

- [ ] Open **Visual Studio Installer** > **Update** to get the latest VS 2022 (older versions cannot open `.slnx` files)
- [ ] **Modify** > **Individual components** and tick:
  - C++/CLI support for v143 build tools (Latest)
  - .NET Framework 4.8 targeting pack
  - vcpkg package manager
- [ ] If VS will not open `UARMS.slnx`: **Tools** > **Options** > **Environment** > **Preview Features** > tick **Use Solution File Persistence Model**, then restart VS
- [ ] If VS asks to **Retarget** or **Upgrade** the projects, click **Cancel** or **No Upgrade**
- [ ] Never commit `.vcxproj` changes you did not make on purpose. In GitHub Desktop, right-click > **Discard changes**.

## 2. Install MySQL Connector/C++

- [ ] Download **MySQL Connector/C++ 26.10.0**, Windows x64 **ZIP Archive** (not the MSI)
- [ ] Extract it and rename the folder so you end up with exactly this path:

```
C:\libs\mysql-connector-cpp\include
C:\libs\mysql-connector-cpp\lib64
```

> **Watch out:** Windows often extracts into a double folder, like `C:\libs\mysql-connector-c++-26.10.0-winx64\mysql-connector-c++-26.10.0-winx64\`. Move the **inner** folder so that `include` and `lib64` sit directly inside `C:\libs\mysql-connector-cpp`.

## 3. Get the code

- [ ] In GitHub Desktop: **File** > **Clone repository** > `marzafiee/atlas-uarms`. Or, on GitHub, select **Code** > **Download ZIP** and extract it
- [ ] Save it somewhere short, for example `C:\Users\<you>\dev\atlas-uarms`

## 4. Turn on vcpkg (once per computer)

- [ ] Open Visual Studio, then **Tools** > **Command Line** > **Developer PowerShell**
- [ ] Run:

```
vcpkg integrate install
```

You do not install libsodium yourself. `src/UARMS/vcpkg.json` lists it, so vcpkg downloads it during the first build.

## 5. Build the database

- [ ] Open MySQL Workbench and connect as root
- [ ] Open `database/00_reset.sql`. If you like, replace `CHANGE_ME` (it appears twice) with your own password for `uarms_app`
- [ ] Run it with the lightning bolt icon
- [ ] Do the same for `01_people_schema.sql`, `02_academics_schema.sql`, `03_records_schema.sql` and `04_seed.sql`, in that order
- [ ] Check the results at the end of `04_seed.sql`: 8 people, 7 grade rows and 5 GPAs
- [ ] For the demo data, also run `05_ashesi_programmes.sql`, then `06_demo_data.sql`

`07_reset_demo.sql` is only needed after you try the two demo scenarios. It removes Ewurabena Hagan's new payment and Kofi Boadu's new grade, so you can run them again.

## 6. Connect the app to the database

- [ ] In `src\UARMS`, copy `db.example.ini` and name the copy `db.ini`
- [ ] Open `db.ini` and set `password=` to the `uarms_app` password from step 5 (`CHANGE_ME` unless you changed it)

`db.ini` is in `.gitignore`, so your password never goes to GitHub.

## 7. Build and run

- [ ] Open `src\UARMS\UARMS.slnx`
- [ ] In the toolbar, choose **Release** and **x64**
- [ ] Right-click **UARMSApp** > **Set as Startup Project**
- [ ] **Build** > **Build Solution**. The first build takes a few minutes because vcpkg downloads libsodium.
- [ ] Press **Ctrl+F5**. The first time, the app opens **First-time setup**: create the first admin with your own password.

For the console app, set **UARMSCli** as the startup project. For the automated tests, set **UARMSTests** as the startup project. You should see 193 passed.

## Troubleshooting

| Problem | Fix |
| --- | --- |
| `cannot open file 'mysqlcppconn.lib'` or `cannot open include file 'mysql_driver.h'` | The Connector path is wrong. Check step 2, especially the double folder. |
| `cannot open file 'MSVCRT.lib'` | In the project's VC++ Directories, Library Directories must end with `$(LibraryPath)`. |
| Red squiggles under `#include <sodium.h>` but the build works | IntelliSense is behind. **Project** > **Rescan Solution**, or restart Visual Studio. |
| `mysqlcppconn-10-vs14.dll was not found` when running | Rebuild the solution; the build copies the DLLs next to the .exe. |
| No **vcpkg** page in project Properties | Run step 4, then restart Visual Studio. |
| Build errors about Debug or RuntimeLibrary | Switch the toolbar to **Release** and **x64**. |
| The app cannot connect to MySQL | Check that `db.ini` is in `src\UARMS`, that its password matches `00_reset.sql`, and that the MySQL service is running. |
| Workbench: `Error Code: 1046. No database selected` | Add `USE uarms;` at the top of the query, or double-click `uarms` in the Schemas list. |
| Workbench Data Export: mysqldump Version Mismatch | **Edit** > **Preferences** > **Administration** > **Path to mysqldump Tool**: choose `C:\Program Files\MySQL\MySQL Server 8.4\bin\mysqldump.exe`. |
