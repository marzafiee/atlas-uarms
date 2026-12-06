# Builds the UML use case diagram for Atlas UARMS as an SVG file.
# Positions are set by hand so lines do not cross.
import math, html

FONT = "Arial, Helvetica, sans-serif"
HEAD = "'Trebuchet MS', Arial, sans-serif"
INK = "#1F2937"

MOD = {  # package: (fill, border, dark text)
    "people":    ("#EEF4FB", "#4A78B5", "#22487A"),
    "academics": ("#EEF7F0", "#4C8C5A", "#2D5E38"),
    "records":   ("#FDF5E9", "#C58A2E", "#7A5216"),
}

EW, EH = 240, 56          # ellipse size
COLX = {"L": 455, "C": 745, "R": 1035}
PITCH = 70

out = []
def add(s): out.append(s)

def text_lines(x, y, lines, size=13, weight="normal", anchor="middle", fill=INK, family=FONT, style="normal"):
    n = len(lines)
    lh = size * 1.22
    y0 = y - (n - 1) * lh / 2 + size * 0.36
    for i, t in enumerate(lines):
        add(f'<text x="{x:.1f}" y="{y0 + i*lh:.1f}" font-family="{family}" font-size="{size}" '
            f'font-weight="{weight}" font-style="{style}" text-anchor="{anchor}" fill="{fill}">{html.escape(t)}</text>')

UC = {}   # key: (x, y, module)
def usecase(key, col, y, label, mod):
    x = COLX[col]
    UC[key] = (x, y, mod)
    fill, border, dark = MOD[mod]
    add(f'<ellipse cx="{x}" cy="{y}" rx="{EW/2}" ry="{EH/2}" fill="#FFFFFF" stroke="{border}" stroke-width="1.6"/>')
    text_lines(x, y, label.split("|"), 14)

def ell_point(key, tx, ty):
    """Point on the ellipse edge in the direction of (tx, ty)."""
    x, y, _ = UC[key]
    dx, dy = tx - x, ty - y
    a, b = EW/2, EH/2
    t = 1.0 / math.sqrt((dx*dx)/(a*a) + (dy*dy)/(b*b))
    return x + dx*t, y + dy*t

ACT = {}
def actor(key, x, y, name):
    ACT[key] = (x, y)
    s = INK
    add(f'<g stroke="{s}" stroke-width="2" fill="none" stroke-linecap="round">'
        f'<circle cx="{x}" cy="{y-30}" r="11" fill="#FFFFFF"/>'
        f'<line x1="{x}" y1="{y-19}" x2="{x}" y2="{y+12}"/>'
        f'<line x1="{x-18}" y1="{y-8}" x2="{x+18}" y2="{y-8}"/>'
        f'<line x1="{x}" y1="{y+12}" x2="{x-14}" y2="{y+36}"/>'
        f'<line x1="{x}" y1="{y+12}" x2="{x+14}" y2="{y+36}"/></g>')
    text_lines(x, y + 54, [name], 14, "bold", family=HEAD)

def assoc(akey, ukey):
    ax, ay = ACT[akey]
    ux, uy, _ = UC[ukey]
    # start at the actor's side (hand height)
    sx = ax + (22 if ux > ax else -22)
    sy = ay - 8
    ex = ux - EW/2 if ux > ax else ux + EW/2
    ey = uy
    add(f'<line x1="{sx:.1f}" y1="{sy:.1f}" x2="{ex:.1f}" y2="{ey:.1f}" stroke="{INK}" stroke-width="1.3"/>')
    return (sx, sy, ex, ey)

def arrowhead(ex, ey, fx, fy, size=11):
    ang = math.atan2(ey - fy, ex - fx)
    p1 = (ex - size*math.cos(ang - 0.42), ey - size*math.sin(ang - 0.42))
    p2 = (ex - size*math.cos(ang + 0.42), ey - size*math.sin(ang + 0.42))
    add(f'<polyline points="{p1[0]:.1f},{p1[1]:.1f} {ex:.1f},{ey:.1f} {p2[0]:.1f},{p2[1]:.1f}" '
        f'fill="none" stroke="{INK}" stroke-width="1.3"/>')

