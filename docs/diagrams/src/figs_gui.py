# Figures 14 to 18: the Windows Forms app (UARMSApp), drawn from the real code on main.
from cd import Diagram

def note(d, nid, text, targets):
    d.raw.append(f'{nid} [shape=note style=filled fillcolor="#FFFBEA" color="#B9A15A" fontname="Arial" '
                 f'fontsize=10 margin="0.15,0.08" label="{text}"];')
    for t in targets:
        d.raw.append(f'{nid} -> {d.key(t)} [style=dashed arrowhead=none color="#B9A15A"];')

def junction(d, jid):
    d.raw.append(f'{jid} [shape=point width=0.02 height=0.02 color="#374151" label=""];')

def tree(d, parent, children, jid, parent_is_junction=False):
    """Inheritance drawn as one hollow triangle with branches."""
    junction(d, jid)
    if parent_is_junction:
        d.raw.append(f'{parent} -> {jid} [dir=none color="#374151"];')
    else:
        d.raw.append(f'{d.key(parent)} -> {jid} [dir=back arrowtail=onormal arrowsize=1.3 color="#374151"];')
    for c in children:
        d.raw.append(f'{jid} -> {d.key(c)} [dir=none color="#374151"];')

def same(d, names, chain=True):
    k = d.key
    d.raw.append('{rank=same; ' + " ".join(k(x) for x in names) + '}')
    if chain and len(names) > 1:
        d.raw.append(" -> ".join(k(x) for x in names) + ' [style=invis];')


def treeN(d, parent, rows, jid, at, extra=None):
    """Inheritance to several rows: one triangle and one trunk. The trunk passes
    each row (except the last) at position at[i]. extra[i]: (index, name) of a
    non child box to place in row i."""
    js = [f"{jid}{i}" for i in range(len(rows))]
    mids = [f"{jid}m{i}" for i in range(len(rows) - 1)]
    for j in js:
        junction(d, j)
    for m in mids:
        d.raw.append(f'{m} [shape=point width=0.015 height=0.015 color="#374151" label=""];')
    d.raw.append(f'{d.key(parent)} -> {js[0]} [dir=back arrowtail=onormal arrowsize=1.3 color="#374151"];')
    for i, row in enumerate(rows):
        for c in row:
            d.raw.append(f'{js[i]} -> {d.key(c)} [dir=none color="#374151"];')
        order = [d.key(x) for x in row]
        if extra and i in extra:
            idx, name = extra[i]
            order.insert(idx, d.key(name))
        if i < len(rows) - 1:
            d.raw.append(f'{js[i]} -> {mids[i]} [dir=none color="#374151" weight=30];')
            d.raw.append(f'{mids[i]} -> {js[i+1]} [dir=none color="#374151" weight=30];')
            order.insert(at[i], mids[i])
        d.raw.append('{rank=same; ' + " ".join(order) + '}')
        if len(order) > 1:
            d.raw.append(" -> ".join(order) + ' [style=invis];')

def tree2(d, parent, row1, row2, jid, at):
    treeN(d, parent, [row1, row2], jid, [at])

T = "TextBox"
EV = "(sender, e): void"

def app_form(d):
    d.cls("AppForm", "ui", ["# app_: AppServices*", "# session_: Session*"],
          ["+ AppForm(app, session, title, width, height, mainWindow)", "# OnKeyDown(e): void",
           "# BarRight(): int", "# BarButton(text, kind, right, click): RoundButton"],
          note="base of every window, in Ui.h")

