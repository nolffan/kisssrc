#!/usr/bin/env python3
"""inlineaudit.py -- the functions that we wrote, but that our compiler expands
in their callers.

    python3 progress/inlineaudit.py [object|cshell|d3d ...]   write progress/inlined.csv
    python3 progress/inlineaudit.py --check               compare it, write nothing

The retail compiler kept a copy of some small functions. Our build has the
same functions, but each call is expanded, so there is no copy to compare.
This tool makes the copy. progress/inline-<image>.txt has one line for each
function:

    File: statement;

The tool adds the statements to a copy of File.cpp (Emit() takes the address
of a function; `Emit(new T)` calls a constructor), compiles the copy with the
usual flags, and compares each function of the object file with each function
of the retail image that has no counterpart (out/progress/functions.csv).
Only the operands that the linker fills in are not compared. A function that
is equal goes to inlined.csv. The scoreboard then gives it the status
`inlined`: written, and proven by this copy, but not in our image.

It needs the usual build (the .obj.cmd files) and `make progress`.
"""
import collections, csv, os, struct, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
sys.path[:0] = [os.path.join(ROOT, "progress"), os.path.join(ROOT, "ext/tools")]
import targets  # noqa: E402

IMAGES = {"cshell": ("game/ClientShellDLL", "cshell.dll"),
          "d3d": ("engine/d3d", "d3d.ren"),
          "object": ("game/ObjectDLL", "object.lto")}
OUT = "progress/inlined.csv"
MIN_FIXED = 9           # with fewer compared bytes, our source must also give the address
HEAD = "#define private public\n#define protected public\n"
TAIL = """
template<class T> void Emit(T p);
template<class T> void EmitClass(T *p) {delete[] p; Emit(new T[2]);}
#pragma inline_depth(0)
void EmitAll()
{
%s
}
#pragma inline_depth()
"""


def stubs(kind):
    files = collections.OrderedDict()
    for line in open("progress/inline-%s.txt" % kind):
        line = line.strip()
        if line and not line.startswith("#"):
            f, _, code = line.partition(": ")
            files.setdefault(f, []).append(code)
    return files


def compile_copies(kind, files):
    """Compile the copies in one container. Gives the directory of the .obj."""
    proj = IMAGES[kind][0]
    base = "out/inline/" + kind
    top = proj.split("/")[0]
    os.makedirs(base + "/" + top, exist_ok=True)
    subprocess.run(["rsync", "-a", "--delete", "--exclude=Release", "--exclude=*.obj",
                    "src/%s/" % top, "%s/%s/" % (base, top)], check=True)
    for name in os.listdir("src"):
        if name != top and not os.path.lexists(base + "/" + name):
            os.symlink("/repo/src/" + name, base + "/" + name)
    # Two containers must not use one Wine prefix at the same time: the names
    # of the temporary files of the compilers are then equal.
    if not os.path.isdir("out/inline/wine"):
        subprocess.run(["cp", "-a", "out/wine-build", "out/inline/wine"], check=True)
    rel = "%s/%s/Release" % (base, proj)
    os.makedirs(rel, exist_ok=True)
    jobs = ["i=0"]
    for f, code in files.items():
        text = open("src/%s/%s.cpp" % (proj, f), newline="", encoding="latin-1").read()
        with open("%s/%s/%s.cpp" % (base, proj, f), "w", newline="", encoding="latin-1") as out:
            out.write(HEAD + text + TAIL % "\n".join("\t" + c for c in code))
        obj = "%s/%s.obj" % (rel, f)
        if os.path.exists(obj):
            os.unlink(obj)
        cmd = open("src/%s/Release/%s.obj.cmd" % (proj, f)).read().strip()
        cmd = cmd.replace("/repo/out/wine-build", "/repo/out/inline/wine").replace(ROOT, "/repo").replace("cd src/" + proj, "cd /repo/%s/%s" % (base, proj))
        jobs.append("( %s ) > /repo/%s/%s.log 2>&1 &\ni=$((i+1)); [ $((i%%8)) = 0 ] && wait" % (cmd, base, f))
    with open(base + "/jobs.sh", "w") as out:
        out.write("\n".join(jobs) + "\nwait\n")
    subprocess.run(["docker", "run", "--rm", "--init", "-u", "%d:%d" % (os.getuid(), os.getgid()),
                    "-e", "HOME=/tmp/home", "-v", ROOT + ":/repo", "-w", "/repo", "kisssrc-build",
                    "bash", base + "/jobs.sh"], capture_output=True)
    bad = [f for f in files if not os.path.exists("%s/%s.obj" % (rel, f))]
    for f in bad:
        print("FAIL: %s does not compile:\n%s" % (f, open("%s/%s.log" % (base, f)).read()[-600:]))
    return rel, bad