def dep(src, dst, kind, lx=None, ly=None, guard=None, anchor="middle"):
    """include / extend arrow: dashed, open arrow head at dst."""
    sx0, sy0, _ = UC[src]
    dx0, dy0, _ = UC[dst]
    sx, sy = ell_point(src, dx0, dy0)
    ex, ey = ell_point(dst, sx0, sy0)
    add(f'<line x1="{sx:.1f}" y1="{sy:.1f}" x2="{ex:.1f}" y2="{ey:.1f}" stroke="{INK}" '
        f'stroke-width="1.3" stroke-dasharray="6 4"/>')
    arrowhead(ex, ey, sx, sy)
    if lx is None:
        lx, ly = (sx + ex) / 2, (sy + ey) / 2 - 7
    lines = ["\u00AB" + kind + "\u00BB"] + ([guard] if guard else [])
    for i, t in enumerate(lines):
        add(f'<text x="{lx:.1f}" y="{ly + i*14:.1f}" font-family="{FONT}" font-size="12.5" '
            f'font-style="{"normal" if i == 0 else "italic"}" text-anchor="{anchor}" fill="{INK}" '
            f'paint-order="stroke" stroke="#FFFFFF" stroke-width="4" stroke-linejoin="round">{html.escape(t)}</text>')

def note(cx, cy, w, lines, attach):
    h = 16 + 18 * len(lines)
    x0, y0 = cx - w/2, cy - h/2
    f = 12
    add(f'<path d="M{x0},{y0} h{w-12} l12,12 v{h-12} h-{w} z" fill="#FFFDF2" stroke="#6B7280" stroke-width="1.2"/>')
    add(f'<path d="M{x0+w-12},{y0} v12 h12" fill="none" stroke="#6B7280" stroke-width="1.2"/>')
    for i, t in enumerate(lines):
        add(f'<text x="{x0+12}" y="{y0+22+i*18}" font-family="{FONT}" font-size="13" fill="{INK}">{html.escape(t)}</text>')
    ax, ay = attach
    add(f'<line x1="{x0+w*0.62:.1f}" y1="{y0}" x2="{ax:.1f}" y2="{ay+3:.1f}" stroke="#6B7280" stroke-width="1.2" stroke-dasharray="3 3"/>')

def package(x0, y0, x1, y1, name, mod):
    fill, border, dark = MOD[mod]
    tabw = 14 + len(name) * 8.2
    add(f'<path d="M{x0},{y0} h{tabw:.0f} v-26 h-{tabw:.0f} z" fill="{fill}" stroke="{border}" stroke-width="1.6"/>')
    add(f'<rect x="{x0}" y="{y0}" width="{x1-x0}" height="{y1-y0}" fill="{fill}" stroke="{border}" stroke-width="1.6"/>')
    add(f'<text x="{x0+10}" y="{y0-8}" font-family="{HEAD}" font-size="14" font-weight="bold" fill="{dark}">{html.escape(name)}</text>')


