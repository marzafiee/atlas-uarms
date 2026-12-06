# Figure 13: the console app (UARMSCli). The Windows app figures (14 to 18) are in figs_gui.py.
from cd import Diagram

def note(d, nid, text, targets):
    """A UML note (folded corner box) joined to classes with dashed lines."""
    d.raw.append(f'{nid} [shape=note style=filled fillcolor="#FFFBEA" color="#B9A15A" fontname="Arial" '
                 f'fontsize=10 margin="0.15,0.08" label="{text}"];')
    for t in targets:
        d.raw.append(f'{nid} -> {d.key(t)} [style=dashed arrowhead=none color="#B9A15A"];')

# ---------------- Console app (UARMSCli) ----------------
def cli():
    d = Diagram("fig13_cli", rankdir="TB", nodesep=0.5, ranksep=0.75)
    d.cls("CliApp", "ui", ["- services_: AppServices&"],
          ["+ CliApp(services)", "+ run(): void", "- firstRunSetup(): void",
           "- forcePasswordChange(session): bool", "- menuFor(session): unique_ptr<RoleMenu>"])
    d.cls("LoginMenu", "ui", ["- auth_: AuthService&"], ["+ LoginMenu(auth)", "+ show(): optional<Session>"])
    d.cls("RoleMenu", "ui", ["# services_: AppServices&", "# session_: Session"],
          ["+ RoleMenu(services, session)", "/+ show(): void", "# attempt(action): void",
           "# showMyProfile(): void", "# updateMyContact(): void", "# changeMyPassword(): void",
           "_# printStudent(student): void", "_# printFaculty(faculty): void",
           "_# printAdminStaff(staff): void"], abstract=True)
    d.cls("AdminMenu", "ui", [],
          ["+ show(): void", "- createStudent(): void", "- createFaculty(): void", "- createAdminStaff(): void",
           "- findStudent(): void", "- searchStudents(): void", "- searchStaff(): void", "- editStudent(): void",
           "- createLogin(): void", "- unlockAccount(): void", "- resetPassword(): void",
           "- deactivatePerson(): void", "- systemInfo(): void", "- askForStudent(): Student",
           "- askForPerson(): unique_ptr<Person>", "_- describe(person): string",
           "_- readPersonFields(person): void", "_- printTemporaryPassword(username, password): void"])
    d.cls("FacultyMenu", "ui", [], ["+ show(): void"])
    d.cls("StudentMenu", "ui", [], ["+ show(): void"])
    d.cls("Console", "ui", [],
          ["_+ readLine(prompt): string", "_+ readRequired(prompt): string", "_+ readInt(prompt, min, max): int",
           "_+ readOrKeep(prompt, current): string", "_+ readDate(prompt, optional): string",
           "_+ readPassword(prompt): string", "_+ confirm(question): bool", "_+ printHeader(title): void",
           "_+ printError(message): void", "_+ printSuccess(message): void", "_+ pause(): void"],
          st="utility")
    d.cls("AppServices", "data", [], [], stub=True, note="see Figure 8")
    d.cls("AuthService", "people", [], [], stub=True, note="see Figure 6")
    d.cls("Session", "common", [], [], stub=True, note="see Figure 4")
    # No package box here: everything drawn in full is in UARMSCli/ui; dashed boxes are from other figures.
    d.assoc("CliApp", "AppServices", "uses", None, "1", nav=True)
    d.dep("CliApp", "LoginMenu", "create")
    d.dep("CliApp", "RoleMenu", "create")
    d.dep("CliApp", "Console", "use")
    d.assoc("LoginMenu", "AuthService", "logs in through", None, "1", nav=True)
    d.dep("LoginMenu", "Console", "use")
    d.assoc("RoleMenu", "AppServices", "uses", None, "1", nav=True)
    d.compose("RoleMenu", "Session", "1", "holds")
    d.dep("RoleMenu", "Console", "use")
    for m in ["AdminMenu", "FacultyMenu", "StudentMenu"]:
        d.inherit(m, "RoleMenu")
    k = d.key
    r1 = ["CliApp", "AppServices"]
    r2 = ["LoginMenu", "RoleMenu", "Session"]
    r3 = ["AuthService", "Console", "AdminMenu", "FacultyMenu", "StudentMenu"]
    for r in (r1, r2, r3):
        d.raw.append('{rank=same; ' + " ".join(k(x) for x in r) + '}')
        d.raw.append(" -> ".join(k(x) for x in r) + ' [style=invis];')
    return d

# ---------------- Desktop app (UARMSApp, Windows Forms) ----------------
T = "TextBox"