# ---------------- Figure 14: the base window and the dialogs ----------------
def windows():
    d = Diagram("fig14_gui_windows", rankdir="TB", nodesep=0.16, ranksep=0.32)
    d.cls("Form", "ext", [], [], stub=True, note="System::Windows::Forms")
    d.cls("AppServices", "data", [], [], stub=True, note="see Figure 8")
    d.cls("Session", "common", [], [], stub=True, note="see Figure 4")
    app_form(d)
    d.cls("LoginForm", "ui", [f"- user_: {T}", f"- password_: {T}", "- error_: Label",
                              "+ Username: String {readOnly}"],
          ["+ LoginForm(app, session, username)", f"- SignIn{EV}", f"- Quit{EV}"])
    d.cls("FirstRunForm", "ui", [f"- first_: {T}", f"- last_: {T}", f"- password_: {T}", f"- again_: {T}", "...",
                                 "- rules_: PasswordRules", "+ CreatedUsername: String {readOnly}"],
          ["+ FirstRunForm(app)", f"- Create{EV}", f"- Cancel{EV}"])
    d.cls("ChangePasswordForm", "ui", [f"- old_: {T}", f"- new_: {T}", f"- again_: {T}",
                                       "- rules_: PasswordRules", "- error_: Label"],
          ["+ ChangePasswordForm(app, session, forced)", f"- Save{EV}", f"- Cancel{EV}"])
    d.cls("ProfileForm", "ui", [f"- phoneBox_: {T}", f"- addressBox_: {T}", f"- emailBox_: {T}",
                                "- rows_: List&lt;String&gt;".replace("&lt;", "<").replace("&gt;", ">")],
          ["+ ProfileForm(app, session)", "- Row(key, value): void", "- ProgrammeName(programmeId): String",
           f"- Save{EV}"])
    d.cls("DashboardForm", "ui", [], [], stub=True, note="abstract, see Figure 15")
    d.cls("CrudFormBase", "ui", [], [], stub=True, note="abstract, see Figure 16")
    d.cls("StudentEditor", "ui", ["- personId_: int", "- student_: Student*", f"- first_: {T}", f"- last_: {T}",
                                  "- programme_: ComboBox", "...", "- error_: Label"],
          ["+ StudentEditor(app, session, personId)", "+ ~StudentEditor()", "- IsEdit(): bool", "- Build(): void",
           "- ReadFields(): void", f"- Save{EV}", f"- Deactivate{EV}"],
          note="add (personId 0) or edit a student")
    d.cls("CreatedForm", "ui", ["- name_: String", "- rows_: array<String>", "- password_: String"],
          ["+ CreatedForm(kicker, name, rows, password)", f"- Copy{EV}", f"- DoneClick{EV}"],
          note="shows a new login once")
    d.cls("InputDialog", "ui", ["- col_: Column", "- error_: Label", "+ Saving: EventHandler {event}"],
          ["+ InputDialog(title, kicker, heading, lead, saveText)", "+ AddText(label, hint, value): TextBox",
           "+ AddChoice(label, hint, options): ComboBox", "+ AddNote(text): void", "+ Finish(): void",
           "+ ShowError(message): void", "+ Done(): void"],
          note="small add and edit dialog")
    d.cls("PlaceholderForm", "ui", None, ["+ PlaceholderForm(title, owner)", f"- Done{EV}"],
          note="'coming soon' screen")
    d.cls("ClassListForm", "ui", None, ["+ ClassListForm(app, session, courseCode)", f"- CloseClick{EV}"],
          note="students in one offering")
    d.cls("AppearanceForm", "ui", ["- changed_: EventHandler", "- focusMode_: int", "- focusMain_: int"],
          ["+ AppearanceForm(app, session, changed)", "- Build(): void",
           "- Choices(x, y, names, picked, click): array<RoundButton>", f"- ModeClick{EV}", f"- MainClick{EV}",
           "- Changed(): void", "- Redraw(): void", f"- DoneClick{EV}"],
          note="Light, Dark or Match Windows, and the main colour")
    d.cls("QuickJumpForm", "ui", ["- screens_: List<JumpItem>", "- people_: List<JumpItem>", "- query_: String",
                                  "- findPeople_: bool", "- search_: TextBox", "- list_: ListBox", "...",
                                  "+ Chosen: JumpItem {readOnly}"],
          ["+ QuickJumpForm(app, session, screens)", "# OnFormClosed(e): void", "- Query(): String",
           f"- Typed{EV}", f"- FindPeople{EV}", "- AddPerson(personId, name, initials, role, number, username, active): void",
           "_- Rank(item, query): int", "- Refill(): void", "- Step(delta): void", "- Choose(index): void",
           "- SearchKey(sender, e): void", "- DrawRow(sender, e): void", "..."],
          note="Ctrl+K: find a screen or a person")
    d.cls("JumpItem", "ui", ["+ Kind: JumpKind", "+ Title: String", "+ Sub: String", "+ Words: String",
                             "+ Target: Object", "+ Role: String", "+ Number: String", "+ Initials: String",
                             "+ Locked: bool", "+ Glyph: int"],
          ["_+ MakeHeading(text): JumpItem", "_+ MakeScreen(title, sub, more, target): JumpItem",
           "_+ MakePerson(name, initials, role, number, username, active, locked): JumpItem"],
          note="one row in the Quick jump list")
    d.enum("JumpKind", "ui", ["Heading", "Screen", "Person"])
    d.cls("TranscriptForm", "ui", ["- text_: String"],
          ["+ TranscriptForm(app, session, studentId)", f"- CloseClick{EV}", f"- CopyClick{EV}"],
          note="one student's transcript")
    d.cls("StatementForm", "ui", None, ["+ StatementForm(app, session, studentId)", f"- CloseClick{EV}"],
          note="one student's fee statement")
    d.inherit("AppForm", "Form")
    row1 = ["LoginForm", "FirstRunForm", "ChangePasswordForm", "DashboardForm", "CrudFormBase", "ProfileForm"]
    row2 = ["StudentEditor", "CreatedForm", "InputDialog", "PlaceholderForm", "ClassListForm", "AppearanceForm"]
    row3 = ["TranscriptForm", "StatementForm", "QuickJumpForm"]
    treeN(d, "AppForm", [row1, row2, row3], "jA", [3, 2])
    d.compose("QuickJumpForm", "JumpItem", "0..*", "screens and people")
    d.dep("JumpItem", "JumpKind", "use")
    d.raw.append(f'{{rank=same; {d.key("QuickJumpForm")}; {d.key("JumpItem")}; {d.key("JumpKind")}}}')
    d.raw.append(f'{d.key("QuickJumpForm")} -> {d.key("JumpItem")} -> {d.key("JumpKind")} [style=invis];')
    d.assoc("AppForm", "AppServices", None, None, "0..1", nav=True, constraint="false")
    d.assoc("AppForm", "Session", None, None, "0..1", nav=True, constraint="false")
    k = d.key
    same(d, ["Session", "AppForm", "AppServices"])
    return d

