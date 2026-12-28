#!/usr/bin/env bash
# linux-install.sh -- install the game data from your KISS Psycho Circus disc.
#
#   ./linux-install.sh <disc image>
#   ./linux-install.sh                 (finds it in this directory or the
#                                       one above it)
#   ./linux-install.sh --prepare       (prepares the retail files that you
#                                       copied here yourself)
#   ./linux-install.sh --verify        (checks the retail files here)
#
# The image is the disc of KISS Psycho Circus: The Nightmare Child, the
# Europe disc (redump 35908) or the USA disc (redump 57571), as any of
#
#   .iso   a plain image (2048-byte sectors)
#   .bin   a raw image (2352-byte sectors), or its .cue
#   .zip   a .zip that holds the .bin (and its .cue)
#
# The files of Third Law's patches are in this archive already: you need no
# patch. A .bin, .cue or .zip is first converted to a temporary .iso in this
# directory (0.7 GB, removed at the end). The script checks the image's
# SHA-256, then copies the game's data out of it into this directory, and
# checks every file it writes. Then it does what --prepare and --verify do.
# Nothing is installed or run from the disc, and nothing else is changed.
# It can be run again: a file already in place is checked and kept. Then
# play with ./linux-run.sh.
#
# --prepare: give the retail files here the names that the game needs
# (capitals and small letters are different on Linux), and make Save/. Use
# it after you copy the retail files from an installed game or from a
# different disc (docs/INSTALL.md, "Manual install").
#
# --verify: check each retail file here against RETAIL.sha256, and show
# each file as OK, MISSING or DIFFERENT. The exit status is 0 only if each
# file is OK. It needs no disc image.
#
# The script needs bash, python3, sha256sum, stat and sed (GNU coreutils; a
# Steam Deck has them all). The list of files, at the end of this script,
# says for each one which bytes of the image it is (build/mkinstall.py).
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SELF="$HERE/$(basename "${BASH_SOURCE[0]}")"
ME=linux-install.sh

MODE=install
case "${1:-}" in
--prepare) MODE=prepare; shift ;;
--verify)  MODE=verify; shift ;;
-h|--help) sed -n '2,9p' "$SELF" | sed 's/^# \{0,1\}//'; exit 0 ;;
-*)        echo "$ME: $1: not an option (--prepare, --verify, or the disc image)" >&2; exit 2 ;;
esac
if [ "$MODE" != install ] && [ $# -gt 0 ]; then
    echo "$ME: --$MODE takes no arguments" >&2
    exit 2
fi
case $MODE in
install) TOOLS="python3 sha256sum stat sed" ;;
prepare) TOOLS="python3" ;;
verify)  TOOLS="sha256sum" ;;
esac
for t in $TOOLS; do
    command -v "$t" >/dev/null || { echo "$ME: needs $t" >&2; exit 1; }
done

data() { sed -n '/^__KISS_INSTALL_DATA__$/,$p' "$SELF" | tail -n +2; }

# prepare: --prepare. The name of each retail file (the list's F lines) as
# the game directory has it; a file or a directory that is here with other
# capitals gets that name. If the two are here, nothing changes.
prepare() {
    python3 - "$SELF" "$HERE" <<'PY'
import os, sys
self_path, here = sys.argv[1], sys.argv[2]
text = open(self_path, "rb").read().decode("latin-1")
marker = "\n__KISS_INSTALL_DATA__\n"
lines = text[text.index(marker) + len(marker):].splitlines()
renamed = 0
for l in lines:
    p = l.split(" ")
    if p[0] != "F":
        continue
    d = here
    for part in p[1].split("/"):
        to = os.path.join(d, part)
        if not os.path.lexists(to) and os.path.isdir(d):
            same = [n for n in sorted(os.listdir(d)) if n.lower() == part.lower()]
            if same:
                os.rename(os.path.join(d, same[0]), to)
                print(f"{os.path.relpath(os.path.join(d, same[0]), here)}: now {part}")
                renamed += 1
        d = to
os.makedirs(os.path.join(here, "Save"), exist_ok=True)
print(f"prepare: {renamed} names changed.")
PY
}