def tree(d, parent, children, jid):
    """Inheritance drawn as one hollow triangle with branches (shared target style)."""
    d.raw.append(f'{jid} [shape=point width=0.02 height=0.02 color="#374151" label=""];')
    d.raw.append(f'{d.key(parent)} -> {jid} [dir=back arrowtail=onormal arrowsize=1.3 color="#374151"];')
    for c in children:
        d.raw.append(f'{jid} -> {d.key(c)} [dir=none color="#374151"];')

def form_classes(d):
    d.cls("LoginForm", "ui", [f"- username_: {T}", f"- password_: {T}", "- message_: Label"],
          ["+ LoginForm()", "- OnSignIn(sender, e): void"])
    d.cls("FirstRunForm", "ui", [f"- first_: {T}", f"- last_: {T}", f"- preferred_: {T}", f"- jobTitle_: {T}",
                                 f"- unit_: {T}", f"- password_: {T}", f"- again_: {T}"],
          ["+ FirstRunForm()", "- OnCreate(sender, e): void"])
    d.cls("ChangePasswordForm", "ui", [f"- current_: {T}", f"- next_: {T}", f"- again_: {T}"],
          ["+ ChangePasswordForm(forced)", "- OnSave(sender, e): void"])
    d.cls("ProfileForm", "ui", ["- fields_: FieldPanel", f"- phone_: {T}", f"- address_: {T}", f"- email_: {T}"],
          ["+ ProfileForm()", "_- IdOrDash(id): String", "- AddPersonRows(person): void",
           "- OnSave(sender, e): void"])
    d.cls("PlaceholderForm", "ui", [], ["+ PlaceholderForm(title, owner)"], note="'coming soon' screen")
    d.cls("DashboardForm", "ui", ["- tiles_: FlowLayoutPanel", "- titles_: Dictionary<String, String>",
                                  "- loggedOut_: bool", "+ LoggedOut: bool {readOnly}"],
          ["+ AddSection(name): void", "+ AddTile(key, title, description): void", "+ TitleOf(key): String",
           "# DashboardForm(title)", "# Finish(): void", "/# BuildTiles(): void", "/# OpenTile(key): bool",
           "# ShowSystemInfo(): void", "- OnTileClick(sender, e): void"], abstract=True)
    for n in ["AdminDashboard", "FacultyDashboard", "StudentDashboard"]:
        d.cls(n, "ui", [], [f"+ {n}()", "# BuildTiles(): void", "# OpenTile(key): bool"])

def gui():
    """Figure 14: the windows (forms) and how they inherit."""
    d = Diagram("fig14_gui_forms", rankdir="TB", nodesep=0.3, ranksep=0.45)
    form_classes(d)
    d.cls("FieldPanel", "ui", ["- rows_: int"],
          ["+ FieldPanel()", "+ AddRow(caption, input): void", "+ AddText(caption): TextBox",
           "+ AddPassword(caption): TextBox", "+ AddInfo(caption, value): Label",
           "+ AddChoice(caption, options): ComboBox", "+ AddNumber(caption, min, max, value): NumericUpDown",
           "+ AddNote(text): void"], note="label and input rows for a form")
    d.cls("Form", "ext", [], [], stub=True, note="System::Windows::Forms")
    d.cls("TableLayoutPanel", "ext", [], [], stub=True, note="System::Windows::Forms")
    tree(d, "Form", ["LoginForm", "FirstRunForm", "DashboardForm", "ChangePasswordForm", "PlaceholderForm",
                     "ProfileForm"], "jForm")
    tree(d, "DashboardForm", ["AdminDashboard", "FacultyDashboard", "StudentDashboard"], "jDash")
    d.inherit("FieldPanel", "TableLayoutPanel")
    d.compose("ProfileForm", "FieldPanel", "1")
    k = d.key
    r = ["LoginForm", "FirstRunForm", "DashboardForm", "ChangePasswordForm", "PlaceholderForm", "ProfileForm"]
    d.raw.append('{rank=same; ' + " ".join(k(x) for x in r) + '}')
    d.raw.append(" -> ".join(k(x) for x in r) + ' [style=invis];')
    d.raw.append(f'{{rank=same; {k("Form")}; {k("TableLayoutPanel")}}}')
    d.raw.append(f'{k("Form")} -> {k("TableLayoutPanel")} [style=invis minlen=6];')
    return d