# ---------------- Figure 15: the dashboards ----------------
def dashboards():
    d = Diagram("fig15_gui_dashboards", rankdir="TB", nodesep=0.35, ranksep=0.5)
    d.cls("AppForm", "ui", [], [], stub=True, note="see Figure 14")
    d.cls("DashboardForm", "ui",
          ["# roleLabel_: String", "- logout_: bool = false", "- headerHeight_: int = 110", "- body_: Panel",
           "- tileTargets_: Dictionary<Control, Object>", "- soonOwners_: Dictionary<Control, String>",
           "- jumpScreens_: List<JumpItem>", "- tips_: ToolTip", "+ LogoutRequested: bool {readOnly}"],
          ["# DashboardForm(app, session, roleLabel, height)", "# OnKeyDown(e): void", "/# BuildBody(body, width): void",
           "# Tiles(body, x, y, width, heading, titles, subs, targets, owners): int",
           "# AddJump(title, sub, target): void", "# Clickable(control, target): void",
           "# Strip(body, width, initials, name, meta, chips, status, figs): Card",
           "# SignInsPanel(body, x, y): Card", "# MiniTable(parent, x, y, width, columns, weights, rows, emptyText): DataGridView",
           "# Open(target, personId): void", "# Open(target, personId, find): void", "# Rebuild(): void",
           "- BuildHeader(): void", "- QuickJump(): void", "- OpenAppearance(): void", "- Allowed(target): bool",
           f"- TileClick{EV}", f"- LogOut{EV}", "..."], abstract=True)
    d.enum("Go", "ui", ["Students", "Lecturers", "AdminStaff", "Accounts", "Departments", "Programmes", "Courses",
                        "Semesters", "Offerings", "Registrations", "Catalogue", "RegisterCourses", "MyClasses",
                        "Profile", "ChangePassword", "SystemInfo", "AuditLog", "Fees", "Transcripts",
                        "GraduatingList", "EnterGrades", "MyFees", "MyTranscript", "Appearance", "Soon"])
    d.cls("AdminDashboard", "ui", None,
          ["+ AdminDashboard(app, session)", "# BuildBody(body, width): void", "- Look(person, kind, tally): bool",
           "- AttentionRow(panel, item, y): int", f"- OpenPerson{EV}", "- Describe(entry, dot): String"])
    d.cls("FacultyDashboard", "ui", None,
          ["+ FacultyDashboard(app, session)", "# BuildBody(body, width): void", f"- OpenClasses{EV}"])
    d.cls("StudentDashboard", "ui", None,
          ["+ StudentDashboard(app, session)", "# BuildBody(body, width): void", f"- OpenRegister{EV}"])
    d.cls("Tally", "ui", ["+ Everyone: int", "+ WithLogin: int", "+ NoLogin: array<int>",
                          "+ Urgent: List<AttentionItem>", "+ Later: List<AttentionItem>"], ["+ Tally()"],
          note="nested in AdminDashboard")
    d.cls("AttentionItem", "ui", ["+ Dot: Color", "+ Title: String", "+ Text: String", "+ PersonId: int"],
          ["+ AttentionItem(dot, title, text, personId)"], note="nested in AdminDashboard")
    d.cls("Fig", "ui", [], [], stub=True, note="see Figure 17")
    d.inherit("DashboardForm", "AppForm")
    tree(d, "DashboardForm", ["AdminDashboard", "FacultyDashboard", "StudentDashboard"], "jD")
    d.dep("DashboardForm", "Go", "use")
    d.dep("DashboardForm", "Fig", "use")
    d.dep("AdminDashboard", "Tally", "create")
    d.compose("Tally", "AttentionItem", "0..*", "urgent and later")
    d.dep("AdminDashboard", "AttentionItem", "create")
    d.raw.append(f'{{rank=same; {d.key("Tally")}; {d.key("AttentionItem")}}}')
    note(d, "note_tm", "Template method: DashboardForm builds the header,\\nthen calls BuildBody(), which each role overrides.\\n"
         "A tile click, or a pick in Quick jump (Ctrl+K),\\ncalls Open(target) with a Go value.", ["DashboardForm"])
    d.raw.append(f'{{rank=same; {d.key("AppForm")}; note_tm}}')
    d.raw.append(f'{{rank=same; {d.key("DashboardForm")}; {d.key("Go")}}}')
    d.raw.append(f'{d.key("DashboardForm")} -> {d.key("Fig")} [style=invis];')
    same(d, ["AdminDashboard", "FacultyDashboard", "StudentDashboard"])
    return d

