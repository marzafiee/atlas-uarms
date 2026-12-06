# All the words that go into the two PDFs. Kept apart from the layout code
# so a teammate can fix wording without touching anything else.

TEAM = [
    ("Eyra Inez Anne-Marie Agbenu", "People, login and security, architecture, integration"),
    ("Agatha Suzie Sieyapnji Youyou", "Academics: departments, programmes, courses, semesters, registration"),
    ("Favour Amourzang Fri Fon", "Records: grades, transcripts, fees, graduating list"),
]
DATE = "7 December 2026"

# module -> (light fill, border/accent, header fill, dark text)
MOD = {
    "common":    ("#F5F6F8", "#6B7280", "#E5E7EB", "#374151"),
    "people":    ("#F2F7FC", "#4A78B5", "#DCE8F6", "#22487A"),
    "academics": ("#F2F9F4", "#4C8C5A", "#DDEFE1", "#2D5E38"),
    "records":   ("#FEF8EF", "#C58A2E", "#F8E6C8", "#7A5216"),
    "data":      ("#F7F3FC", "#7B5EA7", "#E7DDF4", "#4C3570"),
    "ui":        ("#F0F8F7", "#2F8F86", "#D5EEEB", "#1D5E58"),
    "ext":       ("#FFFFFF", "#9CA3AF", "#F3F4F6", "#4B5563"),
    "all":       ("#F8FAFC", "#1F3A5F", "#E2E8F0", "#1F3A5F"),
}