# verify: --verify
verify() {
    local sum path got ok=0 miss=0 diff=0
    if [ ! -f "$HERE/RETAIL.sha256" ]; then
        echo "$ME: RETAIL.sha256 is not here" >&2
        return 1
    fi
    while read -r sum path; do
        path=${path%$'\r'}
        [ -n "$path" ] || continue
        if [ ! -f "$HERE/$path" ]; then
            echo "  MISSING    $path"
            miss=$((miss + 1))
            continue
        fi
        got=$(sha256sum < "$HERE/$path")
        if [ "${got%% *}" = "$sum" ]; then
            echo "  OK         $path"
            ok=$((ok + 1))
        else
            echo "  DIFFERENT  $path"
            diff=$((diff + 1))
        fi
    done < "$HERE/RETAIL.sha256"
    echo "verify: $ok OK, $miss MISSING, $diff DIFFERENT"
    if [ $((miss + diff)) -ne 0 ]; then
        echo "Some retail files are not correct. docs/INSTALL.md (\"Manual install\") tells what to do." >&2
        return 1
    fi
    echo "verify: all the retail files are correct."
}

case $MODE in
prepare) prepare; exit ;;
verify)  verify; exit ;;
esac

# The images: their sizes and checksums, and the sets the game installs
# from, from the list.
declare -A SIZE SHA NAME RAW HAVE
SETS=()
while read -r tag id size sha name; do
    case "$tag" in
    D)   SIZE[$id]=$size; SHA[$id]=$sha; NAME[$id]=$name ;;
    R)   RAW[$id]=$size ;;
    S)   SETS+=("$id $size $sha $name") ;;   # name, then its images
    esac
done < <(data)

