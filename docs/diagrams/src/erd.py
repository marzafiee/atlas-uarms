# Database diagram (ERD) for Atlas UARMS, read straight from the schema .sql files,
# so the picture always matches the real tables. Crow's foot notation, drawn with Graphviz.
import re, os, sys, subprocess, html

SCHEMA = sys.argv[1] if len(sys.argv) > 1 else "/data/uarms/final-schema/database"
OUT = sys.argv[2] if len(sys.argv) > 2 else "build"
FONT = "Arial"
FILES = ["01_people_schema.sql", "02_academics_schema.sql", "03_records_schema.sql"]
MOD = {"people": ("#4A78B5", "#DCE8F6", "#22487A"), "academics": ("#4C8C5A", "#DDEFE1", "#2D5E38"),
       "records": ("#C58A2E", "#F8E6C8", "#7A5216")}

def e(t): return html.escape(t, quote=False)

def strip_comments(sql):
    return re.sub(r"--[^\n]*", "", sql)

def parse():
    tables, order = {}, []
    for f in FILES:
        mod = f.split("_")[1]
        sql = strip_comments(open(os.path.join(SCHEMA, f)).read())
        for m in re.finditer(r"CREATE TABLE (\w+) \((.*?)\n\)\s*ENGINE", sql, re.S):
            name, body = m.group(1), m.group(2)
            t = dict(mod=mod, cols=[], pk=set(), uq=set(), fks=[], checks=[], uqs=[])
            # split body on commas at depth 0
            parts, depth, cur = [], 0, ""
            for ch in body:
                if ch == "(": depth += 1
                if ch == ")": depth -= 1
                if ch == "," and depth == 0:
                    parts.append(cur); cur = ""
                else:
                    cur += ch
            parts.append(cur)
            for p in parts:
                p = " ".join(p.split())
                if not p: continue
                up = p.upper()
                if re.match(r"(CONSTRAINT|PRIMARY KEY|UNIQUE|FOREIGN KEY|CHECK|INDEX|KEY)\b", up):
                    body2 = re.sub(r"^CONSTRAINT \w+ ", "", p, flags=re.I)
                    fk = re.match(r"FOREIGN KEY \((\w+)\) REFERENCES (\w+) \((\w+)\)(.*)", body2, re.I)
                    if fk:
                        t["fks"].append((fk.group(1), fk.group(2), fk.group(3)))
                    elif body2.upper().startswith("UNIQUE"):
                        cols = [c.strip() for c in re.search(r"\((.*?)\)", body2).group(1).split(",")]
                        t["uqs"].append(cols)
                        if len(cols) == 1: t["uq"].add(cols[0])
                    elif body2.upper().startswith("PRIMARY KEY"):
                        for c in re.search(r"\((.*?)\)", body2).group(1).split(","):
                            t["pk"].add(c.strip())
                    elif body2.upper().startswith("CHECK"):
                        t["checks"].append(body2[5:].strip())
                    continue
                cm = re.match(r"(\w+)\s+(\w+(?:\([^)]*\))?)(.*)", p)
                col, typ, rest = cm.group(1), cm.group(2), cm.group(3)
                R = rest.upper()
                if typ.upper().startswith("ENUM"):
                    vals = re.findall(r"'([^']*)'", typ)
                    typ = "ENUM(" + ", ".join(vals) + ")"
                if typ.upper().startswith("DECIMAL"): typ = typ.replace(" ", "")
                gen = "GENERATED" in R
                nullable = "NOT NULL" not in R and "PRIMARY KEY" not in R
                if "PRIMARY KEY" in R: t["pk"].add(col)
                if re.search(r"\bUNIQUE\b", R): t["uq"].add(col)
                t["cols"].append(dict(name=col, type=typ, null=nullable, gen=gen,
                                      auto="AUTO_INCREMENT" in R))
            tables[name] = t
            order.append(name)
        # ALTER TABLE ... ADD CONSTRAINT ... FOREIGN KEY
        for m in re.finditer(r"ALTER TABLE (\w+)\s+ADD CONSTRAINT \w+\s+FOREIGN KEY \((\w+)\) REFERENCES (\w+) \((\w+)\)", sql, re.S):
            tables[m.group(1)]["fks"].append((m.group(2), m.group(3), m.group(4)))
    return tables, order

def short_type(t):
    t = t.replace("VARCHAR", "VARCHAR").replace("DATETIME", "DATETIME")
    if t.startswith("ENUM(") and len(t) > 34:
        vals = t[5:-1].split(", ")
        t = "ENUM(" + ", ".join(vals[:3]) + ", ...)" if len(vals) > 3 else t
    return t

