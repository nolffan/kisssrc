"""What the scoreboard scores: the binaries of KISS Psycho Circus: The
Nightmare Child (Europe) at 1.13, and where each one's own code, and ours,
is.

ext/tools/progress.py and ext/tools/ratchet.py read this file and nothing
else about the project, so they know no binary by name: a binary is added
here, not in the tools. Plain data, with the evidence for every address
beside it.

TARGETS, one dict per shipped binary, in the README's order:

  label      the binary's name, as the README and functions.csv show it
  what       what it is, for the README
  kind       "image": scored function by function against the shipped
             image's code; "resources": a resource-only image
  shipped    the retail binary, copied by build/reference.sh
  stem       the prefix of its files here and in out/reference/
             (<stem>-functions.csv)
  built      our build of it: a path or glob under the repository, or None
             while it has no source. Its link is read from the response
             file beside it (<built>.rsp): every object and library of ours
             it names is scored, and its .map places our functions. A
             target without a build scores as all unwritten
  optional   True: a missing build is expected (no source yet)
  app        [(lo, hi)]: the image's own code -- everything the scoreboard
             counts. Above it is the C runtime (the static parts of
             libcmt.lib, and MFC's nafxcw.lib where it is linked, the
             import thunks): status `crt`, listed, not counted
  middleware [(lo, hi)]: third-party code linked inside `app`: status
             `middleware`, listed, not counted
  third_party  link inputs of ours (file names) that build `middleware`:
             left out of our side

The reconstruction tools (ext/tools/tgt.py) read the same entries: a tool
is given a target by label or stem (`client.exe`, `client`).

Where the binaries come from: the European disc, as its setup installs it,
with the 1.12 patch (kpcptch_UK_to_112.exe) and the 1.13 patch
(kpcptch_UK_112_to_113.exe) over it (build/discs.py). 1.13 replaced
client.exe, cshell.dll and object.lto (linked 2001-02-08..10); 1.12 the
rest of the engine and game binaries (linked 2000-08..09). cdaudio.dll
(2000-04) and DE_Msg.dll (2000-06) are the disc's.

How the ranges were found: `ext/tools/libscan.py <image> <lib>...` puts
each library's functions in the image. The libraries are those of the
toolchain the Rich header names (COMPILERS.md): msvc-6.00-8799's libcmt.lib
(C objects of build 8797, as the Rich headers of the 1.13 binaries count
them) for client.exe, cshell.dll and object.lto; msvc-6.00-8447's
libcmt.lib (its objects are 8168) and nafxcw.lib for the 1.12 binaries;
msvc-6.00-8168's libcmt.lib and nafxcw.lib for the 8168 ones. Every one of
these images links the C runtime statically. The image's own code ends
where the runtime's (or MFC's) first unique hit starts. Until a binary has
a link of ours, that boundary is "provisional", to be pinned from our .map
(which names the library of every function) once there is one, as
nolf2src did. No third-party library is placed inside `app` yet
(docs/PLAN.md, open questions).
"""

import glob
import os
import re
import struct


