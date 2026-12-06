# Figure 3: UML package diagram of the four Visual Studio projects, drawn by hand as SVG
# so the dependency arrows never cross.
import html
from PIL import ImageFont

FONT = "Arial, Helvetica, sans-serif"
INK = "#1F2937"
REG = ImageFont.truetype("/usr/share/fonts/msttcore/arial.ttf", 13)
BLD = ImageFont.truetype("/usr/share/fonts/msttcore/arialbd.ttf", 14)
MOD = {  # (project fill, border, folder fill, dark text)
    "ui":        ("#F0F8F7", "#2F8F86", "#D5EEEB", "#1D5E58"),
    "data":      ("#F7F3FC", "#7B5EA7", "#E7DDF4", "#4C3570"),
    "common":    ("#F5F6F8", "#6B7280", "#E5E7EB", "#374151"),
    "people":    ("#F2F7FC", "#4A78B5", "#DCE8F6", "#22487A"),
    "academics": ("#F2F9F4", "#4C8C5A", "#DDEFE1", "#2D5E38"),
    "records":   ("#FEF8EF", "#C58A2E", "#F8E6C8", "#7A5216"),
}
out = []
def add(s): out.append(s)
def esc(t): return html.escape(t, quote=False)

def text(x, y, t, size=13, weight="normal", fill=INK, anchor="start", style="normal"):
    add(f'<text x="{x:.1f}" y="{y:.1f}" font-family="{FONT}" font-size="{size}" font-weight="{weight}" '
        f'font-style="{style}" text-anchor="{anchor}" fill="{fill}">{esc(t)}</text>')

def wrap(items, maxw):
    """Comma list (or a plain sentence given as a str) wrapped to a pixel width."""
    sentence = isinstance(items, str)
    if sentence:
        items = items.split()
    lines, cur = [], ""
    for i, it in enumerate(items):
        piece = it + ("," if i < len(items) - 1 and not sentence else "")
        trial = (cur + " " + piece).strip()
        if REG.getlength(trial) <= maxw or not cur:
            cur = trial
        else:
            lines.append(cur); cur = piece
    if cur: lines.append(cur)
    return lines

def folder(x, y, w, title, fig, items, mod, h=None):
    """UML package (folder) symbol. Returns (x, y, w, h)."""
    _, border, fill, dark = MOD[mod]
    lines = wrap(items, w - 24)
    hh = h or (34 + 17 * len(lines) + 10)
    tw = min(90, w * 0.4)
    add(f'<rect x="{x}" y="{y-12}" width="{tw}" height="12" fill="{fill}" stroke="{border}" stroke-width="1.3"/>')
    add(f'<rect x="{x}" y="{y}" width="{w}" height="{hh}" fill="{fill}" stroke="{border}" stroke-width="1.3"/>')
    text(x + 12, y + 21, title, 14, "bold")
    if fig:
        text(x + 18 + BLD.getlength(title), y + 21, fig, 11, fill=dark)
    for i, l in enumerate(lines):
        text(x + 12, y + 42 + 17 * i, l)
    return (x, y, w, hh)

def row(y, specs):
    """specs: list of (x, w, title, fig, items, mod). All folders in a row get the same height."""
    n = max(len(wrap(sp[4], sp[1] - 24)) for sp in specs)
    h = 34 + 17 * n + 10
    for x, w, title, fig, items, mod in specs:
        folder(x, y, w, title, fig, items, mod, h=h)
    return h