def gui_flow():
    """Figure 15: who opens which window, plus the shared helpers."""
    d = Diagram("fig15_gui_flow", rankdir="TB", nodesep=0.35, ranksep=0.7)
    d.cls("Program", "ui", [],
          ["_- MakeDashboard(role): DashboardForm", "_- SignIn(): bool", "_- RunApp(): void",
           "_+ main(args): int"], st="utility", note="free functions in main.cpp")
    d.cls("AppState", "ui", ["_- services_: AppServices*", "_- session_: Session", "_- loggedIn_: bool"],
          ["_+ setServices(services): void", "_+ services(): AppServices&", "_+ setSession(session): void",
           "_+ session(): Session&", "_+ loggedIn(): bool", "_+ logout(): void"],
          st="utility", note="who is logged in, shared by every form")
    d.cls("Theme", "ui", [],
          ["_+ Brand(): Color", "_+ BrandLight(): Color", "_+ Surface(): Color", "_+ Muted(): Color",
           "_+ Body(): Font", "_+ Bold(): Font", "_+ Title(): Font", "_+ Small(): Font",
           "_+ MakeHeader(title, subtitle): Panel", "_+ MakeButton(text, primary): Button",
           "_+ MakeButtonBar(): FlowLayoutPanel", "_+ SetupDialog(form, title, width, height): void"],
          st="utility", note="colours, fonts and ready-made controls")
    d.cls("Ui", "ui", [],
          ["_+ Info(owner, message): void", "_+ Warn(owner, message): void", "_+ Error(owner, message): void",
           "_+ Confirm(owner, message): bool", "_+ Open(owner, form): void",
           "~free helpers in Ui.h:", "+ ToStd(text): string", "+ ToManaged(text): String",
           "+ OrDash(text): String", "+ Field(box): string"], st="utility", note="message boxes and text helpers")
    for n in ["PeopleScreens", "AcademicsScreens", "RecordsScreens"]:
        d.cls(n, "ui", [], ["_+ AddAdminTiles(d): void", "_+ AddFacultyTiles(d): void",
                            "_+ AddStudentTiles(d): void", "_+ Open(d, key): bool"], st="utility")
    for n in ["LoginForm", "FirstRunForm", "DashboardForm", "ChangePasswordForm", "ProfileForm",
              "PlaceholderForm", "AdminDashboard", "FacultyDashboard", "StudentDashboard"]:
        d.cls(n, "ui", [], [], stub=True, note="see Figure 14")
    d.cls("AppServices", "data", [], [], stub=True, note="see Figure 8")
    d.cls("Session", "common", [], [], stub=True, note="see Figure 4")
    d.cluster("mods", "Module screens: one per module (people, academics, records)", "ui",
              ["PeopleScreens", "AcademicsScreens", "RecordsScreens"])
    d.dep("Program", "FirstRunForm", "create")
    d.dep("Program", "LoginForm", "create")
    d.dep("Program", "DashboardForm", "create")
    d.dep("DashboardForm", "ProfileForm", "create")
    d.dep("DashboardForm", "ChangePasswordForm", "create")
    d.dep("DashboardForm", "PlaceholderForm", "create")
    d.dep("Program", "AppState", "use")
    d.assoc("AppState", "AppServices", "points to", None, "0..1", nav=True)
    d.compose("AppState", "Session", "1", "holds")
    for n in ["AdminDashboard", "FacultyDashboard", "StudentDashboard"]:
        d.edges.append((d.key(n), d.key("AcademicsScreens"),
                        dict(style="dashed", arrowhead="vee", lhead="cluster_mods", label="&#171;use&#187;")))
    d.edges.append((d.key("PeopleScreens"), d.key("PlaceholderForm"),
                    dict(style="dashed", arrowhead="vee", ltail="cluster_mods", label="&#171;create&#187;")))
    note(d, "note_shared", "Every form uses AppState, Theme and Ui.\\nThose lines are left out\\nto keep the figure readable.",
         ["AppState", "Theme", "Ui"])
    k = d.key
    rows = [["AdminDashboard", "FacultyDashboard", "StudentDashboard", "Program"],
            ["PeopleScreens", "AcademicsScreens", "RecordsScreens", "DashboardForm", "LoginForm", "FirstRunForm", "AppState"],
            ["ChangePasswordForm", "ProfileForm", "PlaceholderForm", "Session", "AppServices"],
            ["Theme", "Ui"]]
    for r in rows:
        d.raw.append('{rank=same; ' + " ".join(k(x) for x in r) + '}')
    d.raw.append('{rank=same; note_shared; ' + k("Session") + '}')
    d.raw.append(f'{k("PeopleScreens")} -> {k("AcademicsScreens")} -> {k("RecordsScreens")} [style=invis];')
    d.raw.append(f'{k("ChangePasswordForm")} -> {k("ProfileForm")} -> {k("PlaceholderForm")} [style=invis];')
    return d

if __name__ == "__main__":
    import sys
    for f in [cli]:
        f().render(sys.argv[1])