class SourceAddresses(dict):
    """The retail address of a symbol, from the comments of the game's source.

    Many functions of the game DLLs are copies of one pattern (Create,
    FromHandle, the destructors): their bytes agree but for the relocated
    operands, thus the scorer can pair a copy with the function of another
    class. Our headers give the address after the declaration of a method:

        virtual void    Update();       // 0x10005fd0

    and for the free functions after the declaration, or after the first line
    of the definition. This
    is only a preference: a pair needs bytes that agree. A name with two
    addresses in one class (an overload) gives no address. The source that
    the two DLLs share gives two addresses, `// 0x10005fd0, 0x20005fd0`:
    digit is the first digit of the addresses of this DLL.

    A destructor that the compiler makes has no declaration. A comment in the
    class gives its address:

        // ~BloodSpurtCreator: 0x20064660

    The destructor of a list (OwnerPtrList) has one copy for each type of
    item. Only the exception tables tell the class that uses a copy. The
    comment of the member gives the address:

        OwnerPtrList<AcidBall>  m_List;     // +0x04, ~: 0x2003df30
        typedef SfxObjectCreator<Leak, 200> LeakCreator;    // ~OwnerPtrList<Leak>: 0x20074720

    The compiler also makes the function that calls the destructor and frees
    the memory (??_G, ??_E). Its bytes are the same for all classes but for
    the address of the destructor. Thus the call in the retail image tells
    which class it is of (deleting, below).

    The class definitions of the game (ClassDef: the name, the parent, the
    flags, the constructor function, the destructor function) are data in the
    retail image. They give the address of Default<class>Constructor and
    Default<class>Destructor (class_functions, below).
    """

    def __init__(self, digit, image, *paths):
        dict.__init__(self)
        self.image = image
        self.deleting = self.classes = None
        self.ADDR = r"//\s*(?:0x[0-9a-f]{8}, )?(0x%s[0-9a-f]{7})\b" % digit
        roots = [os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", p) for p in paths]
        twice = set()

        def put(key, addr):
            if self.setdefault(key, addr) != addr:
                twice.add(key)

        for name in sorted(n for root in roots for e in ("/*.h", "/*.cpp") for n in glob.glob(root + e)):
            cls = None
            for line in open(name, encoding="latin-1"):
                m = re.match(r"class (\w+)\s*(:|$)", line)
                if m:
                    cls = m[1]
                elif line.startswith("};"):
                    cls = None
                m = re.match(r"\s*(?:DECLARE|IMPLEMENT)_GAMECLASS\((\w+)\).*" + self.ADDR, line)
                if m:
                    put("?FromHandle@%s@" % m[1], int(m[2], 16))
                    continue
                m = re.match(r"IMPLEMENT_FROMOBJECT\((\w+)\).*" + self.ADDR, line) or \
                    re.match(r"\w+\* (\w+)::FromObject\(.*" + self.ADDR, line)
                if m:
                    put("?FromObject@%s@" % m[1], int(m[2], 16))
                    continue
                m = re.match(r"\s*// ~(\w+): (0x%s[0-9a-f]{7})\b" % digit, line)
                if m and cls == m[1]:
                    put("??1%s@" % cls, int(m[2], 16))
                    continue
                m = re.match(r"\s*OwnerPtrList<(\w+)>.*, ~: (0x%s[0-9a-f]{7})\b" % digit, line) or \
                    re.search(r"// ~OwnerPtrList<(\w+)>: (0x%s[0-9a-f]{7})\b" % digit, line)
                if m:
                    put("??1?$OwnerPtrList@V%s@@" % m[1], int(m[2], 16))
                    continue
                m = re.search(r"(~?\w+)\(.*" + self.ADDR, line)
                if not m or line.lstrip().startswith("//"):
                    continue
                addr = int(m[2], 16)
                name_ = re.match(r"[^(]*?(~?\w+)\(", line)[1]
                if line[0] in "\t " and cls:
                    put("??1%s@" % cls if name_[0] == "~" else
                        "??0%s@" % cls if name_ == cls else
                        "?%s@%s@" % (name_, cls), addr)
                elif line[0] not in "\t ":
                    m = re.search(r"(\w+) \*\w+\)", line)
                    if m and "::" not in line.split("(")[0]:
                        put("?%s@@ %s@" % (name_, m[1]), addr)
                    if line.startswith("static "):          # each file can have one
                        twice.add("?%s@@Y" % name_)
                        self.setdefault("?%s@@Y" % name_, addr)
                    elif "::" not in line.split("(")[0]:
                        put("?%s@@Y" % name_, addr)
        for key in twice:
            del self[key]

    def find_deleting(self):
        """The address of a destructor -> the function that calls it and frees
        the memory: push esi; mov esi,ecx; call X; test byte ptr [esp+8],1"""
        out = {}
        if os.path.exists(self.image):
            data = open(self.image, "rb").read()
            pe, = struct.unpack_from("<I", data, 60)
            size, = struct.unpack_from("<H", data, pe + 20)
            base, = struct.unpack_from("<I", data, pe + 52)
            va, raw_size, raw = struct.unpack_from("<III", data, pe + 24 + size + 12)
            text = data[raw:raw + raw_size]
            for m in re.finditer(rb"\x56\x8b\xf1\xe8(....)\xf6\x44\x24\x08\x01", text, re.S):
                call = base + va + m.start() + 8
                out.setdefault(call + struct.unpack("<i", m[1])[0], []).append(base + va + m.start())
        return {k: v[0] for k, v in out.items() if len(v) == 1}

    def class_functions(self):
        """Default<class>Constructor, Default<class>Destructor -> the address,
        from the class definitions in the data of the retail image."""
        out = {}
        if not os.path.exists(self.image):
            return out
        data = open(self.image, "rb").read()
        pe, = struct.unpack_from("<I", data, 60)
        count, = struct.unpack_from("<H", data, pe + 6)
        size, = struct.unpack_from("<H", data, pe + 20)
        base, = struct.unpack_from("<I", data, pe + 52)
        heads = [struct.unpack_from("<III", data, pe + 24 + size + 40 * i + 12) for i in range(count)]

        def offset(addr):
            for va, raw_size, raw in heads:
                if va <= addr - base < va + raw_size:
                    return raw + addr - base - va
            return None

        def in_text(addr):
            return heads[0][0] <= addr - base < heads[0][0] + heads[0][1]

        for va, raw_size, raw in heads[1:3]:            # .rdata, .data
            for at in range(raw, raw + raw_size - 20, 4):
                name, parent, flags, make, term = struct.unpack_from("<5I", data, at)
                if flags >= 0x10000 or not in_text(make) or not in_text(term):
                    continue
                if parent and (offset(parent) is None or in_text(parent)):
                    continue
                name = offset(name)
                m = name and re.match(rb"([A-Za-z_]\w*)\0", data[name:name + 64])
                if m:
                    out["?Default%sConstructor@@" % m[1].decode()] = make
                    out["?Default%sDestructor@@" % m[1].decode()] = term
        return out

    def get(self, symbol, default=None):
        m = re.match(r"\?Default\w+(Con|De)structor@@", symbol)
        if m:
            if self.classes is None:
                self.classes = self.class_functions()
            return self.classes.get(m[0], default)
        m = re.match(r"\?\?_[GE](\w+@)@", symbol)
        if m:
            if self.deleting is None:
                self.deleting = self.find_deleting()
            return self.deleting.get(dict.get(self, "??1" + m[1]), default)
        m = re.match(r"\?\?1\?\$OwnerPtrList@V\w+@@", symbol)
        if m:
            return dict.get(self, m[0], default)
        m = re.match(r"\?\?[01]\w+@|\?\w+@\w+@", symbol)
        if m:
            return dict.get(self, m[0], default)
        m = re.match(r"(\?\w+@@)Y.*PAV(\w+@)@@Z$", symbol)
        if m and "%s %s" % (m[1], m[2]) in self:
            return dict.get(self, "%s %s" % (m[1], m[2]))
        m = re.match(r"\?\w+@@Y", symbol)
        return dict.get(self, m[0], default) if m else default


REFERENCE = "out/reference"     # build/reference.sh writes it
OUT = "out/progress"            # each run's functions.csv and summary.json
DATA = "progress"               # the recorded baseline and the evidence
README = "progress/README.md"   # the file holding the progress table (ratchet.py)

# Every hex address cited in these source trees marks the address
# `attempted` in a target with `cites`.
CITED_SRC = []

# No prebuilt static library of the game's ships: every library is built
# from source and scored inside the binaries that link it.
LIBS = []
SHIPPED_LIB = None
SHIPPED_AS = {}
SHIPPED_ENV = None

# client.exe: the functions that call a destructor and free the memory are the
# same for many classes. The first slot of the vtable of the class gives the
# address: the vtables 0x1d38068, 0x1d380a4, 0x1d38274 and 0x1d38254.
VTABLE_DESTRUCTORS = {
    "??_G%s@@UAEPAXI@Z" % name: addr for name, addr in (
        ("CSoundInstance", 0x01d10730), ("CLocalSoundInstance", 0x01d11430),
        ("CVideoInst", 0x01d1a770), ("SmackVideoInst", 0x01d1a790))}

DRIVER_OBJS = set()

TARGETS = [
    # ---- the engine (LithTech 1.5) ---------------------------------------
    dict(label="client.exe", what="the engine", kind="image",
         shipped=REFERENCE + "/client.exe", stem="client",
         built="src/engine/client/Release/client.exe", optional=True,
         # 1.13 (2001-02-08). Two parts: the linker writes more import thunks
         # (0x1d1bad0) between them. Up to the thunks (0x1d1fe80: winmm,
         # DINPUT, DSOUND, ole32), which the linker writes. Then the data
         # formats of dinput.lib (0x1d1fea0: a table of 16-byte
         # elements), more import thunks, and libcmt.lib (8799's) from
         # fpinit.obj (0x1d2034c)
         app=[(0x01ca1000, 0x01d1bad0), (0x01d1bc40, 0x01d1fe80),
              (0x01d33b90, 0x01d34610)],
         own_symbols=VTABLE_DESTRUCTORS),
    dict(label="server.dll", what="the engine's server", kind="image",
         shipped=REFERENCE + "/server.dll", stem="server",
         built="src/engine/server/Release/server.dll", optional=True,
         # 1.12. Up to the import thunks (0x10032030), which the linker
         # writes. Then libcmt.lib (8447's): atol, __fpmath and
         # __cfltcvt_init, and from fabs.obj (0x1003209c) 327 unique hits
         app=[(0x10001000, 0x10032030), (0x1003fdd0, 0x10040430)]),
    dict(label="d3d.ren", what="the Direct3D renderer", kind="image",
         shipped=REFERENCE + "/d3d.ren", stem="d3d",
         built="src/engine/d3d/Release/d3d.ren", optional=True,
         # 1.12. Up to the two import thunks of DDRAW.dll (0x10037f70,
         # 0x10037f76), which the linker writes. Then libcmt.lib (8447's)
         # from fpinit.obj (0x10037f7c: __fpmath, __fpclear,
         # __cfltcvt_init), as in our .map
         app=[(0x10001000, 0x10037f70)]),
    dict(label="cdaudio.dll", what="the engine's CD-audio music driver", kind="image",
         shipped=REFERENCE + "/cdaudio.dll", stem="cdaudio",
         built="src/engine/cdaudio/Release/cdaudio.dll", optional=True,
         # the disc's (2000-04-22; no patch replaces it), MFC linked
         # statically: nafxcw.lib (8168's) from except.obj's inline
         # functions (0x10002230), then libcmt.lib from trnsctrl.obj
         # (0x10002903) and nafxcw.lib again from except.obj (0x1000712e).
         # 0x10002230..0x100022cb is the constructors and destructors of
         # CMemoryException and CNotSupportedException and the destructor
         # of CNoTrackObject: our .map names them, and the 155 bytes are
         # the same in our image but for the targets of four calls
         app=[(0x10001000, 0x10002230)]),
    dict(label="ima.dll", what="the engine's DirectMusic (IMA) music driver",
         kind="image",
         shipped=REFERENCE + "/ima.dll", stem="ima",
         built="src/engine/ima/Release/ima.dll", optional=True,
         # 1.12 (2000-08-16; imports IMUSIC25.DLL and MSYNTH25.DLL).
         # provisional: libcmt.lib (8168's) from onexit.obj (0x10003274).
         # Outside `app` too: the incremental link's table of jumps
         # (0x10001005..0x10001041, 12 jmp rel32 thunks that the linker
         # writes, not code of an object)
         app=[(0x10001080, 0x10003274)]),
    dict(label="DE_Msg.dll", what="the engine's messages", kind="resources",
         shipped=REFERENCE + "/DE_Msg.dll", stem="DE_Msg",
         built="src/engine/DE_Msg/Release/DE_Msg.dll", optional=True),
    # ---- the launcher and the dedicated server ---------------------------
    dict(label="psycho.exe", what="the launcher", kind="image",
         shipped=REFERENCE + "/psycho.exe", stem="psycho",
         built="src/launcher/Release/psycho.exe", optional=True,
         # 1.12 (2000-09-27), MFC linked statically: nafxcw.lib (8447's)
         # from dlgcore.obj's AfxGetMainWnd (0x4073e0) and two vcall thunks,
         # which our .map gives at the same addresses, then libcmt.lib from
         # trnsctrl.obj (0x407aad), ctl3d32s.lib's CTL3D.OBJ (0x411690; 58
         # unique hits: CWinApp::Enable3dControlsStatic) and nafxcw.lib again
         # from strex.obj (0x414e32)
         app=[(0x00401000, 0x004073e0)]),
    dict(label="dedicated.exe", what="the dedicated server", kind="image",
         shipped=REFERENCE + "/dedicated.exe", stem="dedicated",
         built="src/server/Release/dedicated.exe", optional=True,
         # 1.12 (2000-09-08), added by that patch. Pinned from our .map:
         # the last function of an object of ours is _SocketShutDown
         # (nonport.obj, 0x405450, 5 bytes); then the 14 import thunks of
         # WS2_32.dll (0x405460), then libc.lib (8447's: the
         # single-threaded one, /ML) from crt0dat.obj's __cinit
         # (0x4054b4). Our link puts each of them at the retail address.
         # 0x4043f0..0x405455 is GameSpy's Query & Reporting SDK
         # (gqueryreporting.obj, nonport.obj): third-party code in C,
         # compiled with the project's compiler
         app=[(0x00401000, 0x00405455)],
         middleware=[(0x004043f0, 0x00405455)],
         third_party=["gqueryreporting.obj", "nonport.obj"]),
    # ---- the game ------------------------------------------------------
    dict(label="cshell.dll", what="the game: client", kind="image",
         shipped=REFERENCE + "/cshell.dll", stem="cshell",
         built="src/game/ClientShellDLL/Release/cshell.dll", optional=True,
         # 1.13 (2001-02-10). Up to the import thunks (0x200e4f30), which the
         # linker writes. provisional: libcmt.lib (8799's) from
         # trnsctrl.obj (0x200e4fc6); 348 unique hits, one run
         app=[(0x20001000, 0x200e4f30)],
         own_symbols=SourceAddresses("2", REFERENCE + "/cshell.dll", "src/game/ClientShellDLL", "src/game/Shared")),
    dict(label="object.lto", what="the game: server objects", kind="image",
         shipped=REFERENCE + "/object.lto", stem="object",
         built="src/game/ObjectDLL/Release/object.lto", optional=True,
         # 1.13 (2001-02-09). Up to __fpmath and __cfltcvt_init of the C
         # runtime (0x10104c40). provisional: libcmt.lib (8799's) from
         # trnsctrl.obj (0x10104c90); 260 unique hits, one run
         app=[(0x10001000, 0x10104c40)],
         own_symbols=SourceAddresses("1", REFERENCE + "/object.lto", "src/game/ObjectDLL", "src/game/Shared")),
    dict(label="cres.dll", what="the game's client resources", kind="resources",
         shipped=REFERENCE + "/cres.dll", stem="cres",
         built="src/game/ClientRes/Release/cres.dll", optional=True),
    dict(label="sres.dll", what="the game's server resources", kind="resources",
         shipped=REFERENCE + "/sres.dll", stem="sres",
         built="src/game/ServerRes/Release/sres.dll", optional=True),
]
