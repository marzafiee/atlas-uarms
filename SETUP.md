# Setup
​
Follow these steps once on your computer. Tick each box as you go.
​
## 1. Install the tools
​
- [ ] **Visual Studio Community 2026** (or 2022, see below). In the installer, choose the workload **Desktop development with C++**. Then on the **Individual components** tab, tick:
  - C++/CLI support (Latest MSVC)
  - .NET Framework 4.8 targeting pack
  - vcpkg package manager
- [ ] **MySQL Server 8.4** and **MySQL Workbench**
- [ ] **GitHub Desktop**, signed in to your GitHub account
​
### Using Visual Studio 2022 instead
​
The project builds on VS 2022 and VS 2026. On VS 2022:
​
- [ ] Open **Visual Studio Installer** > **Update** to get the latest VS 2022 (older versions cannot open `.slnx` files)
- [ ] **Modify** > **Individual components** and tick:
  - C++/CLI support for v143 build tools (Latest)
  - .NET Framework 4.8 targeting pack
  - vcpkg package manager
- [ ] If VS will not open `UARMS.slnx`: **Tools** > **Options** > **Environment** > **Preview Features** > tick **Use Solution File Persistence Model**, then restart VS
- [ ] If VS asks to **Retarget** or **Upgrade** the projects, click **Cancel** or **No Upgrade**
- [ ] Never commit `.vcxproj` changes you did not make on purpose. In GitHub Desktop, right-click > **Discard changes**.
​
## 2. Install MySQL Connector/C++
​
- [ ] Download **MySQL Connector/C++ 26.10.0**, Windows x64 **ZIP Archive** (not the MSI)
- [ ] Extract it and rename the folder so you end up with exactly this path:
​
```
C:\libs\mysql-connector-cpp\include
C:\libs\mysql-connector-cpp\lib64
```
​
> **Watch out:** Windows often extracts into a double folder, like `C:\libs\mysql-connector-c++-26.10.0-winx64\mysql-connector-c++-26.10.0-winx64\`. Move the **inner** folder so that `include` and `lib64` sit directly inside `C:\libs\mysql-connector-cpp`.
​
## 3. Get the code
​
- [ ] Ask Inez to add you as a collaborator, then accept the email invite
- [ ] In GitHub Desktop: **File** > **Clone repository** > `marzafiee/atlas-uarms`
- [ ] Save it somewhere short, for example `C:\Users\<you>\dev\atlas-uarms`
​
## 4. Turn on vcpkg (once per computer)
​
- [ ] Open Visual Studio, then **Tools** > **Command Line** > **Developer PowerShell**
- [ ] Run:
​
```
vcpkg integrate install
```
​
## 5. Build and run
​
- [ ] Open `src\UARMS\UARMS.slnx`
- [ ] In the toolbar, choose **Release** and **x64**
- [ ] Right-click **UARMSCli** > **Set as Startup Project**
- [ ] **Build** > **Build Solution**. The first build takes a few minutes because vcpkg downloads libsodium.
- [ ] Press **Ctrl+F5**. You should see:
​
```
Atlas UARMS 0.1.0
Driver: MySQL Connector C++ (libmysql) 26.10.0
libsodium: 1.0.22
```
​
If you see those 3 lines, you are set up. Post a screenshot in the group chat.
​
## 6. Database
​
Coming in the next update: the SQL scripts and a `db.ini` file for your own MySQL password.
​
## Troubleshooting
​
| Problem | Fix |
| --- | --- |
| `cannot open file 'mysqlcppconn.lib'` or `cannot open include file 'mysql_driver.h'` | The Connector path is wrong. Check step 2, especially the double folder. |
| `cannot open file 'MSVCRT.lib'` | In the project's VC++ Directories, Library Directories must end with `$(LibraryPath)`. |
| Red squiggles under `#include <sodium.h>` but the build works | IntelliSense is behind. **Project** > **Rescan Solution**, or restart Visual Studio. |
| `mysqlcppconn-10-vs14.dll was not found` when running | Rebuild the solution; the build copies the DLLs next to the .exe. |
| No **vcpkg** page in project Properties | Run step 4, then restart Visual Studio. |
| Build errors about Debug or RuntimeLibrary | Switch the toolbar to **Release** and **x64**. |
​