LINES = []   # association segments, for the checker
def build(adm_dy=40, fac_dx=20):
    global out
    out = []
    UC.clear(); ACT.clear(); LINES.clear()
    W, H = 1400, 1572
    add(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}">')
    add(f'<rect width="{W}" height="{H}" fill="#FFFFFF"/>')
    BX0, BX1 = 295, 1195
    PX0, PX1 = 313, 1177
    BY0 = 16
    p0 = BY0 + 72; p1 = p0 + 24 + 8 * PITCH
    a0 = p1 + 50;  a1 = a0 + 24 + 6 * PITCH
    r0 = a1 + 50;  r1 = r0 + 24 + 4 * PITCH
    BY1 = r1 + 22
    add(f'<rect x="{BX0}" y="{BY0}" width="{BX1-BX0}" height="{BY1-BY0}" fill="#FFFFFF" stroke="{INK}" stroke-width="2"/>')
    add(f'<text x="{BX0+16}" y="{BY0+31}" font-family="{HEAD}" font-size="20" font-weight="bold" fill="{INK}">Atlas UARMS</text>')
    package(PX0, p0, PX1, p1, "People and security (Inez)", "people")
    package(PX0, a0, PX1, a1, "Academics (Suzie)", "academics")
    package(PX0, r0, PX1, r1, "Records (Favour)", "records")
    def row(top, i):
        return top + 24 + (i - 0.5) * PITCH
    P = lambda i: row(p0, i); A = lambda i: row(a0, i); R = lambda i: row(r0, i)

    usecase("setup", "L", P(1), "Set up the first admin|(first run only)", "people")
    usecase("mstud", "L", P(2), "Manage students", "people")
    usecase("mfac",  "L", P(3), "Manage faculty", "people")
    usecase("madm",  "L", P(4), "Manage admin staff", "people")
    usecase("clog",  "L", P(5), "Create login", "people")
    usecase("reset", "L", P(6), "Reset password", "people")
    usecase("unlock","L", P(7), "Unlock account", "people")
    usecase("audit", "L", P(8), "View audit log", "people")
    usecase("temp",  "C", P(5.5), "Issue temporary|password", "people")
    usecase("lock",  "C", P(1), "Lock account after|5 failed tries", "people")
    usecase("login", "R", P(1), "Log in", "people")
    usecase("logout","R", P(2), "Log out", "people")
    usecase("chpw",  "R", P(3), "Change password", "people")
    usecase("prof",  "R", P(4), "View my profile", "people")
    usecase("contact","R", P(5), "Edit my contact details", "people")

    usecase("dept",  "L", A(1), "Manage departments|and programmes", "academics")
    usecase("course","L", A(2), "Manage courses", "academics")
    usecase("sem",   "L", A(3), "Manage semesters|and offerings", "academics")
    usecase("lect",  "L", A(4), "Assign lecturer|to an offering", "academics")
    usecase("adddrop","L", A(5), "Add or drop a student's|registration", "academics")
    usecase("classes","L", A(6), "View my classes|and class lists", "academics")
    usecase("rules", "C", A(3), "Check seat and|semester rules", "academics")
    usecase("reg",   "R", A(1.5), "Register for courses", "academics")
    usecase("drop",  "R", A(3), "Drop a course", "academics")

    usecase("grades","L", R(1), "Enter and edit grades", "records")
    usecase("trans", "L", R(2), "View or print transcript", "records")
    usecase("glist", "L", R(3), "Generate graduating list", "records")
    usecase("fees",  "L", R(4), "Record fee charges|and payments", "records")
    usecase("gpa",   "C", R(3.3), "Calculate GPA|and degree class", "records")
    usecase("mygr",  "R", R(1), "View my grades and GPA", "records")
    usecase("mybal", "R", R(3.3), "View my fee balance", "records")

    yF = (a1 + r0) / 2 + 22
    actor("admin", 80, yF + adm_dy, "Admin")
    actor("faculty", 222 + fac_dx, yF, "Faculty")
    actor("user", 1290, P(3), "User")
    actor("student", 1300, (A(1.5) + R(3.3)) / 2 + 10, "Student")

    for k in ["setup","mstud","mfac","madm","clog","reset","unlock","audit",
              "dept","course","sem","lect","adddrop","trans","glist","fees"]:
        LINES.append(("admin", k, assoc("admin", k)))
    for k in ["login","logout","chpw","prof","contact"]:
        LINES.append(("user", k, assoc("user", k)))
    for k in ["classes","grades"]:
        LINES.append(("faculty", k, assoc("faculty", k)))
    for k in ["reg","drop","mygr","trans","mybal"]:
        LINES.append(("student", k, assoc("student", k)))

    dep("lock", "login", "extend", lx=(COLX["C"] + COLX["R"]) / 2, ly=P(1) - 9)
    note(COLX["C"] + 40, P(2.55), 236, ["Condition: the 5th wrong", "password in a row"],
         ((COLX["C"] + COLX["R"]) / 2, P(1)))
    dep("clog", "temp", "include")
    dep("reset", "temp", "include")
    dep("reg", "rules", "include")
    dep("drop", "rules", "include")
    dep("adddrop", "rules", "include")
    dep("trans", "gpa", "include")
    dep("glist", "gpa", "include")
    add('</svg>')
    return "\n".join(out), (W, H)

def build_generalization():
    global out
    out = []
    W, H = 470, 300
    add(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}">')
    add(f'<rect width="{W}" height="{H}" fill="#FFFFFF"/>')
    cx = W / 2
    actor("u", cx, 56, "User")
    xs = [80, cx, W - 80]
    cy = 222
    for k, x, n in zip(["a", "f", "s"], xs, ["Admin", "Faculty", "Student"]):
        actor(k, x, cy, n)
    tip, base, jy = 124, 140, 160
    add(f'<polygon points="{cx},{tip} {cx-10},{base} {cx+10},{base}" fill="#FFFFFF" stroke="{INK}" stroke-width="1.5"/>')
    add(f'<line x1="{cx}" y1="{base}" x2="{cx}" y2="{jy}" stroke="{INK}" stroke-width="1.5"/>')
    add(f'<line x1="{xs[0]}" y1="{jy}" x2="{xs[2]}" y2="{jy}" stroke="{INK}" stroke-width="1.5"/>')
    for x in xs:
        add(f'<line x1="{x}" y1="{jy}" x2="{x}" y2="{cy-45}" stroke="{INK}" stroke-width="1.5"/>')
    add('</svg>')
    return "\n".join(out), (W, H)

if __name__ == "__main__":
    import sys
    svg, _ = build()
    open(sys.argv[1] + "/usecase.svg", "w").write(svg)
    svg2, _ = build_generalization()
    open(sys.argv[1] + "/usecase_actors.svg", "w").write(svg2)