# ---------------- Figure 16: the list screens ----------------
LR = "# LoadRows(query, offset, limit): int"
def lists():
    d = Diagram("fig16_gui_lists", rankdir="TB", nodesep=0.16, ranksep=0.32)
    d.cls("AppForm", "ui", [], [], stub=True, note="see Figure 14")
    d.cls("InputDialog", "ui", [], [], stub=True, note="see Figure 14")
    d.cls("CrudFormBase", "ui",
          ["_+ PageSize: int = 25 {readOnly}", "# grid_: DataGridView", "# search_: TextBox", "# status_: Label",
           "- paged_: bool", "- offset_: int"],
          ["# CrudFormBase(app, session, title, kicker, heading, lead, searchHint, paged)",
           "/" + LR, "# SelectionChanged(): void", "# OpenRow(): void", "# Hint(): String",
           "# AddAction(text, kind, click): RoundButton", "# Reload(): void", "# SelectedId(): int",
           "# AddRow(tag, cells): DataGridViewRow", f"- NextPage{EV}", f"- PreviousPage{EV}"],
          abstract=True, note="search box, grid and Previous / Next, 25 rows a page")
    # people
    d.cls("StudentsForm", "ui", ["- programmes_: Dictionary<int, String>"],
          ["+ StudentsForm(app, session)", LR, "# SelectionChanged(): void", "# OpenRow(): void", "# Hint(): String",
           f"- Add{EV}", f"- Edit{EV}"])
    d.cls("StaffForm", "ui", ["- lecturers_: bool", "- departments_: Dictionary<int, String>", "- editing_: Faculty*"],
          ["+ StaffForm(app, session, lecturers)", LR, "# OpenRow(): void", "# Hint(): String",
           "- SwitchTo(lecturers): void", f"- Add{EV}", f"- SaveNew{EV}", "- EditLecturer(personId): void",
           f"- SaveEdit{EV}"], note="lecturers and admin staff")
    d.cls("AccountsForm", "ui", ["- rows_: Dictionary<int, AccountRow>", "- select_: int"],
          ["+ AccountsForm(app, session, selectPersonId)", LR, "# SelectionChanged(): void", "# Hint(): String",
           f"- CreateLogin{EV}", f"- Unlock{EV}", f"- Reset{EV}", "- ShowLogin(kicker, row, password): void"])
    d.cls("AccountRow", "ui", ["+ PersonId: int", "+ Number: String", "+ Name: String", "+ Role: String",
                               "+ Username: String", "+ HasLogin: bool", "+ Locked: bool", "+ MustChange: bool",
                               "+ IsMe: bool", "+ AccountId: int"], ["+ LoginText(): String"])
    # academics
    d.cls("DepartmentsForm", "ui", None, ["+ DepartmentsForm(app, session)", LR, f"- Add{EV}", f"- Save{EV}"])
    d.cls("ProgrammesForm", "ui", ["- departments_: Dictionary<int, String>"],
          ["+ ProgrammesForm(app, session)", LR, f"- Add{EV}", f"- Save{EV}", "- DepartmentId(): int"])
    d.cls("CoursesForm", "ui", ["- departments_: Dictionary<int, String>", "- active_: Dictionary<String, bool>",
                                "- editingId_: int"],
          ["+ CoursesForm(app, session)", LR, "# SelectionChanged(): void", "# OpenRow(): void", "# Hint(): String",
           f"- Add{EV}", f"- Edit{EV}", f"- Switch{EV}"])
    d.cls("SemestersForm", "ui", None,
          ["+ SemestersForm(app, session)", LR, "# SelectionChanged(): void", f"- Add{EV}", f"- Save{EV}",
           f"- MakeCurrent{EV}"])
    d.cls("OfferingsForm", "ui", ["- semester_: ComboBox"],
          ["+ OfferingsForm(app, session)", LR, "# SelectionChanged(): void", "# OpenRow(): void", "# Hint(): String",
           f"- Offer{EV}", f"- Assign{EV}", f"- Capacity{EV}", f"- Cancel{EV}", f"- ClassList{EV}"])
    d.cls("RegistrationsForm", "ui", ["- studentId_: int", "- student_: String", "- units_: double"],
          ["+ RegistrationsForm(app, session)", LR, "# SelectionChanged(): void", "# Hint(): String",
           f"- Register{EV}", f"- Drop{EV}"])
    d.cls("CatalogueForm", "ui", ["- canRegister_: bool", "- semester_: String", "- units_: double",
                                  "- mine_: List<String>"],
          ["+ CatalogueForm(app, session, canRegister)", LR, "# SelectionChanged(): void", "# Hint(): String",
           f"- Register{EV}", f"- Drop{EV}"], note="view only, or student registration")
    d.cls("MyClassesForm", "ui", None,
          ["+ MyClassesForm(app, session)", LR, "# SelectionChanged(): void", "# OpenRow(): void", "# Hint(): String",
           f"- Open{EV}"], note="a lecturer's classes")
    d.cls("AuditLogForm", "ui", None, ["+ AuditLogForm(app, session)", LR, "# Hint(): String"],
          note="who did what, newest first")
    # records
    d.cls("FeesForm", "ui", ["- payment_: RoundButton", "- charge_: RoundButton", "- statement_: RoundButton",
                             "- dialog_: InputDialog", "- semester_: ComboBox", "- method_: ComboBox",
                             "- amount_: TextBox", "..."],
          ["+ FeesForm(app, session)", LR, "# SelectionChanged(): void", "# OpenRow(): void", "# Hint(): String",
           "- PickSelected(): bool", f"- OpenStatement{EV}", f"- AddCharge{EV}", f"- SaveCharge{EV}",
           f"- RecordPayment{EV}", f"- SavePayment{EV}"], note="balances, charges and payments")
    d.cls("TranscriptsForm", "ui", ["- open_: RoundButton", "- programmes_: Dictionary<int, String>"],
          ["+ TranscriptsForm(app, session)", LR, "# SelectionChanged(): void", "# OpenRow(): void",
           "# Hint(): String", f"- OpenTranscript{EV}"])
    d.cls("GraduatingListForm", "ui", ["- open_: RoundButton", "- none_: Label"],
          ["+ GraduatingListForm(app, session)", LR, "# SelectionChanged(): void", "# OpenRow(): void",
           "# Hint(): String", f"- OpenTranscript{EV}"], note="students who meet the units")
    d.cls("EnterGradesForm", "ui", ["- course_: ComboBox", "- enter_: RoundButton", "- dialog_: InputDialog",
                                    "- score_: TextBox", "- preview_: Label", "- graded_: int", "..."],
          ["+ EnterGradesForm(app, session)", LR, "# SelectionChanged(): void", "# OpenRow(): void",
           "# Hint(): String", "- Code(): String", f"- CourseChanged{EV}", f"- EnterGrade{EV}",
           f"- ScoreTyped{EV}", f"- SaveGrade{EV}"], note="a lecturer's grade sheet")
    r1 = ["StudentsForm", "StaffForm", "AccountsForm", "AuditLogForm"]
    r2 = ["DepartmentsForm", "ProgrammesForm", "CoursesForm", "SemestersForm"]
    r3 = ["OfferingsForm", "RegistrationsForm", "CatalogueForm", "MyClassesForm"]
    r4 = ["FeesForm", "TranscriptsForm", "GraduatingListForm", "EnterGradesForm"]
    d.inherit("CrudFormBase", "AppForm")
    treeN(d, "CrudFormBase", [r1, r2, r3, r4], "jP", [2, 2, 2], extra={0: (3, "AccountRow")})
    d.compose("AccountsForm", "AccountRow", "0..*")
    d.dep("StaffForm", "InputDialog", "create")
    note(d, "note_pkg", "Row 1 is in forms/people, rows 2 and 3\\nin forms/academics, row 4 in forms/records.\\n"
         "Each one overrides LoadRows()\\nto fill the grid (template method).\\n"
         "Most screens create InputDialog to add\\nand edit. The records screens open\\n"
         "TranscriptForm and StatementForm (Figure 18).", ["CrudFormBase"])
    d.raw.append(f'{{rank=same; {d.key("AppForm")}; {d.key("InputDialog")}}}')
    d.raw.append(f'{{rank=same; {d.key("CrudFormBase")}; note_pkg}}')
    d.raw.append(f'{d.key("CrudFormBase")} -> note_pkg [style=invis];')
    d.raw.append(f'{d.key("InputDialog")} -> {d.key("AppForm")} [style=invis];')
    return d