# n, file, title, module, package, owner, intro, relationships
FIGS = [
 (1, "usecase", "Use case diagram: who can do what", "all",
  "Atlas UARMS system", "Whole team",
  "Every task the system supports (31 use cases) and the actor who starts it. "
  "The big box is the system boundary. The three packages inside show which team member built each part.",
  ["<b>Actor to use case</b> (solid line): the actor starts that task. Admin has 16 tasks, Faculty 2 and Student 5.",
   "<b>User</b> is a general actor. Admin, Faculty and Student are kinds of User (Figure 2), so all three can "
   "Log in, Log out, Change password, View my profile and Edit my contact details.",
   "<b>«include»</b> (dashed arrow to the included task): the included task always runs as part of the main one. "
   "Create login and Reset password both include Issue temporary password.",
   "Register for courses, Drop a course and Add or drop a student's registration all include "
   "Check seat and semester rules, so those rules are written once.",
   "View or print transcript and Generate graduating list both include Calculate GPA and degree class.",
   "<b>«extend»</b> (dashed arrow to the base task): Lock account after 5 failed tries extends Log in. "
   "It only happens under the condition in the note: the 5th wrong password in a row.",
   "View or print transcript has two actors: an Admin can print any student's transcript, "
   "a Student can only view their own."]),
 (2, "usecase_actors", "Actor generalization: kinds of user", "all",
  "Atlas UARMS system", "Whole team",
  "How the four actors are related.",
  ["<b>Generalization</b> (solid line, hollow triangle at the parent): Admin, Faculty and Student are kinds of User.",
   "A child actor can do every task of its parent, plus its own tasks from Figure 1.",
   "In the code this matches the Role enumeration (Figure 4) and the Person subclasses (Figure 5)."]),
 (3, "fig03_overview", "System overview: programs, libraries and the database", "all",
  "Whole solution: 4 Visual C++ projects and 1 database", "Inez (architecture)",
  "The big picture. Each box names the figure where that part is drawn in full.",
  ["<b>UARMSCli</b> (console) and <b>UARMSApp</b> (Windows Forms) are two front ends. Both «use» the same two "
   "libraries, so the rules and the database code are written only once.",
   "<b>UARMSCore</b> holds the domain classes (Student, Course, Grade and so on) and the services that apply the rules. "
   "It has no database code.",
   "Inside UARMSCore the modules depend in one direction only: records uses academics, academics uses people, "
   "and people uses common. Nothing points back, so there are no circular dependencies.",
   "<b>UARMSData «implements interfaces of» UARMSCore</b>: Core declares interfaces such as IStudentRepository "
   "and Data supplies the MySQL classes behind them (dependency inversion).",
   "Only UARMSData talks to the <b>MySQL 8.4</b> database, using SQL through MySQL Connector/C++. "
   "Passwords are hashed with libsodium (Argon2id)."]),
 (4, "fig04_common", "Common module: session, access control, validation and errors", "common",
  "UARMSCore / common", "Inez",
  "Small shared pieces that every other module uses.",
  ["<b>Inheritance</b>: UarmsException inherits from std::runtime_error. ValidationError, NotFoundError, "
   "AccessDeniedError, AuthError and DatabaseError inherit from UarmsException, so the UI can catch the one "
   "base type and show its message (polymorphism).",
   "AccessControl uses («use») Session (who is logged in), Role and Permission to answer can() and require().",
   "require() «throws» AccessDeniedError when the role does not have the permission. "
   "requireSelfOr() also lets a student reach their own data only.",
   "Session depends on Role: it stores the role of the logged in user.",
   "The validation utility (free functions, no objects) «throws» ValidationError for bad input, "
   "such as a wrong email or staff number.",
   "DateTime is a utility for the current time, used for account locking."]),
 (5, "fig05_people", "People module: domain classes", "people",
  "UARMSCore / people", "Inez",
  "The people the system stores and their login accounts.",
  ["<b>Person is abstract</b> (name in italics). Student, Faculty and AdminStaff inherit from it "
   "(hollow triangle) and share the name, username and email fields.",
   "Each subclass overrides personType() and validate() (polymorphism). validate() checks the rules "
   "for that kind of person.",
   "<b>1 to 0..1</b>: a Person logs in with at most one UserAccount, and every account belongs to exactly one person.",
   "UserAccount stores the Role (Figure 4) and counts failed logins. After kMaxFailedAttempts (5) it locks "
   "for kLockSeconds (900 seconds, 15 minutes).",
   "Student studies in 0..1 Programme and Faculty works in 0..1 Department, while one programme or department "
   "has many (*). Both are drawn in full in Figure 9.",
   "Dashed arrows to PersonType, StudentStatus and Gender mean the class uses that fixed list of values.",
   "Underlined members are static: they belong to the class, not to each object."]),
 (6, "fig06_people_services", "People module: services and the interfaces they use", "people",
  "UARMSCore / people (services)", "Inez",
  "AuthService handles logging in. PeopleService handles adding and changing people.",
  ["Each service holds exactly <b>1 reference</b> to each interface it needs. They depend on interfaces, "
   "not on MySQL classes, so the database can be swapped or faked in tests.",
   "AuthService creates («create») the Session after a correct login and uses («use») AccessControl for admin only "
   "actions such as unlock and reset.",
   "PeopleService checks AccessControl before every change and records each change through IAuditLog.",
   "PeopleService creates («create») <b>Created&lt;T&gt;</b>, a template struct that returns the new person together "
   "with their temporary password.",
   "It uses («use») ContactDetails (the fields people may change about themselves) and the Username utility "
   "(builds a unique username).",
   "IPasswordHasher hides how passwords are hashed. Plain passwords are never stored."]),
 (7, "fig07_data", "Data layer: people repositories, database connection and helpers", "data",
  "UARMSData / db and people", "Inez",
  "The MySQL classes behind the people interfaces of Figure 6.",
  ["<b>Realization</b> (dashed line, hollow triangle): each MySQL class implements one interface, "
   "for example MySqlStudentRepository implements IStudentRepository.",
   "The four person and account repositories also inherit from <b>Repository&lt;T&gt;</b>, an abstract class "
   "template. The label gives the type used (T = Student and so on). Each overrides mapRow() to turn one "
   "database row into an object.",
   "Repository&lt;T&gt; and MySqlAuditLog each use exactly 1 Database.",
   "<b>Composition</b> (filled diamond): Database owns 1 Config (connection settings) and 0..1 "
   "sql::Connection (none until connect() is called).",
   "Transaction uses («use») Database. If commit() is never called, its destructor rolls back, "
   "so a failed save never leaves half the rows written.",
   "PersonRows helps the three person repositories with the shared persons table. SqlHelpers runs prepared "
   "statements (safe from SQL injection) and turns SQL errors into DatabaseError.",
   "Argon2PasswordHasher implements IPasswordHasher with libsodium."]),
 (8, "fig08_appservices", "AppServices: how the parts are wired together", "data",
  "UARMSData / AppServices", "Inez",
  "The one place where all objects are built and connected (the composition root).",
  ["<b>Composition</b> (filled diamonds): AppServices owns exactly one Database, the 14 data objects "
   "(12 MySQL repositories, the password hasher and the audit log) and the 8 services.",
   "The parts are created with AppServices and destroyed with it.",
   "When it builds a service it passes in the repositories that service needs (dependency injection). "
   "For example AuthService gets the user account repository, the hasher and the audit log.",
   "The apps ask for a service with auth(), people(), academics(), registration(), grading(), fees(), "
   "transcripts() or graduation().",
   "Services only know interfaces, so AppServices is the only class that knows the MySQL classes."]),
 (9, "fig09_academics", "Academics module: domain classes", "academics",
  "UARMSCore / academics", "Suzie",
  "Departments, programmes, courses, semesters and registration.",
  ["Department offers many (*) Programmes, owns many Courses and employs many Faculty. "
   "A lecturer belongs to 0..1 department.",
   "A Course is run as many CourseOfferings, one per Semester. A Semester runs many offerings.",
   "Faculty teaches many offerings. An offering has 0..1 lecturer, because it can exist before "
   "a lecturer is assigned.",
   "<b>Enrollment links Student and CourseOffering</b>: a student makes many enrollments and an offering "
   "has many. This turns one many to many link into two one to many links.",
   "Enrollment uses the EnrollmentStatus enumeration (Enrolled or Dropped). Dropping keeps the record.",
   "A Programme has many students. A student studies in 0..1 programme.",
   "Student and Faculty are dashed boxes because they are drawn in full in Figure 5."]),
 (10, "fig10_academics_services", "Academics module: services and repositories", "academics",
  "UARMSCore / academics (services) and UARMSData / academics", "Suzie",
  "The services that run the academic rules, and the MySQL classes behind their interfaces.",
  ["AcademicService (departments, programmes, courses, semesters, offerings) holds 1 reference to each "
   "of seven repository interfaces (six academics ones and IFacultyRepository, to check the lecturer of an "
   "offering) and to IAuditLog. It creates («create») OfferingInfo rows, which join an offering with its course "
   "and semester for the screens.",
   "RegistrationService holds 1 reference to six repository interfaces and to IAuditLog. It creates "
   "RegisteredCourse rows for a student's courses and ClassListEntry rows for a lecturer's class list.",
   "<b>RegistrationService is composed of RegistrationRules</b> (filled diamond). RegistrationRules holds "
   "the seat and semester checks shared by register and drop.",
   "RegistrationRules uses ISemesterRepository, IOfferingRepository and IEnrollmentRepository.",
   "Both services «use» AccessControl before acting, for example only an admin can create an offering.",
   "Each MySql...Repository implements its interface (dashed line, hollow triangle) and inherits "
   "Repository&lt;T&gt; (solid line, hollow triangle)."]),
 (11, "fig11_records", "Records module: domain classes", "records",
  "UARMSCore / records", "Favour",
  "Grades, fees, transcripts and the graduating list.",
  ["Enrollment gets <b>0..1 Grade</b>: one grade per enrollment, and none until the lecturer enters it. "
   "A Faculty member enters many grades. Grade also keeps the course code, title, units and semester name, so a "
   "transcript can be printed without loading anything else.",
   "Grade has no stored link to GradeScale. Its letter is found by the score range "
   "(«letter found by score range»).",
   "A Student owes many FeeCharges, each billed in 1 Semester. A Student pays many Payments, each recorded "
   "by 1 AdminStaff. Payment uses the PaymentMethod enumeration.",
   "A Transcript is for 1 Student (the arrow shows the transcript knows its student). It is "
   "<b>composed of</b> the student's Grades and the DegreeClass list (filled diamonds): it keeps its own copies, "
   "works out the GPA and the units, and picks the highest degree class whose minimum GPA the student reaches.",
   "Transcript has a <b>«friend» operator&lt;&lt;</b>, so a transcript can be printed with std::cout &lt;&lt; "
   "transcript (operator overloading with a friend function).",
   "GradeSheet, GradeSheetRow, FeeStatement and GraduateRow are «struct» result rows. A GradeSheet is composed of "
   "many GradeSheetRows (one per student, each with 0..1 Grade). A FeeStatement is composed of the student's "
   "FeeCharges and Payments with the totals. GraduateRow is «classified by» DegreeClass.",
   "Dashed boxes are classes drawn in full in Figures 5 and 9."]),
 (12, "fig12_records_services", "Records module: services and repositories", "records",
  "UARMSCore / records (services) and UARMSData / records", "Favour",
  "The services behind grades, fees, transcripts and the graduating list.",
  ["GradingService holds 1 reference to IGradeRepository, IEnrollmentRepository, IOfferingRepository (to check "
   "that the lecturer teaches that offering), ICourseRepository, ISemesterRepository, IStudentRepository and "
   "IAuditLog. It creates («create») the GradeSheet for a class.",
   "FeeService holds 1 reference to IFeeRepository, IStudentRepository, ISemesterRepository and IAuditLog, so "
   "every money change is logged. It creates the FeeStatement for a student.",
   "TranscriptService uses IGradeRepository, IStudentRepository and IProgrammeRepository and creates («create») "
   "a Transcript.",
   "GraduationService uses IGradeRepository, which reads the graduating list view in the database, and returns "
   "GraduateRow results.",
   "All four services «use» AccessControl. A student may only see their own transcript, grades and balance.",
   "MySqlGradeRepository and MySqlFeeRepository implement the interfaces and inherit Repository&lt;T&gt;."]),
 (13, "fig13_cli", "Console app (UARMSCli): menus", "ui",
  "UARMSCli / ui", "Inez",
  "The text menu version of the system.",
  ["CliApp uses 1 AppServices, creates («create») the LoginMenu and then the RoleMenu for the logged in role, "
   "and uses («use») Console for input and output.",
   "LoginMenu logs in through AuthService.",
   "<b>RoleMenu is abstract</b> (italics). AdminMenu, FacultyMenu and StudentMenu inherit from it and each "
   "gives the options for its role. CliApp only holds a RoleMenu pointer, so the right menu runs "
   "(polymorphism).",
   "RoleMenu is composed of 1 Session and uses AppServices.",
   "Console reads and checks input, and asks again until the input is valid."]),
 (14, "fig14_gui_windows", "Windows app (UARMSApp): the base window and the dialogs", "ui",
  "UARMSApp / forms/common and forms/people", "Suzie (code), Inez (design)",
  "Every window of the desktop app is a class. This figure shows the shared base class and every window that is not a dashboard or a list screen.",
  ["AppForm inherits System::Windows::Forms::Form and is the base of every window. It sets the common look, closes a "
   "dialog when Esc is pressed and adds the buttons at the bottom of a dialog (BarButton).",
   "AppForm points to 0..1 AppServices and 0..1 Session. Small dialogs such as CreatedForm and InputDialog do not "
   "need the database, so they get none.",
   "The <b>shared triangle</b> joins the fifteen subclasses of AppForm into one inheritance arrow, and the line "
   "carries on down to the second and third rows. DashboardForm and CrudFormBase are abstract and drawn in full in "
   "Figures 15 and 16.",
   "LoginForm, FirstRunForm and ChangePasswordForm handle signing in, the first admin and new passwords. FirstRunForm "
   "and ChangePasswordForm hold a PasswordRules control (Figure 17) that ticks each password rule while the user types.",
   "ProfileForm shows the user's own details and saves their contact details. StudentEditor adds a student "
   "(personId 0) or edits one. CreatedForm shows a new login and its temporary password once.",
   "InputDialog is a small add and edit dialog that many screens reuse: a screen adds boxes to it, and its Saving "
   "event tells the screen to save.",
   "PlaceholderForm is a coming soon window. Every tile now opens a real screen, so it is only kept as a "
   "fallback. ClassListForm lists the students in one course offering.",
   "TranscriptForm shows one student's transcript (with a Copy button) and StatementForm shows one student's fee "
   "statement. AppearanceForm changes the look (Light, Dark or Match Windows, and the main colour).",
   "QuickJumpForm (Ctrl+K) finds a screen or a person as the user types. It is <b>composed of</b> 0..* JumpItem "
   "objects, one per row in the list, and JumpItem «use» the JumpKind enumeration (Heading, Screen or Person)."]),
 (15, "fig15_gui_dashboards", "Windows app (UARMSApp): the dashboards", "ui",
  "UARMSApp / forms/Dashboards.h", "Suzie (code), Inez (design)",
  "The home screen for each role.",
  ["<b>DashboardForm is abstract</b> (italics) and inherits AppForm. It draws the header with the user's name and "
   "the Log out button, then calls BuildBody(), which is abstract (template method).",
   "AdminDashboard, FacultyDashboard and StudentDashboard inherit DashboardForm and override BuildBody() with the "
   "tiles and panels for their role. main.cpp holds the dashboard as a DashboardForm, so the right BuildBody() runs "
   "(polymorphism).",
   "DashboardForm «use» the Go enumeration. Each tile and each Quick jump screen stores a Go value, and "
   "Open(target) creates the screen for that value (Figure 18). Allowed(target) hides a screen the role may not "
   "use. LogoutRequested tells main.cpp whether the user logged out or closed the window.",
   "DashboardForm «use» Fig, the control that shows one number in the profile strip (Figure 17).",
   "AdminDashboard creates («create») a Tally and AttentionItem objects for its Needs attention panel, and Tally is "
   "composed of 0..* AttentionItem objects. Both classes are nested inside AdminDashboard."]),
 (16, "fig16_gui_lists", "Windows app (UARMSApp): the list screens", "ui",
  "UARMSApp / forms/common, forms/people, forms/academics and forms/records", "Suzie (code), Inez (design)",
  "Every screen that shows a list of records in a grid.",
  ["<b>CrudFormBase is abstract</b> and inherits AppForm. It draws the list screen that all sixteen share: a heading, "
   "a search box, action buttons, a grid, and Previous and Next buttons that load 25 rows a page, so a long list "
   "never loads at once.",
   "<b>LoadRows() is abstract</b>. Each subclass overrides it to fill the grid from its service (template method). "
   "SelectionChanged(), OpenRow() and Hint() have empty default versions that a subclass may override.",
   "StudentsForm, StaffForm, AccountsForm and AuditLogForm are the people screens. StaffForm shows lecturers or "
   "admin staff, AccountsForm creates logins, unlocks accounts and resets passwords, and AuditLogForm lists who did "
   "what, newest first.",
   "AccountsForm is composed of 0..* AccountRow objects, one for each person in the list, with their login state.",
   "The next eight are the academics screens: departments, programmes, courses, semesters, course offerings, "
   "registrations, the course catalogue and a lecturer's classes.",
   "The last four are the records screens: FeesForm (balances, fee charges and payments), TranscriptsForm (find a "
   "student's transcript), GraduatingListForm (students who have the units to graduate) and EnterGradesForm (a "
   "lecturer's grade sheet).",
   "StaffForm, the academics screens, FeesForm and EnterGradesForm create («create») an InputDialog to add and edit "
   "records."]),
 (17, "fig17_gui_controls", "Windows app (UARMSApp): the shared controls and helpers", "ui",
  "UARMSApp / forms/common/Ui.h", "Suzie (code), Inez (design)",
  "The custom controls and helper functions that give every window the look of the GUI prototype.",
  ["Tile, Chip, Avatar, Feed, PasswordRules, Fig and DotLabel inherit Control and override OnPaint() to draw "
   "themselves. RoundButton inherits Button, LinkButton inherits Label and Card inherits Panel.",
   "Feed is composed of 0..* FeedItem objects, one for each line of activity.",
   "RoundButton «use» the Kind enumeration, which sets its style: Primary, Secondary, Danger, Wide or Small.",
   "Ui is a namespace of free functions («utility»): colours, fonts, conversion between String and std::string "
   "(S and N), message boxes and grid helpers. It uses Fonts, which creates each font only once, and Native, which "
   "asks Windows to show grey hint text in an empty box.",
   "Column places labels and input boxes on a form from top to bottom.",
   "Control, Button, Label and Panel are .NET library classes, so they are drawn as dashed boxes."]),
 (18, "fig18_gui_flow", "Windows app (UARMSApp): which form opens which", "ui",
  "UARMSApp / main.cpp and forms", "Suzie (code), Inez (design)",
  "Which class creates which window. Every box here is drawn in full in Figures 14 to 16.",
  ["main.cpp creates («create») FirstRunForm when there is no admin yet, then LoginForm. If the password is a "
   "temporary one, it creates ChangePasswordForm, which must be completed first. Then it creates the dashboard for "
   "the user's role.",
   "When the user logs out, main.cpp goes back to LoginForm. Closing the dashboard window ends the app.",
   "Open(target) in DashboardForm creates every screen that a tile or a Quick jump pick opens: the people, "
   "academics and records screens, ProfileForm, ChangePasswordForm and PlaceholderForm. My fees and My transcript "
   "open StatementForm and TranscriptForm for the logged in student. Each one opens as a dialog over the dashboard. "
   "DashboardForm also creates AppearanceForm and QuickJumpForm.",
   "StudentsForm creates StudentEditor, and StudentEditor creates CreatedForm to show the new student's login. "
   "StaffForm and AccountsForm also create CreatedForm.",
   "StaffForm, the academics screens, FeesForm and EnterGradesForm create InputDialog. OfferingsForm and "
   "MyClassesForm create ClassListForm.",
   "FeesForm creates StatementForm. TranscriptsForm and GraduatingListForm create TranscriptForm."]),
]

