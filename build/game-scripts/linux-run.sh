#!/bin/sh
# linux-run.sh -- start KISS Psycho Circus: The Nightmare Child (built from
# source) with Wine.
#
#   ./linux-run.sh [window options] [engine args...]   the game, straight away
#   ./linux-run.sh --launcher       the launcher (psycho.exe; in the modern
#                                   build PsychoLauncher.exe)
#   ./linux-run.sh --help           this text
#
# The modern build (docs/MODERN.md): the script starts psycho.exe, which
# starts the game directly. The first start uses a borderless window with the
# resolution of the desktop. The game saves its settings in autoexec.cfg, and
# the menu Setup, Video changes them. The legacy build: the script starts the
# engine, client.exe, with the command line of the launcher. The two get your
# arguments, for example:
#   ./linux-run.sh +c_DisableMovies 1       no movies
#   ./linux-run.sh +connect 192.168.1.5     join a server
#
# Window options:
#   --windowed       the game in a window. (Legacy: a virtual desktop of
#                    Wine, the default)
#   --borderless     a window on all of the desktop (modern only)
#   --fullscreen     full screen: the display changes to the resolution of
#                    the game. An X server that does not have that mode
#                    refuses it, and the game does not start
#   --res WxH        the resolution, e.g. --res 1024x768. The game saves it
#                    in autoexec.cfg. The legacy default is 640x480
# In the legacy build, do not use the engine's own window mode (++windowed 1):
# it draws the menus correctly only on a 16-bit desktop, as the retail engine
# does.
#
# Environment:
#   WINEPREFIX   the Wine prefix (default: $HOME/.wine-kiss, made by the
#                first run; your own prefix does not change)
#   WINE         the wine program (default: wine)
#   WINEDEBUG    the log channels of Wine (default: fixme-all)
#
# The modern build writes nothing in the registry. In the legacy build,
# --launcher first writes the registry values that the retail setup writes
# (only in this prefix), and gives the launcher -nocd: it needs no disc. In
# the launcher, click Display one time before Play.
set -e
cd "$(dirname "$0")"
LAUNCHER=
case "${1:-}" in
--help|-h) sed -n '2,/^set -e$/{/^set -e$/d;p}' "./${0##*/}" | sed 's/^# \{0,1\}//'; exit 0 ;;
--launcher) LAUNCHER=1; shift ;;
esac
[ -f PSYCHO.REZ ] || { echo "linux-run.sh: no PSYCHO.REZ here: run ./linux-install.sh first" >&2; exit 1; }
MODERN=
[ ! -f PsychoLauncher.exe ] || MODERN=1
MODE=
KIND=
WINDOW=1
RES=
while [ $# -gt 0 ]; do
    case "$1" in
    --windowed) WINDOW=1; KIND="++Windowed 1 ++WindowMode 0" ;;
    --borderless) KIND="++Windowed 1 ++WindowMode 2" ;;
    --fullscreen) WINDOW=; KIND="++Windowed 0" ;;
    --res)
        case "${2:-}" in
        [1-9]*x[1-9]*) ;;
        *) echo "linux-run.sh: --res takes WIDTHxHEIGHT, e.g. --res 1024x768" >&2; exit 2 ;;
        esac
        RES="$2"
        MODE="++screenwidth ${2%x*} ++screenheight ${2#*x}"
        shift ;;
    *) break ;;
    esac
    shift
done
if [ -n "$WINDOW" ] && [ -z "$MODERN" ]; then
    # the size of the window: --res, or the mode that the game saved
    cfg() { tr -d '\r"' < autoexec.cfg 2>/dev/null | awk -v k="$1" 'tolower($1) == k { v = int($2) } END { print v }'; }
    [ -n "$RES" ] || RES="$(cfg screenwidth)x$(cfg screenheight)"
    case "$RES" in [1-9]*x[1-9]*) ;; *) RES=640x480 ;; esac
    WINDOW="explorer /desktop=KISS,$RES"
fi
mkdir -p Save
export WINEPREFIX="${WINEPREFIX:-$HOME/.wine-kiss}" WINEDEBUG="${WINEDEBUG:-fixme-all}"
WINE="${WINE:-wine}"
command -v "$WINE" >/dev/null 2>&1 || { echo "linux-run.sh: '$WINE' not found: install Wine (with 32-bit support)" >&2; exit 1; }
[ -d "$WINEPREFIX/dosdevices" ] || "$WINE" wineboot -i >/dev/null 2>&1 || true
W="$("$WINE" winepath -w "$PWD" 2>/dev/null)"
[ -n "$W" ] || { echo "linux-run.sh: Wine does not start in the prefix $WINEPREFIX" >&2; exit 1; }

if [ -n "$MODERN" ]; then
    [ -z "$LAUNCHER" ] || exec "$WINE" PsychoLauncher.exe "$@"
    # shellcheck disable=SC2086 # (KIND and MODE are lists of arguments)
    exec "$WINE" psycho.exe $KIND $MODE "$@"
fi
if [ -n "$LAUNCHER" ]; then
    KEY='HKCU\Software\Third Law Interactive\Psycho Circus Launcher\1.0'
    for v in RezInstalled MoviesInstalled MusicInstalled; do
        "$WINE" reg add "$KEY" /v $v /t REG_DWORD /d 1 /f >/dev/null 2>&1
    done
    "$WINE" reg add "$KEY" /v InstallPath /t REG_SZ /d "$W" /f >/dev/null 2>&1
    "$WINE" reg add "$KEY" /v PatchRez /t REG_SZ /d KPCPatch.rez /f >/dev/null 2>&1
    exec "$WINE" psycho.exe -nocd "$@"
fi
# shellcheck disable=SC2086 # (WINDOW and MODE are lists of arguments)
exec "$WINE" $WINDOW client.exe -windowtitle "The Nightmare Child" -exedir "$W" \
    -rez "$W\\psycho.rez" -rez "$W" -rez "$W\\KPCPatch.rez" ++RenderDll d3d.ren $MODE "$@"
