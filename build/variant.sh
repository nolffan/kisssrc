#!/usr/bin/env bash
# The game built from the same source with defines that the legacy release
# build never has. It is never for measuring: `make progress` scores only the
# release build (`make`).
#
#   build/variant.sh debug     make debug   -> out/kiss-legacy-debug/
#
# (On the host, the make target runs this in the build container.) The
# result is a game directory like out/kiss-legacy-release/ (build/all.sh).
#
#   debug    KISSSRC_DEBUG and symbols, to find out why something goes wrong.
#            Compile + /Z7 /Oy- /D KISSSRC_DEBUG (debug information, and frame
#            pointers, so that a backtrace can walk the stack; all other
#            flags, the optimisation too, are those of the release build);
#            link + /DEBUG /OPT:REF /INCREMENTAL:NO. The .pdb and .map of each
#            binary go beside it in the game directory. On a crash, the game
#            writes a backtrace to kisssrc.log (src/kisssrc/kisssrc_crash.h).
#
# The modern variants (KISSSRC_MODERN) do not exist yet (docs/PLAN.md).
#
# It never touches the release build: the source is copied into
# out/build-<variant>/ and built there by the same build/all.sh. The copy
# keeps its outputs, thus a second run builds only what changed.
set -e
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$REPO"
VARIANT="${1:-}"
case "$VARIANT" in
    debug) NAME=kiss-legacy-debug
           CFLAGS="/Z7 /Oy- /D KISSSRC_DEBUG"
           LDFLAGS="/DEBUG /OPT:REF /INCREMENTAL:NO"
           RCFLAGS="/d KISSSRC_DEBUG" ;;
    *) echo "usage: build/variant.sh debug" >&2; exit 2 ;;
esac
TREE="$REPO/out/build-$VARIANT"
echo "== $VARIANT tree: src/ build/ ext/tools/ -> out/build-$VARIANT/ (sources only; its outputs kept)"
mkdir -p "$TREE/ext"
source build/env.sh   # RELEASESRC_* for releasesrc.py
python3 ext/tools/releasesrc.py mirror "$REPO/src" "$TREE/src"
tar -C "$REPO" -cf - --exclude='__pycache__' --exclude=.git build ext/tools | tar -C "$TREE" -xf -
[ -L "$TREE/ext/toolchains" ] || ln -s ../../../ext/toolchains "$TREE/ext/toolchains"
[ -L "$TREE/progress" ] || ln -s ../../progress "$TREE/progress"
[ -L "$TREE/assets" ] || ln -s ../../assets "$TREE/assets"
# the retail game is the checkout's (build/retail.sh)
source build/retail.sh
KISSSRC_RETAIL="$(retail_root)"
export KISSSRC_RETAIL KISSSRC_CFLAGS="$CFLAGS" KISSSRC_LDFLAGS="$LDFLAGS" KISSSRC_RCFLAGS="$RCFLAGS"
export KISSSRC_VARIANT="$VARIANT" KISSSRC_GAME_OUT="$REPO/out/$NAME"
bash "$TREE/build/all.sh"