# Use case table: (package title, module, rows of (name, actor, what happens))
USE_CASES = [
 ("People and security (Inez)", "people", [
  ("Log in", "User", "Enters username and password. The password is checked against its Argon2id hash, then the menu for the user's role opens."),
  ("Lock account after 5 failed tries", "extends Log in", "After the 5th wrong password in a row the account is locked for 15 minutes."),
  ("Log out", "User", "Ends the session."),
  ("Change password", "User", "Old password plus a new one that meets the password rules. Required at the first login with a temporary password."),
  ("View my profile", "User", "Shows the user's own personal and contact details."),
  ("Edit my contact details", "User", "Students change phone, address and personal email. Staff change phone. Other fields are admin only."),
  ("Set up the first admin", "Admin", "On the very first run, when no accounts exist, creates the first admin account."),
  ("Manage students", "Admin", "Add, search, view and update students. The 8 digit index number is given automatically."),
  ("Manage faculty", "Admin", "Add, search, view and update lecturers. The staff number (FAC0001 style) is given automatically."),
  ("Manage admin staff", "Admin", "Add, search, view and update admin staff, with staff numbers like ADM0001."),
  ("Create login", "Admin", "Creates a user account for a person. The role must match the person type."),
  ("Reset password", "Admin", "Replaces a forgotten password."),
  ("Issue temporary password", "included", "Makes a random temporary password and forces a change at the next login."),
  ("Unlock account", "Admin", "Clears a lock and the failed login count."),
  ("View audit log", "Admin", "Lists who did what and when. The log can only be added to, never edited or deleted."),
 ]),
 ("Academics (Suzie)", "academics", [
  ("Manage departments and programmes", "Admin", "Add and edit departments and the programmes they offer."),
  ("Manage courses", "Admin", "Add, edit and deactivate courses. Deactivated courses keep their history."),
  ("Manage semesters and offerings", "Admin", "Add semesters, choose the current one, and open course offerings with a seat capacity."),
  ("Assign lecturer to an offering", "Admin", "Links one lecturer to an offering."),
  ("Add or drop a student's registration", "Admin", "Registers or drops a student on their behalf."),
  ("View my classes and class lists", "Faculty", "Shows the offerings the lecturer teaches and the students in each."),
  ("Register for courses", "Student", "Registers for offerings in the current semester."),
  ("Drop a course", "Student", "Drops a registered offering. The record stays, with status Dropped."),
  ("Check seat and semester rules", "included", "The offering must be open, in the current semester and have a free seat. No double registration."),
 ]),
 ("Records (Favour)", "records", [
  ("Enter and edit grades", "Faculty", "Enters a score from 0 to 100, only for offerings the lecturer teaches."),
  ("View or print transcript", "Admin, Student", "Lists courses, grades, GPA and degree class. A student sees only their own."),
  ("Generate graduating list", "Admin", "Lists the students who can graduate, with name, GPA and degree class."),
  ("Record fee charges and payments", "Admin", "Adds a semester's charges and records payments."),
  ("Calculate GPA and degree class", "included", "Unit weighted GPA, then the highest degree class whose minimum GPA the student meets."),
  ("View my grades and GPA", "Student", "Shows the student's own grades and current GPA."),
  ("View my fee balance", "Student", "Shows total charges minus total payments."),
 ]),
]