def label(name, t):
    border, head, dark = MOD[t["mod"]]
    fkcols = {c for c, _, _ in t["fks"]}
    rows = [f'<TR><TD COLSPAN="3" BGCOLOR="{head}" CELLPADDING="6"><B>{e(name)}</B></TD></TR>']
    cols = list(t["cols"])
    names = [c["name"] for c in cols]
    if "created_at" in names and "updated_at" in names:
        i = names.index("created_at")
        cols = [c for c in cols if c["name"] not in ("created_at", "updated_at")]
        cols.insert(i, dict(name="created_at, updated_at", type="DATETIME", null=False, gen=False, auto=False))
    for c in cols:
        keys = []
        if c["name"] in t["pk"]: keys.append("PK")
        if c["name"] in fkcols: keys.append("FK")
        if c["name"] in t["uq"] and c["name"] not in t["pk"]: keys.append("UQ")
        k = ",".join(keys)
        kk = f'<FONT POINT-SIZE="9" COLOR="{dark}"><B>{k}</B></FONT>' if k else " "
        nm = e(c["name"])
        if c["name"] in t["pk"]: nm = f"<B><U>{nm}</U></B>"
        elif c["name"] in fkcols: nm = f"<I>{nm}</I>"
        ty = e(short_type(c["type"]))
        extra = []
        if c["null"]: extra.append("null")
        if c["gen"]: extra.append("generated")
        if extra: ty += f' <FONT COLOR="#6B7280">({", ".join(extra)})</FONT>'
        port = f' PORT="{c["name"]}"'
        rows.append(f'<TR><TD ALIGN="LEFT" WIDTH="26">{kk}</TD>'
                    f'<TD ALIGN="LEFT"{port}>{nm}</TD><TD ALIGN="LEFT"><FONT POINT-SIZE="10">{ty}</FONT></TD></TR>')
    for u in t["uqs"]:
        if len(u) > 1:
            rows.append(f'<TR><TD COLSPAN="3" ALIGN="LEFT"><FONT POINT-SIZE="9" COLOR="{dark}">'
                        f'UNIQUE ({e(", ".join(u))})</FONT></TD></TR>')
    return (f'<<TABLE BORDER="1" CELLBORDER="0" CELLSPACING="0" CELLPADDING="2" COLOR="{border}" '
            f'BGCOLOR="#FFFFFF">' + "".join(rows) + '</TABLE>>')

def build():
    tables, order = parse()
    L = ['digraph erd {',
         f'  graph [rankdir=TB fontname="{FONT}" nodesep=0.22 ranksep=0.55 pad=0.3 splines=spline newrank=true];',
         f'  node [shape=plain fontname="{FONT}" fontsize=11];',
         f'  edge [fontname="{FONT}" fontsize=10 color="#374151" penwidth=1.2 arrowsize=0.9];']
    for n in order:
        L.append(f'  {n} [label={label(n, tables[n])}];')
    fk_count = 0
    for n in order:
        t = tables[n]
        for col, rt, rc in t["fks"]:
            fk_count += 1
            c = next(x for x in t["cols"] if x["name"] == col)
            unique = col in t["uq"] or (col in t["pk"] and len(t["pk"]) == 1)
            # child side: many (crow) or one (unique fk); zero allowed when nullable
            # Crow's foot: the mark next to each table says how many of THAT table match one row of the other.
            child = "teeodot" if unique else "crowodot"       # a parent row has 0..1 or 0..many child rows
            parent = "teeodot" if c["null"] else "teetee"     # a child row has 0..1 (nullable FK) or exactly 1 parent
            L.append(f'  {rt} -> {n} [dir=both arrowtail={parent} arrowhead={child} '
                     f'label=<<FONT POINT-SIZE="9" COLOR="#4B5563">{col}</FONT>>];')
    # tables matched by value range (no foreign key)
    L.append('  grade_scale -> grades [style=dashed color="#9CA3AF" dir=none '
             'label=<<FONT COLOR="#6B7280">score falls in min_score..max_score<BR/>(matched in v_student_grades, no FK)</FONT>>];')
    L.append('  degree_classes -> students [style=dashed color="#9CA3AF" dir=none '
             'label=<<FONT COLOR="#6B7280">GPA at least min_gpa<BR/>(matched in v_graduating_list, no FK)</FONT>>];')
    L.append('}')
    os.makedirs(OUT, exist_ok=True)
    p = os.path.join(OUT, "erd.dot")
    open(p, "w").write("\n".join(L))
    subprocess.run(["dot", "-Tsvg", p, "-o", os.path.join(OUT, "erd.svg")], check=True)
    subprocess.run(["dot", "-Tpng", "-Gdpi=150", p, "-o", os.path.join(OUT, "erd.png")], check=True)
    print(len(order), "tables,", fk_count, "foreign keys")
    return tables, order

if __name__ == "__main__":
    build()