# ---------------- Figure 17: the shared look (Ui.h) ----------------
def controls():
    d = Diagram("fig17_gui_controls", rankdir="TB", nodesep=0.16, ranksep=0.34)
    for n in ["Control", "Button", "Label", "Panel"]:
        d.cls(n, "ext", [], [], stub=True, note="System::Windows::Forms")
    d.cls("RoundButton", "ui", ["- kind_: Kind", "- hover_: bool"],
          ["+ RoundButton(text, kind)", "# OnPaint(e): void", "# OnMouseEnter(e): void", "# OnMouseLeave(e): void"])
    d.cls("LinkButton", "ui", None, ["+ LinkButton(text)"])
    d.cls("Card", "ui", ["- fill_: Color", "- border_: Color", "- radius_: int", "+ Fill: Color", "+ Border: Color"],
          ["+ Card()", "+ Card(fill, border, radius)", "# OnPaintBackground(e): void"], note="rounded panel")
    d.cls("Tile", "ui", ["- title_: String", "- sub_: String", "- number_: String", "- soon_: bool"],
          ["+ Tile(title, sub, soon)", "_+ Stat(kicker, number, sub): Tile", "# OnPaint(e): void",
           "# OnKeyDown(e): void"], note="dashboard tile")
    d.cls("Chip", "ui", ["- fill_: Color"], ["+ Chip(text, fill, fore)", "# OnPaint(e): void"])
    d.cls("Avatar", "ui", None, ["+ Avatar(initials)", "# OnPaint(e): void"])
    d.cls("Feed", "ui", ["- items_: List<FeedItem>", "+ Count: int {readOnly}"],
          ["+ Feed()", "+ Add(dot, text, when): void", "# OnPaint(e): void"], note="activity list")
    d.cls("FeedItem", "ui", ["+ Dot: Color", "+ Text: String", "+ When: String"], ["+ FeedItem(dot, text, when)"])
    d.cls("PasswordRules", "ui", ["- first_: TextBox", "- second_: TextBox"],
          ["+ PasswordRules(first, second)", "+ LongEnough(): bool", "+ Mixed(): bool", "+ Same(): bool",
           "+ Problem(): String", "# OnPaint(e): void"], note="live password checks")
    d.cls("Fig", "ui", ["- kicker_: String", "- number_: String", "- sub_: String", "- soon_: bool", "- bar_: double"],
          ["+ Fig(kicker, number, sub, soon, bar)", "# OnPaint(e): void"], note="in Dashboards.h")
    d.cls("DotLabel", "ui", ["- colour_: Color"], ["+ DotLabel(colour)", "# OnPaint(e): void"],
          note="nested in AdminDashboard")
    d.enum("Kind", "ui", ["Primary", "Secondary", "Danger", "Wide", "Small"])
    d.cls("Column", "ui", ["+ X: int", "+ Y: int", "+ Width: int", "- parent_: Control"],
          ["+ Column(parent, x, y, width)", "+ Kicker(text): Label", "+ Title(text): Label", "+ Lead(text): Label",
           "+ Field(label, value): TextBox", "+ FieldAt(label, hint, value, x, width, advance): TextBox",
           "+ ChoiceAt(label, hint, options, x, width, advance): ComboBox", "+ ErrorLine(): Label",
           "+ Gap(pixels): void"], note="places labels and boxes top to bottom")
    d.cls("Fonts", "ui", ["_- cache: Dictionary<String, Font>"], ["_+ Get(size, style): Font"], st="utility")
    d.cls("Native", "ui", None, ["_+ SendMessage(window, message, wParam, lParam): IntPtr"], st="utility",
          note="calls Windows for grey hint text")
    d.cls("Ui", "ui", None,
          ["+ Bg(): Color", "+ Ink(): Color", "+ Muted(): Color", "...", "+ F(size): Font", "+ B(size): Font",
           "+ S(text): String", "+ N(text): string", "+ Info(owner, text): void", "+ Warn(owner, text): void",
           "+ Ask(owner, text): bool", "+ SetCue(box, text): void", "+ MakeGrid(): DataGridView",
           "+ Columns(grid, names, weights): void", "+ Framed(grid): Card", "+ FitText(label, maxWidth): void"],
          st="utility", note="free functions in Ui.h")
    r1 = ["Tile", "Chip", "Avatar", "Feed"]
    r2 = ["PasswordRules", "Fig", "DotLabel"]
    tree2(d, "Control", r1, r2, "jC", 2)
    d.inherit("RoundButton", "Button")
    d.inherit("LinkButton", "Label")
    d.inherit("Card", "Panel")
    d.compose("Feed", "FeedItem", "0..*")
    d.dep("RoundButton", "Kind", "use")
    d.dep("Ui", "Fonts")
    d.dep("Ui", "Native")
    same(d, ["Control", "Button", "Label", "Panel"])
    d.raw.append('{rank=same; ' + " ".join(d.key(x) for x in r1 + ["RoundButton", "LinkButton", "Card"]) + '}')
    d.raw.append('{rank=same; ' + " ".join(d.key(x) for x in r2 + ["FeedItem", "Kind"]) + '}')
    same(d, ["Fonts", "Ui", "Native", "Column"])
    d.raw.append(f'{d.key("Fig")} -> {d.key("Ui")} [style=invis];')
    return d

