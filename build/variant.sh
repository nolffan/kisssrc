#!/usr/bin/env bash
# The game built from the same source with defines that the legacy release
# build never has. It is never for measuring: `make progress` scores only the
# release build (`make`).
#
#   build/variant.sh debug         make debug         -> out/kiss-legacy-debug/
#   build/variant.sh modern        make modern        -> out/kiss-modern-release/
#   build/variant.sh modern-debug  make modern-debug  -> out/kiss-modern-debug/
#
# (On the host, the make targets run this in the build container.) The
# result is a game directory like out/kiss-legacy-release/ and its public
# archive (build/all.sh).
#
#   debug    KISSSRC_DEBUG and symbols, to find out why something goes wrong.
#            Compile + /Z7 /Oy- /D KISSSRC_DEBUG (debug information, and frame
#            pointers, so that a backtrace can walk the stack; all other
#            flags, the optimisation too, are those of the release build);
#            link + /DEBUG /OPT:REF /INCREMENTAL:NO. The .pdb and .map of each
#            binary go beside it in the game directory. On a crash, the game
#            writes a backtrace to kisssrc.log (src/kisssrc/kisssrc_crash.h).
#   modern   KISSSRC_MODERN: the fixes and the features of the modern build
#            (docs/MODERN.md). In place of RAD's Miles and Smacker, it has the
#            open ones that build/ext.sh makes in out/ext/.
#   modern-debug   both.
#
# It never touches the release build: the source is copied into
# out/build-<variant>/ and built there by the same build/all.sh. The copy
# keeps its outputs, thus a second run builds only what changed.
set -e
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$REPO"
VARIANT="${1:-}"
DBG="/Z7 /Oy- /D KISSSRC_DEBUG"
DBGLINK="/DEBUG /OPT:REF /INCREMENTAL:NO"
case "$VARIANT" in
    debug)        NAME=kiss-legacy-debug;   CFLAGS="$DBG"; LDFLAGS="$DBGLINK"
                  RCFLAGS="/d KISSSRC_DEBUG" ;;
    modern)       NAME=kiss-modern-release; CFLAGS="/D KISSSRC_MODERN"; LDFLAGS=""
                  RCFLAGS="/d KISSSRC_MODERN" ;;
    modern-debug) NAME=kiss-modern-debug;   CFLAGS="$DBG /D KISSSRC_MODERN"; LDFLAGS="$DBGLINK"
                  RCFLAGS="/d KISSSRC_DEBUG /d KISSSRC_MODERN" ;;
    *) echo "usage: build/variant.sh debug|modern|modern-debug" >&2; exit 2 ;;
esac
TREE="$REPO/out/build-$VARIANT"
echo "== $VARIANT tree: src/ build/ ext/tools/ -> out/build-$VARIANT/ (sources only; its outputs kept)"
mkdir -p "$TREE/ext"
source build/env.sh   # RELEASESRC_* for releasesrc.py
python3 ext/tools/releasesrc.py mirror "$REPO/src" "$TREE/src"
tar -C "$REPO" -cf - --exclude='__pycache__' --exclude=.git build ext/tools | tar -C "$TREE" -xf -
[ -L "$TREE/ext/toolchains" ] || ln -s ../../../ext/toolchains "$TREE/ext/toolchains"
[ -L "$TREE/progress" ] || ln -s ../../progress "$TREE/progress"
[ -L "$TREE/docs" ] || ln -s ../../docs "$TREE/docs"
[ -L "$TREE/assets" ] || ln -s ../../assets "$TREE/assets"
case "$VARIANT" in modern*)     # the open middleware, built once for both
    for d in openmiles ffmpeg; do
        [ -L "$TREE/ext/$d" ] || ln -s "../../../ext/$d" "$TREE/ext/$d"
    done
    export KISSSRC_EXT_OUT="$REPO/out/ext" ;;
esac
# the retail game is the checkout's (build/retail.sh)
source build/retail.sh
KISSSRC_RETAIL="$(retail_root)"
export KISSSRC_RETAIL KISSSRC_CFLAGS="$CFLAGS" KISSSRC_LDFLAGS="$LDFLAGS" KISSSRC_RCFLAGS="$RCFLAGS"
export KISSSRC_VARIANT="$VARIANT" KISSSRC_NAME="$NAME"
# (KISSSRC_NODISCS=1, make NODISCS=1: out/<name>-nodiscs/, which does not play)
GAMEDIR="out/$NAME"
[ "${KISSSRC_NODISCS:-0}" != 1 ] || GAMEDIR="out/$NAME-nodiscs"
export KISSSRC_GAME_OUT="$REPO/$GAMEDIR"
bash "$TREE/build/all.sh"