def functions(path):
    """(name, code, the offsets of the relocations) for each function of an object file"""
    b = open(path, "rb").read()
    table, count = struct.unpack_from("<II", b, 8)
    strings = table + 18 * count
    syms = collections.defaultdict(list)
    i = 0
    while i < count:
        q = table + 18 * i
        n = b[q:q + 8]
        if n[:4] == b"\0\0\0\0":
            n = b[strings + struct.unpack_from("<I", n, 4)[0]:].split(b"\0", 1)[0]
        value, sec, typ, _cls, aux = struct.unpack_from("<IhHBB", b, q + 8)
        if sec > 0 and typ == 0x20:
            syms[sec].append((value, n.rstrip(b"\0").decode("latin-1")))
        i += 1 + aux
    for sec, names in syms.items():
        size, raw, rels, _, nrel = struct.unpack_from("<IIIIH", b, 20 + 40 * (sec - 1) + 16)
        rel = [struct.unpack_from("<I", b, rels + 10 * j)[0] for j in range(nrel)]
        names.sort()
        for j, (v, n) in enumerate(names):
            end = names[j + 1][0] if j + 1 < len(names) else size
            code = b[raw + v:raw + end].rstrip(b"\x90\xcc")
            yield n, code, [x - v for x in rel if v <= x < v + len(code)]


class Image:
    def __init__(self, path):
        d = self.d = open(path, "rb").read()
        o, = struct.unpack_from("<I", d, 60)
        n, = struct.unpack_from("<H", d, o + 6)
        opt, = struct.unpack_from("<H", d, o + 20)
        self.base, = struct.unpack_from("<I", d, o + 52)
        self.sections = [struct.unpack_from("<IIII", d, o + 24 + opt + 40 * i + 8) for i in range(n)]

    def read(self, addr, size):
        for _vs, va, rs, raw in self.sections:
            if va <= addr - self.base < va + rs:
                return self.d[raw + addr - self.base - va:][:size]
        return b""


def equal(image, addr, size, code, rel, cited):
    if len(code) != size or not cited and len(code) - 4 * len(rel) < MIN_FIXED:
        return False
    a, b = bytearray(code), bytearray(image.read(addr, size))
    for x in rel:
        a[x:x + 4] = b[x:x + 4] = b"\0" * 4
    return a == b


def cited(own, name, addr):
    """The comment of the declaration in our source gives this address. (The
    copy has no private members, so only the name and the class count.)"""
    return any(a == addr and name.startswith(k) for k, a in own.items())


def audit(kind):
    label = IMAGES[kind][1]
    files = stubs(kind)
    rel, bad = compile_copies(kind, files)
    image = Image("out/reference/" + label)
    want = {int(r[1][4:], 16): int(r[2]) for r in csv.reader(open("out/progress/functions.csv"))
            if r[0] == label and r[3] in ("todo", "attempted", "inlined")}
    found = {}
    own = next(t for t in targets.TARGETS if t["label"] == label).get("own_symbols", {})
    for f in files:
        if f in bad:
            continue
        for n, code, rels in functions("%s/%s.obj" % (rel, f)):
            if n.startswith("_$E") or "EmitAll" in n:
                continue
            for a, size in want.items():
                if a not in found and equal(image, a, size, code, rels, cited(own, n, a)):
                    found[a] = (size, "%s.obj:%s" % (f, n))
    rows = [(label, "0x%08x" % a, size, n) for a, (size, n) in sorted(found.items())]
    print("%s: %d functions without a counterpart, %d are equal to a copy" % (label, len(want), len(rows)))
    for a in sorted(set(want) - set(found)):
        print("   no copy: 0x%08x %d" % (a, want[a]))
    return rows, bool(bad)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("-")] or sorted(IMAGES)
    known = []
    if os.path.exists(OUT):
        known = [tuple(r) for r in csv.reader(open(OUT))][1:]
    rows, bad = [r for r in known if r[0] not in [IMAGES[k][1] for k in args]], False
    for kind in args:
        got, failed = audit(kind)
        rows += [tuple(map(str, r)) for r in got]
        bad |= failed
    rows.sort()
    if "--check" in sys.argv:
        lost = sorted(set(known) - set(rows))
        for r in lost:
            print("FAIL: no longer equal:", *r)
        sys.exit(1 if lost or bad else 0)
    if bad:
        sys.exit(1)
    with open(OUT, "w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["image", "addr", "size", "ours"])
        w.writerows(rows)


if __name__ == "__main__":
    main()