def project(x, y, w, h, st, name, note, mod):
    pfill, border, _, dark = MOD[mod]
    add(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="4" fill="{pfill}" stroke="{border}" stroke-width="2"/>')
    text(x + 14, y + 20, f"\u00ab{st}\u00bb", 12, fill=dark)
    text(x + 14, y + 41, name, 19, "bold", fill=dark)
    text(x + 14 + ImageFont.truetype("/usr/share/fonts/msttcore/arialbd.ttf", 19).getlength(name) + 12, y + 41,
         note, 13, fill=dark, style="italic")

def arrow(points, label=None, lx=None, ly=None, anchor="start", color="#374151", dashed=True):
    d = "M " + " L ".join(f"{px:.1f} {py:.1f}" for px, py in points)
    dash = ' stroke-dasharray="7 5"' if dashed else ""
    add(f'<path d="{d}" fill="none" stroke="{color}" stroke-width="1.5"{dash} marker-end="url(#vee)"/>')
    if label:
        text(lx, ly, label, 12, anchor=anchor, fill="#111827")

W = 1640

# ---------- row 1: the two apps ----------
U = "\u00abuse\u00bb"
TOP = 20
fy1 = TOP + 72
h1 = row(fy1, [
    (40, 210, "main.cpp", "", "reads db.ini, builds AppServices, then runs CliApp", "ui"),
    (268, 292, "ui", "Figure 13", ["CliApp", "LoginMenu", "RoleMenu", "AdminMenu", "FacultyMenu",
                                    "StudentMenu", "Console"], "ui"),
    (640, 146, "main.cpp", "", "connects, shows sign in, then the dashboard for the role", "ui"),
    (796, 212, "forms/common", "Figures 14, 16, 17", ["AppForm", "CrudFormBase", "InputDialog", "LoginForm",
                                                      "FirstRunForm", "ChangePasswordForm", "Ui controls"], "ui"),
    (1018, 160, "forms", "Figure 15", ["DashboardForm", "AdminDashboard", "FacultyDashboard", "StudentDashboard",
                                        "PlaceholderForm"], "ui"),
    (1188, 190, "forms/people", "Figures 14, 16", ["StudentsForm", "StudentEditor", "StaffForm", "AccountsForm",
                                                  "CreatedForm", "ProfileForm"], "ui"),
    (1388, 218, "forms/academics", "Figure 16", ["DepartmentsForm", "ProgrammesForm", "CoursesForm",
                                                  "SemestersForm", "OfferingsForm", "RegistrationsForm",
                                                  "CatalogueForm", "MyClassesForm", "ClassListForm"], "ui")])
P1 = fy1 + h1 + 20 - TOP            # project box height
# draw project boxes first (behind), so collect folder output and re-insert after
body = out[:]; del out[:]
project(20, TOP, 560, P1, "executable", "UARMSCli", "console app", "ui")
project(620, TOP, 1000, P1, "executable", "UARMSApp", "desktop app (Windows Forms, C++/CLI)", "ui")
out.extend(body)
R1B = TOP + P1                      # bottom of row 1

# ---------- row 2: UARMSData and the database ----------
DY = R1B + 80
fy2 = DY + 92
mark = len(out)
h2 = row(fy2, [
    (150, 190, "AppServices", "Figure 8", "builds and owns every service and repository", "data"),
    (356, 180, "db", "Figure 7", ["Database", "Config", "Transaction", "Repository<T>", "SqlHelpers"], "data"),
    (552, 260, "people", "Figure 7", ["MySqlStudentRepository", "MySqlFacultyRepository",
                                      "MySqlAdminStaffRepository", "MySqlUserAccountRepository",
                                      "MySqlAuditLog", "Argon2PasswordHasher", "PersonRows"], "people"),
    (828, 260, "academics", "Figure 10", ["MySqlDepartmentRepository", "MySqlProgrammeRepository",
                                          "MySqlCourseRepository", "MySqlSemesterRepository",
                                          "MySqlOfferingRepository", "MySqlEnrollmentRepository"], "academics"),
    (1104, 206, "records", "Figure 12", ["MySqlGradeRepository", "MySqlFeeRepository"], "records")])
P2 = fy2 + h2 + 20 - DY
body = out[mark:]; del out[mark:]
project(130, DY, 1200, P2, "static library", "UARMSData", "the only project with SQL in it", "data")
text(144, DY + 62, "Talks to MySQL through MySQL Connector/C++. Hashes passwords with libsodium (Argon2id).",
     12, fill=MOD["data"][3])
out.extend(body)

# database cylinder, centred on the UARMSData box
cw, ch = 160, 170
cx, cy = 1395, DY + P2 / 2 - ch / 2
add(f'<path d="M{cx} {cy+14} L{cx} {cy+ch-14} A{cw/2} 14 0 0 0 {cx+cw} {cy+ch-14} L{cx+cw} {cy+14}" '
    f'fill="#EEF2FF" stroke="#4F46E5" stroke-width="1.6"/>')
add(f'<ellipse cx="{cx+cw/2}" cy="{cy+14}" rx="{cw/2}" ry="14" fill="#E0E7FF" stroke="#4F46E5" stroke-width="1.6"/>')
for i, (t, wgt, sz) in enumerate([("MySQL 8.4", "bold", 15), ("database: uarms", "bold", 14),
                                   ("18 tables, 4 views,", "normal", 13), ("4 triggers", "normal", 13),
                                   ("see the Database", "normal", 12), ("Diagram", "normal", 12)]):
    text(cx + cw / 2, cy + 50 + i * 19, t, sz, wgt, anchor="middle")
R2B = DY + P2

# ---------- row 3: UARMSCore ----------
CY = R2B + 80
fy3 = CY + 78
mark = len(out)
h3 = row(fy3, [
    (40, 330, "records", "Figures 11, 12", ["GradeScale", "Grade", "DegreeClass", "FeeCharge", "Payment",
                                            "TranscriptLine", "Transcript", "GraduateEntry", "GradingService",
                                            "FeeService", "TranscriptService", "GraduationService",
                                            "IGradeRepository", "IFeeRepository"], "records"),
    (440, 360, "academics", "Figures 9, 10", ["Department", "Programme", "Course", "Semester",
                                              "CourseOffering", "Enrollment", "RegistrationRules",
                                              "AcademicService", "RegistrationService",
                                              "IDepartmentRepository", "IProgrammeRepository",
                                              "ICourseRepository", "ISemesterRepository",
                                              "IOfferingRepository", "IEnrollmentRepository"], "academics"),
    (870, 360, "people", "Figures 5, 6", ["Person", "Student", "Faculty", "AdminStaff", "UserAccount",
                                          "Username", "AuthService", "PeopleService", "IStudentRepository",
                                          "IFacultyRepository", "IAdminStaffRepository",
                                          "IUserAccountRepository", "IAuditLog", "IPasswordHasher"], "people"),
    (1300, 300, "common", "Figure 4", ["Session", "AccessControl", "Role", "Permission", "Validation",
                                       "DateTime", "Exceptions"], "common")])
P3 = fy3 + h3 + 20 - CY
body = out[mark:]; del out[mark:]
project(20, CY, 1600, P3, "static library", "UARMSCore", "the rules: classes and services, no database code",
        "common")
out.extend(body)

# ---------- arrows ----------
arrow([(300, R1B), (300, DY)], U, 308, R1B + 45)
arrow([(900, R1B), (900, DY)], U, 908, R1B + 45)
arrow([(70, R1B), (70, CY)], U, 78, R2B + 45)                     # console app uses UARMSCore
arrow([(1600, R1B), (1600, CY)], U, 1592, R2B + 45, "end")        # desktop app uses UARMSCore
arrow([(730, R2B), (730, CY)], "\u00abimplements interfaces of\u00bb", 738, R2B + 45)
arrow([(1330, DY + P2 / 2), (cx, DY + P2 / 2)], "SQL", (1330 + cx) / 2, DY + P2 / 2 - 8, "middle")
for x1, x2 in [(370, 440), (800, 870), (1230, 1300)]:              # inside UARMSCore
    arrow([(x1, fy3 + h3 / 2), (x2, fy3 + h3 / 2)], U, (x1 + x2) / 2, fy3 + h3 / 2 - 8, "middle")
H = CY + P3 + 20
head = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}">',
        '<defs><marker id="vee" viewBox="0 0 12 12" refX="11" refY="6" markerWidth="12" markerHeight="12" orient="auto">'
        '<path d="M1 1 L11 6 L1 11" fill="none" stroke="#374151" stroke-width="1.6"/></marker></defs>',
        f'<rect width="{W}" height="{H}" fill="#FFFFFF"/>']
out[:0] = head
add('</svg>')
open(__import__("sys").argv[1] + "/fig03_overview.svg", "w").write("\n".join(out))