OOP = [
 ("Classes and objects", "Domain classes such as Student, Course, Enrollment and Grade hold the data and the rules for one thing.", "5, 9, 11"),
 ("Encapsulation", "Data members are private (-). They change only through public operations, for example UserAccount changes failedAttempts_ only in recordFailedLogin().", "5"),
 ("Inheritance", "Person to Student, Faculty and AdminStaff. UarmsException to its five error types. RoleMenu to the three menus. AppForm to every window, DashboardForm to the three dashboards and CrudFormBase to the sixteen list screens.", "4, 5, 13 to 17"),
 ("Abstraction", "Abstract classes (Person, Repository&lt;T&gt;, RoleMenu, DashboardForm, CrudFormBase) and interfaces (the I...Repository classes, IPasswordHasher, IAuditLog).", "5, 6, 7, 13, 15, 16"),
 ("Polymorphism", "personType() and validate() are overridden in each Person subclass. A RoleMenu pointer runs the right menu, and a DashboardForm handle runs the right dashboard. Each list screen overrides LoadRows(). One catch of UarmsException handles every error type.", "4, 5, 13, 15, 16"),
 ("Interfaces and dependency inversion", "Services depend on interfaces declared in UARMSCore. The MySQL classes in UARMSData implement them, so Core never depends on the database.", "3, 6, 7, 10, 12"),
 ("Composition", "AppServices owns its services and repositories. Database owns Config. Transcript keeps its own copies of the Grades and DegreeClass list. GradeSheet owns its rows. RegistrationService owns RegistrationRules. QuickJumpForm owns its JumpItems.", "7, 8, 10, 11, 14"),
 ("Templates", "Repository&lt;T&gt; holds the shared database code for every repository. Created&lt;T&gt; returns any new person with a temporary password. writeValue&lt;T&gt; and readValue&lt;T&gt; write and read any simple value in a binary transcript file.", "6, 7, code only"),
 ("Operator overloading", "Transcript has operator&lt;&lt; to print it. ByteBuffer has operator[] and operator=, and TranscriptRecord has operator== and operator!= (TranscriptFile.h).", "11, code only"),
 ("Friend function", "operator&lt;&lt; is a friend of Transcript, so it can read the private grades to print them without extra public getters.", "11"),
 ("Dynamic memory and the rule of three", "ByteBuffer holds its bytes with new[] and delete[]. Its copy constructor, copy assignment and destructor make a deep copy, so two buffers never share memory.", "code only"),
 ("Binary file input and output", "saveTranscriptFile() and loadTranscriptFile() write and read a transcript as a binary file that starts with the mark UATR and a version number. A damaged file throws an exception.", "code only"),
 ("Exceptions", "Validation and AccessControl throw UarmsException subclasses. The UI catches them by the base class and shows the message.", "4"),
 ("Resource safety (RAII)", "Transaction rolls back in its destructor unless commit() was called.", "7"),
 ("Static members and enumerations", "kMaxFailedAttempts and kProgrammeYears are static constants. Role, Permission, PersonType, StudentStatus, EnrollmentStatus and PaymentMethod are enumerations.", "4, 5, 9, 11"),
]

