# Small helper that turns class definitions into Graphviz (dot) UML class diagrams.
import html, subprocess, os

FONT = "Arial"
MOD = {  # module: (cluster fill, border, header fill, dark text)
    "common":    ("#F5F6F8", "#6B7280", "#E5E7EB", "#374151"),
    "people":    ("#F2F7FC", "#4A78B5", "#DCE8F6", "#22487A"),
    "academics": ("#F2F9F4", "#4C8C5A", "#DDEFE1", "#2D5E38"),
    "records":   ("#FEF8EF", "#C58A2E", "#F8E6C8", "#7A5216"),
    "data":      ("#F7F3FC", "#7B5EA7", "#E7DDF4", "#4C3570"),
    "ui":        ("#F0F8F7", "#2F8F86", "#D5EEEB", "#1D5E58"),
    "ext":       ("#FFFFFF", "#9CA3AF", "#F3F4F6", "#4B5563"),
}

def e(t):
    return html.escape(t, quote=False)

class Diagram:
    def __init__(self, name, rankdir="TB", nodesep=0.45, ranksep=0.6, extra=""):
        self.name = name
        self.rankdir = rankdir
        self.nodesep = nodesep
        self.ranksep = ranksep
        self.extra = extra
        self.nodes = {}      # id -> (module, label)
        self.clusters = []   # (id, title, module, [node ids], subclusters text)
        self.edges = []
        self.raw = []

    # ---------- classes ----------
    def cls(self, name, mod, attrs=(), ops=(), st=None, abstract=False, stub=False, note=None, nid=None):
        """attrs/ops: list of strings. Prefix '_' = static (underlined), '/' = abstract (italic)."""
        fill, border, head, dark = MOD[mod]
        nid = nid or self.key(name)
        top = ""
        if st:
            top += f'<FONT POINT-SIZE="10">&#171;{e(st)}&#187;</FONT><BR/>'
        nm = f'<B>{e(name)}</B>'
        if abstract or st == "interface":
            nm = f'<B><I>{e(name)}</I></B>'
        top += nm
        if note:
            top += f'<BR/><FONT POINT-SIZE="9" COLOR="{dark}">{e(note)}</FONT>'
        style = ' STYLE="dashed"' if stub else ""
        rows = [f'<TR><TD BGCOLOR="{head if not stub else "#FFFFFF"}" CELLPADDING="5">{top}</TD></TR>']
        if not stub:
            for comp in (attrs, ops):
                if comp is None:
                    continue
                rows.append("<HR/>")
                rows.append(self._compartment(comp, last=False))
        lab = (f'<<TABLE BORDER="1"{style} CELLBORDER="0" CELLSPACING="0" CELLPADDING="3" '
               f'COLOR="{border}" BGCOLOR="#FFFFFF">' + "".join(rows) + '</TABLE>>')
        self.nodes[nid] = (mod, lab)
        return nid

    def enum(self, name, mod, values, nid=None):
        return self.cls(name, mod, attrs=values, ops=None, st="enumeration", nid=nid)

    def _compartment(self, items, last):
        if items is None:
            return ""
        if not items:
            return '<TR><TD CELLPADDING="1"><FONT POINT-SIZE="4"> </FONT></TD></TR>'
        else:
            parts = []
            for it in items:
                t = it
                fmt = e
                if t.startswith("_"):
                    t = t[1:]
                    parts.append(f'<U>{e(t)}</U>')
                elif t.startswith("/"):
                    t = t[1:]
                    parts.append(f'<I>{e(t)}</I>')
                elif t.startswith("~"):   # comment line
                    parts.append(f'<FONT COLOR="#6B7280"><I>{e(t[1:])}</I></FONT>')
                else:
                    parts.append(e(t))
            body = '<BR ALIGN="LEFT"/>'.join(parts) + '<BR ALIGN="LEFT"/>'
        return (f'<TR><TD ALIGN="LEFT" BALIGN="LEFT" CELLPADDING="5">'
                f'<FONT POINT-SIZE="11">{body}</FONT></TD></TR>')

    @staticmethod
    def key(name):
        return "n_" + "".join(ch if ch.isalnum() else "_" for ch in name)

    def cluster(self, cid, title, mod, members, inner=None):
        self.clusters.append((cid, title, mod, members, inner or []))

    # ---------- relationships ----------
    def inherit(self, child, parent, label=None):
        a = dict(dir="back", arrowtail="onormal", arrowsize="1.3")
        if label: a["label"] = label
        self.edges.append((self.key(parent), self.key(child), a))

    def realize(self, impl, iface):
        self.edges.append((self.key(iface), self.key(impl), dict(dir="back", arrowtail="onormal", style="dashed", arrowsize="1.3")))

    def compose(self, owner, part, mult="1", label=None, owner_mult=None, diamond="diamond", **kw):
        a = dict(dir="both", arrowtail=diamond, arrowhead="vee", arrowsize="1.0")
        if mult: a["headlabel"] = mult
        if owner_mult: a["taillabel"] = owner_mult
        if label: a["label"] = label
        a.update(kw)
        self.edges.append((self.key(owner), self.key(part), a))

    def aggregate(self, owner, part, mult="1", label=None, **kw):
        self.compose(owner, part, mult, label, diamond="odiamond", **kw)

    def assoc(self, a_, b_, label=None, ma=None, mb=None, nav=False, **kw):
        a = dict(dir="forward" if nav else "none", arrowhead="vee" if nav else "none", arrowsize="1.0")
        if label: a["label"] = label
        if ma: a["taillabel"] = ma
        if mb: a["headlabel"] = mb
        a.update(kw)
        self.edges.append((self.key(a_), self.key(b_), a))

    def dep(self, a_, b_, label=None, **kw):
        a = dict(style="dashed", arrowhead="vee", arrowsize="1.0")
        if label: a["label"] = f"&#171;{label}&#187;"
        a.update(kw)
        self.edges.append((self.key(a_), self.key(b_), a))

    def invisible(self, a_, b_, **kw):
        a = dict(style="invis")
        a.update(kw)
        self.edges.append((self.key(a_), self.key(b_), a))

    # ---------- output ----------
    def dot(self):
        L = []
        L.append(f'digraph "{self.name}" {{')
        L.append(f'  graph [rankdir={self.rankdir} fontname="{FONT}" nodesep={self.nodesep} ranksep={self.ranksep} '
                 f'splines=spline pad=0.25 newrank=true compound=true {self.extra}];')
        L.append(f'  node [shape=plain fontname="{FONT}" fontsize=11];')
        L.append(f'  edge [fontname="{FONT}" fontsize=10 color="#374151" fontcolor="#1F2937" labeldistance=1.8 labelangle=35 penwidth=1.1];')
        placed = set()
        def emit_cluster(c, indent="  "):
            cid, title, mod, members, inner = c
            fill, border, head, dark = MOD[mod]
            L.append(f'{indent}subgraph cluster_{cid} {{')
            L.append(f'{indent}  label=<<B>{e(title)}</B>> labeljust=l fontsize=13 fontcolor="{dark}" '
                     f'style="filled" fillcolor="{fill}" color="{border}" penwidth=1.4 margin=14;')
            for sub in inner:
                emit_cluster(sub, indent + "  ")
            for m in members:
                k = self.key(m) if not m.startswith("n_") else m
                if k in self.nodes:
                    L.append(f'{indent}  {k} [label={self.nodes[k][1]}];')
                    placed.add(k)
            L.append(f'{indent}}}')
        for c in self.clusters:
            emit_cluster(c)
        for k, (mod, lab) in self.nodes.items():
            if k not in placed:
                L.append(f'  {k} [label={lab}];')
        for r in self.raw:
            L.append("  " + r)
        for a_, b_, attrs in self.edges:
            parts = []
            for k, v in attrs.items():
                if k in ("label", "headlabel", "taillabel", "xlabel") and v and not v.startswith("<"):
                    v = v
                    parts.append(f'{k}="{v}"')
                else:
                    parts.append(f'{k}="{v}"' if not str(v).startswith("<") else f'{k}={v}')
            L.append(f'  {a_} -> {b_} [{" ".join(parts)}];')
        L.append("}")
        return "\n".join(L)

    def render(self, outdir):
        os.makedirs(outdir, exist_ok=True)
        dp = os.path.join(outdir, self.name + ".dot")
        open(dp, "w").write(self.dot())
        subprocess.run(["dot", "-Tsvg", dp, "-o", os.path.join(outdir, self.name + ".svg")], check=True)
        subprocess.run(["dot", "-Tpng", "-Gdpi=170", dp, "-o", os.path.join(outdir, self.name + ".png")], check=True)
        return dp