# ---------------- Figure 18: which form opens which ----------------
def flow():
    d = Diagram("fig18_gui_flow", rankdir="TB", nodesep=0.3, ranksep=0.5)
    d.cls("main.cpp", "ui", None, ["- Connect(): AppServices*", "- DashboardFor(app, session): DashboardForm",
                                   "+ main(): int"], st="utility", note="free functions", nid="n_main")
    fig14 = ["FirstRunForm", "LoginForm", "ChangePasswordForm", "ProfileForm", "PlaceholderForm", "StudentEditor",
             "CreatedForm", "InputDialog", "ClassListForm", "AppearanceForm", "QuickJumpForm", "TranscriptForm",
             "StatementForm"]
    figs = {n: 14 for n in fig14}
    figs.update({"DashboardForm": 15, "AdminDashboard": 15, "FacultyDashboard": 15, "StudentDashboard": 15})
    top = ["FirstRunForm", "LoginForm", "ChangePasswordForm", "DashboardForm"]
    ppl1, ppl2 = ["StudentsForm", "StaffForm", "AuditLogForm"], ["AccountsForm", "ProfileForm"]
    ac1 = ["DepartmentsForm", "ProgrammesForm", "CoursesForm", "SemestersForm"]
    ac2 = ["OfferingsForm", "RegistrationsForm", "CatalogueForm", "MyClassesForm"]
    rec1, rec2 = ["TranscriptsForm", "FeesForm"], ["EnterGradesForm", "GraduatingListForm"]
    side1, side2 = ["PlaceholderForm"], ["AppearanceForm", "QuickJumpForm"]
    low = ["StudentEditor", "CreatedForm", "InputDialog", "ClassListForm", "TranscriptForm", "StatementForm"]
    for n in top + ppl1 + ppl2 + ac1 + ac2 + rec1 + rec2 + side1 + side2 + low:
        d.cls(n, "ui", [], [], stub=True, note=f"Figure {figs.get(n, 16)}")
    d.cluster("ppl", "People screens", "ui", ppl1 + ppl2)
    d.cluster("acad", "Academics screens", "ui", ac1 + ac2)
    d.cluster("rec", "Records screens", "ui", rec1 + rec2)
    def create(a, b, **kw):
        attrs = dict(style="dashed", arrowhead="vee", label="&#171;create&#187;")
        attrs.update(kw)
        d.edges.append(("n_main" if a == "main" else d.key(a), d.key(b), attrs))
    for n in top:
        create("main", n)
    d.cls("DashboardForm", "ui", [], [], stub=True, note="abstract, Figure 15")
    note(d, "note_dash", "main.cpp creates the dashboard\\nfor the role (Figure 15) and runs it\\n"
         "as a DashboardForm. Open(target)\\nin DashboardForm creates the screen\\nfor the tile or Quick jump pick.\\n"
         "My fees and My transcript open\\nStatementForm and TranscriptForm.", ["DashboardForm"])
    create("DashboardForm", "StaffForm", lhead="cluster_ppl")
    create("DashboardForm", "ProgrammesForm", lhead="cluster_acad")
    create("DashboardForm", "FeesForm", lhead="cluster_rec")
    create("DashboardForm", "PlaceholderForm")
    create("DashboardForm", "AppearanceForm")
    create("DashboardForm", "QuickJumpForm")
    create("DashboardForm", "ChangePasswordForm", constraint="false")
    create("StudentsForm", "StudentEditor")
    create("StudentEditor", "CreatedForm", constraint="false")
    create("StaffForm", "CreatedForm")
    create("AccountsForm", "CreatedForm")
    create("StaffForm", "InputDialog")
    create("DepartmentsForm", "InputDialog", ltail="cluster_acad")
    create("EnterGradesForm", "InputDialog", ltail="cluster_rec")
    create("OfferingsForm", "ClassListForm")
    create("MyClassesForm", "ClassListForm")
    create("TranscriptsForm", "TranscriptForm")
    create("GraduatingListForm", "TranscriptForm")
    create("FeesForm", "StatementForm")
    k = d.key
    d.raw.append('{rank=same; ' + " ".join(k(x) for x in top) + ' note_dash}')
    d.raw.append(" -> ".join(k(x) for x in top) + ' -> note_dash [style=invis];')
    for row in (ppl1, ppl2, ac1, ac2, rec1, rec2, side1 + ["AuditLogForm"], side2 + ["ProfileForm"]):
        d.raw.append('{rank=same; ' + " ".join(k(x) for x in row) + '}')
    for x, y in [("StudentsForm", "AccountsForm"), ("StaffForm", "ProfileForm"), ("DepartmentsForm", "OfferingsForm"),
                 ("ProgrammesForm", "RegistrationsForm"), ("CoursesForm", "CatalogueForm"),
                 ("SemestersForm", "MyClassesForm"), ("TranscriptsForm", "EnterGradesForm"),
                 ("FeesForm", "GraduatingListForm"), ("PlaceholderForm", "AppearanceForm")]:
        d.raw.append(f'{k(x)} -> {k(y)} [style=invis];')
    for row in (ppl1, ppl2, ac1, ac2, rec1, rec2, side2):
        d.raw.append(" -> ".join(k(x) for x in row) + ' [style=invis];')
    same(d, low)
    return d

if __name__ == "__main__":
    import sys
    for f in [windows, dashboards, lists, controls, flow]:
        f().render(sys.argv[1])