# complete: is there a set every image of which is found?
complete() {
    local s i ok
    for s in "${SETS[@]}"; do
        ok=1
        for i in ${s#* }; do [ -n "${HAVE[$i]:-}" ] || ok=0; done
        [ $ok = 0 ] || return 0
    done
    return 1
}

# Converted images, removed however the script ends.
TEMPS=()
cleanup() { [ ${#TEMPS[@]} -eq 0 ] || rm -f "${TEMPS[@]}"; }
trap cleanup EXIT

# raw <cmd> <file> [out]: a redump image's raw (2352-byte sector) data.
#   raw size <.bin|.zip>          its size (a .zip's one .bin)
#   raw iso  <.bin|.zip> <out>    the 2048 bytes of user data of each sector
#                                 (after the 16-byte sync and header, and
#                                 on a MODE2 track its 8-byte subheader)
raw() {
    python3 - "$@" <<'PY'
import sys, zipfile
cmd, src = sys.argv[1], sys.argv[2]
try:
    z = zipfile.ZipFile(src) if zipfile.is_zipfile(src) else None
except (zipfile.BadZipFile, OSError):    # not a disc: matches no size
    z = None
    if src.lower().endswith(".zip"):
        print(0)
        sys.exit(0)
if z:
    bins = [i for i in z.infolist() if i.filename.lower().endswith(".bin")]
    if len(bins) != 1:                    # not a disc: matches no size
        print(0)
        sys.exit(0)
    size, f = bins[0].file_size, (z.open(bins[0]) if cmd == "iso" else None)
else:
    import os
    size, f = os.path.getsize(src), (open(src, "rb") if cmd == "iso" else None)
if cmd == "size":
    print(size)
    sys.exit(0)
S, B, k = 2352, 512, None
with open(sys.argv[3], "wb") as out:
    while True:
        buf = f.read(S * B)
        if not buf:
            break
        while len(buf) % S:               # a zip stream can read short
            more = f.read(S - len(buf) % S)
            if not more:
                sys.exit(f"linux-install.sh: {src}: not whole 2352-byte sectors")
            buf += more
        # the user data: after the 16-byte sync and header (MODE1: the
        # Europe disc), or also the 8-byte subheader of MODE2 (the USA disc), the
        # track's mode as its first sector's header gives it
        if k is None:
            k = 24 if buf[15] == 2 else 16
        out.write(b"".join(buf[i + k:i + k + 2048] for i in range(0, len(buf), S)))
PY
}

# take <file> <label>: which image a file is, if any (by size, then SHA-256)
take() {
    local f=$1 label=$2 size id sum=
    size=$(stat -L -c %s "$f")
    for id in "${!SIZE[@]}"; do
        [ -z "${HAVE[$id]:-}" ] && [ "$size" = "${SIZE[$id]}" ] || continue
        if [ -z "$sum" ]; then
            echo "checking $label ..."
            sum=$(sha256sum < "$f" | cut -d' ' -f1)
        fi
        if [ "$sum" = "${SHA[$id]}" ]; then
            HAVE[$id]=$f
            echo "  ${NAME[$id]}"
            return 0
        fi
    done
    [ -z "$sum" ] || echo "  the size of an image, but not its contents (a bad copy?)"
    return 1
}

CANDIDATES=("$@")
if [ ${#CANDIDATES[@]} -eq 0 ]; then
    # .iso first: one is used as it is, the others need converting.
    shopt -s nullglob nocaseglob
    CANDIDATES=("$HERE"/*.iso "$HERE"/../*.iso
                "$HERE"/*.bin "$HERE"/../*.bin "$HERE"/*.zip "$HERE"/../*.zip)
    shopt -u nullglob nocaseglob
fi
for f in "${CANDIDATES[@]}"; do
    complete && break
    [ -f "$f" ] || { echo "$ME: $f: no such file" >&2; exit 1; }
    label=$(basename "$f")
    case "${f,,}" in
    *.cue)
        bin=$(sed -n 's/^[[:space:]]*FILE[[:space:]]*"\(.*\)"[[:space:]].*/\1/p' "$f" | head -1)
        grep -qi 'TRACK[[:space:]]*01[[:space:]]*MODE[12]/2352' "$f" && [ -n "$bin" ] || {
            echo "  $label: not a one-track MODE1/2352 or MODE2/2352 cue sheet; skipped"; continue; }
        f="$(dirname "$f")/$bin"
        [ -f "$f" ] || { echo "$ME: $label names $bin, which is not beside it" >&2; exit 1; }
        ;& # on as the .bin
    *.bin|*.zip)
        size=$(raw size "$f")
        for id in "${!RAW[@]}"; do
            [ -z "${HAVE[$id]:-}" ] && [ "$size" = "${RAW[$id]}" ] || continue
            tmp="$HERE/.disc-${#TEMPS[@]}.iso.part"
            TEMPS+=("$tmp")
            echo "converting $label to an .iso ..."
            raw iso "$f" "$tmp"
            take "$tmp" "$label (converted)" || rm -f "$tmp"
            break
        done ;;
    *)  take "$f" "$label" || true ;;
    esac
done
if ! complete; then
    echo "$ME: one of these discs is needed, and none was found:" >&2
    for s in "${SETS[@]}"; do
        echo "  ${s%% *}:" >&2
        for id in ${s#* }; do
            if [ -n "${HAVE[$id]:-}" ]; then echo "    found:   ${NAME[$id]}" >&2
            else echo "    missing: ${NAME[$id]} (${SIZE[$id]} bytes, SHA-256 ${SHA[$id]})" >&2; fi
        done
    done
    echo "  (a disc as an .iso, or redump's .bin/.cue or .zip of it)" >&2
    exit 1
fi

# The files: python3 reads the list and the image, writes each file beside
# its place, checks it and moves it there.
ARGS=()
for id in "${!HAVE[@]}"; do ARGS+=("$id=${HAVE[$id]}"); done
python3 - "$SELF" "$HERE" "${ARGS[@]}" <<'PY'
import hashlib, os, sys
self_path, here = sys.argv[1], sys.argv[2]
have = dict(a.split("=", 1) for a in sys.argv[3:])
text = open(self_path, "rb").read().decode("latin-1")
marker = "\n__KISS_INSTALL_DATA__\n"
lines = text[text.index(marker) + len(marker):].splitlines()
CHUNK = 1 << 20

def fail(msg):
    sys.exit(f"linux-install.sh: {msg}")

def ok(path, size, sha):
    if not os.path.isfile(path) or os.path.getsize(path) != size:
        return False
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(CHUNK), b""):
            h.update(b)
    return h.hexdigest() == sha

images, ways, vid = {i: open(p, "rb") for i, p in have.items()}, {}, None
written = kept = 0
for l in lines:
    p = l.split(" ")
    if p[0] == "V":                    # a retail file, and (W) where it is
        vid = p[1]
    elif p[0] == "W":
        ident, off, n = p[2].split(":")
        if ident in have and vid not in ways:
            ways[vid] = (ident, int(off), int(n))
    elif p[0] == "F":
        name, size, sha, vid = p[1], int(p[2]), p[3], p[5]
        dest = os.path.join(here, name)
        if ok(dest, size, sha):
            kept += 1
            continue
        print(name, flush=True)
        ident, off, n = ways[vid]
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        part = dest + ".part"
        images[ident].seek(off)
        with open(part, "wb") as out:
            while n:
                b = images[ident].read(min(n, CHUNK))
                if not b:
                    fail(f"{have[ident]} ended early")
                out.write(b)
                n -= len(b)
        if not ok(part, size, sha):
            os.remove(part)
            fail(f"{name} came out wrong (a disk error?); the files before it are in place")
        os.replace(part, dest)
        written += 1
print(f"copied: {written} files written, {kept} already in place.")
PY

# Then the same steps as the manual install: --prepare, then --verify.
cleanup                       # the converted images: not needed now
TEMPS=()
echo "preparing ..."
prepare
echo "verifying ..."
verify
if [ -e "$HERE/linux-run.sh" ]; then
    echo "done. Play with ./linux-run.sh"
else
    echo "done."
fi
exit 0