SIMPLIFICATIONS = [
 "Simple getters and setters are not drawn. A private attribute like - firstName_ has a matching public getter.",
 "Operations a class inherits from an interface are listed once, on the interface, and not repeated on the class that implements it.",
 "Parameter types are left out to save space, for example recordFailedLogin(now) instead of recordFailedLogin(now: DateTime).",
 "Windows Forms handle marks (^) and the System:: prefixes are left out in Figures 14 to 18.",
 "Three dots (...) in a list mean that more members of the same kind are left out, for example more text boxes.",
 "Two small helper headers are not drawn: Money.h (amounts kept in pesewas) and TranscriptFile.h (ByteBuffer, TranscriptRecord and the functions that save and load a binary transcript file). They are explained in the Project Report.",
]

# ---------------- Database PDF ----------------
TABLES = [
 ("People (Inez)", "people", [
  ("persons", "Everyone in the system: names, username and phone. school_email is made from the username automatically."),
  ("students", "Extra details for a student. Shares its key with persons (person_id is both PK and FK)."),
  ("faculty", "Extra details for a lecturer, including the department."),
  ("admin_staff", "Extra details for an admin staff member."),
  ("user_accounts", "One login per person: role, password hash, failed tries and lock time."),
  ("audit_log", "Who did what and when. Rows can be added but never changed or deleted."),
  ("id_counters", "The next index number and staff numbers, so numbers are never reused."),
 ]),
 ("Academics (Suzie)", "academics", [
  ("departments", "Academic departments."),
  ("programmes", "Degree programmes, with length in years and the units needed to graduate (credits_required)."),
  ("courses", "Courses, each owned by one department."),
  ("semesters", "Semesters with start and end dates. Exactly one can be the current semester."),
  ("course_offerings", "A course run in one semester, with a seat capacity and an optional lecturer."),
  ("enrollments", "A student registered on an offering, with status ENROLLED or DROPPED."),
 ]),
 ("Records (Favour)", "records", [
  ("grade_scale", "Score ranges, letters and grade points."),
  ("grades", "The score for one enrollment, and who entered it."),
  ("degree_classes", "Degree class names and the minimum GPA for each."),
  ("fee_charges", "Money a student owes for a semester."),
  ("payments", "Money a student paid, how, and which admin recorded it."),
 ]),
]

# parent, child, column, parent side, child side, words
FKS = [
 ("persons", "students", "person_id", "1", "0..1", "A person has at most one student row. person_type says which subtype row exists."),
 ("persons", "faculty", "person_id", "1", "0..1", "Same idea for lecturers."),
 ("persons", "admin_staff", "person_id", "1", "0..1", "Same idea for admin staff."),
 ("persons", "user_accounts", "person_id", "1", "0..1", "One login at most per person (person_id is UNIQUE)."),
 ("user_accounts", "audit_log", "account_id", "0..1", "many", "An account makes many log rows. Null means a system event."),
 ("departments", "programmes", "department_id", "1", "many", "A department offers many programmes."),
 ("departments", "courses", "department_id", "1", "many", "A department owns many courses."),
 ("departments", "faculty", "department_id", "0..1", "many", "A lecturer may not have a department yet."),
 ("programmes", "students", "programme_id", "0..1", "many", "A student may not have a programme yet."),
 ("courses", "course_offerings", "course_id", "1", "many", "A course is offered in many semesters."),
 ("semesters", "course_offerings", "semester_id", "1", "many", "A semester has many offerings. A course runs once per semester."),
 ("faculty", "course_offerings", "lecturer_id", "0..1", "many", "A lecturer teaches many offerings. An offering may have no lecturer yet."),
 ("students", "enrollments", "student_id", "1", "many", "A student registers for many offerings."),
 ("course_offerings", "enrollments", "offering_id", "1", "many", "An offering has many students. Together these two links make the many to many."),
 ("enrollments", "grades", "enrollment_id", "1", "0..1", "One grade at most per enrollment (enrollment_id is UNIQUE)."),
 ("faculty", "grades", "entered_by", "1", "many", "The lecturer who entered the grade."),
 ("students", "fee_charges", "student_id", "1", "many", "A student has many charges."),
 ("semesters", "fee_charges", "semester_id", "1", "many", "Each charge belongs to one semester."),
 ("students", "payments", "student_id", "1", "many", "A student makes many payments."),
 ("admin_staff", "payments", "recorded_by", "1", "many", "The admin who recorded the payment."),
]

RULES = [
 ("Format checks (CHECK)", [
  "students.index_number is exactly 8 digits.",
  "faculty.staff_number looks like FAC0001 and admin_staff.staff_number looks like ADM0001.",
  "programmes.duration_years is 1 to 8 and credits_required is above 0. courses.credits is above 0.",
  "semesters.end_date is after start_date. course_offerings.capacity is above 0.",
  "grades.score is 0 to 100. In grade_scale, min_score is not above max_score, both are 0 to 100, and grade_points is 0 or more.",
  "degree_classes.min_gpa is 0 to 4. fee_charges.amount and payments.amount are above 0.",
  "user_accounts.failed_attempts is 0 or more. id_counters.next_value is above 0.",
 ]),
 ("No duplicates (UNIQUE)", [
  "persons.username and persons.school_email. Course, programme and department codes. Semester names. Grade letters. Degree class names and minimum GPAs.",
  "A course can be offered only once per semester: UNIQUE (course_id, semester_id).",
  "A student can register for an offering only once: UNIQUE (student_id, offering_id).",
  "Only one current semester: current_flag is 1 for the current semester and NULL for the rest, and it is UNIQUE.",
 ]),
 ("Deleting", [
  "Every foreign key uses ON DELETE RESTRICT, so a row that other rows point to cannot be deleted and history is never lost. Records are deactivated (is_active) instead.",
  "The app logs in to MySQL as uarms_app, which only has SELECT, INSERT and UPDATE. It cannot delete anything.",
 ]),
 ("Triggers", [
  "trg_user_accounts_role_insert and trg_user_accounts_role_update: an account's role must match the person's person_type.",
  "trg_audit_log_no_update and trg_audit_log_no_delete: the audit log can only be added to.",
 ]),
 ("Views (used by the reports)", [
  "v_student_grades: one row per graded course, with the letter found from grade_scale by score range. Dropped courses are left out.",
  "v_student_gpa: unit weighted GPA, units attempted and units earned per student.",
  "v_fee_balance: total charged minus total paid per student.",
  "v_graduating_list: active students with enough units, GPA of 2.00 or more and nothing owed, with the highest degree class whose min_gpa they reach.",
 ]),
 ("How the tables match the classes", [
  "persons plus students, faculty and admin_staff store the Person class hierarchy (Figure 5): shared fields in persons, extra fields in each subtype table.",
  "enrollments is the Enrollment class that links students and offerings (Figure 9).",
  "Column names follow the attribute names: indexNumber_ becomes index_number.",
 ]),
]

# Where each part of the system is drawn: part, use cases, class figures, database tables
PARTS = [
 ("Login, roles and security", "1 to 7, 11 to 15", "4, 5, 6, 7", "user_accounts, audit_log, the 4 triggers"),
 ("Students, lecturers and admin staff", "8 to 10", "5, 6, 7", "persons, students, faculty, admin_staff, id_counters"),
 ("Departments, programmes, courses, semesters", "16 to 19", "9, 10", "departments, programmes, courses, semesters, course_offerings"),
 ("Course registration", "20 to 24", "9, 10", "enrollments"),
 ("Grades and transcripts", "25, 26, 29, 30", "11, 12", "grades, grade_scale, v_student_grades, v_student_gpa"),
 ("Graduating list (name, GPA, class)", "27, 29", "11, 12", "degree_classes, v_graduating_list"),
 ("Fees", "28, 31", "11, 12", "fee_charges, payments, v_fee_balance"),
 ("Two user interfaces on one shared core", "all", "3, 8, 13 to 18", ""),
]
