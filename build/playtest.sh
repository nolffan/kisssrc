#!/usr/bin/env bash
# The runtime test: does the game start, load a level and keep running --
# and, with an input script, does it play? (From shogosrc's.)
#
#   build/playtest.sh [gamedir] [world] [seconds]       (in the build container;
#                                                        `make test` runs it)
#   PLAYTEST_SCRIPT=build/playtest-menu.txt build/playtest.sh [gamedir] -
#
# gamedir   a complete game directory (default the retail one,
#           out/retail/kiss-eu-1.13/game). It is not changed.
# world     a world in the rez stack, without the extension; "-" (the
#           default) starts on the main menu. The movies are off
#           (+c_DisableMovies 1)
# seconds   how long to let it run before the verdict (default 60; with a
#           script: idle seconds after the script, default 0)
#
# PLAYTEST_OURS   the binaries that come from our build (src/*/Release, `make
#           compile`) and not from gamedir: "all", or a list, for example
#           "server.dll object.lto". The default is none. With a list, the
#           test finds which binary causes a fault.
#
# PLAYTEST_PROGRAM  "client" (the default): the engine, client.exe.
#           "launcher": psycho.exe -nocd, with the registry values that the
#           retail setup writes. The script then clicks Play. In a modern
#           game directory it is PsychoLauncher.exe, and it needs no registry.
#           "game" (modern only): psycho.exe, which starts the game directly.
# PLAYTEST_MOVIES=1  the movies are on.
#
# The engine is started as the launcher (psycho.exe, src/launcher/Launch.cpp)
# starts it: client.exe -windowtitle, -exedir, then -rez for psycho.rez, the
# game directory and KPCPatch.rez; then the renderer and the screen mode. It
# runs under Xvfb in its own directory out/play/<name>/ (<name>:
# $PLAYTEST_NAME, or the game directory's name): binaries and small files are
# copied there, the archives and directories linked. The container has no
# sound card: ALSA's null device takes the sound. The Wine prefix is
# out/play/prefix (made the first time).
#
# Written in out/play/<name>/:
#   wine.log    what Wine and the game printed
#   shot.png    the screen at the end; shots/<n>.png the script's shots
#   result.txt  ALIVE / QUIT / EXITED / CRASHED, and why
# and result.txt is printed. The exit status is 0 only for ALIVE and QUIT.
#
# A script (PLAYTEST_SCRIPT=<file>) drives the game with xdotool, one
# command a line ('#' starts a comment):
#   window [timeout] [title]  wait (default 120 s) for the window (default
#                      the game's), and focus it; put it first
#   point <x> <y>      put the mouse there
#   follow <exe>       from now on, the test is alive while <exe> is
#   server <args>...   start dedicated.exe in its own console; its output is
#                      server.log. The next command can come after "Ready."
#   console <text>     type a line in the console of the server
#   log <timeout> <text>  wait until server.log has the text, or fail
#   mkdir <dir>        make a directory in the run directory
#   wait <secs>        sleep (fractions allowed)
#   key <keysym>...    tap keys (X keysyms: Up Down Return Escape F6 ...)
#   hold <keysym> <secs>  hold a key down (Up+w: two keys, for the retail and
#                      the modern keys); down <keysym> / up <keysym>
#   shot <name>        a screenshot, shots/<name>.png
#   pad <buttons> <lx> <ly> <rx> <ry> <lt> <rt>  the state of the test
#                      controller (modern; PLAYTEST_PAD=1 in the environment): XInput's numbers
#   expect <file>      fail unless the game wrote <file> (in the run directory)
#   turn <dx> <dy> [steps]  move the mouse by dx, dy counts, in steps
#   click <button>...  click mouse buttons (1 left, 2 middle, 3 right)
#   quit [timeout]     the end of the script: wait (default 30 s) for the
#                      game to stop; then the result is QUIT
#
# Settings: PLAYTEST_ARGS="..." more engine arguments; PLAYTEST_RES=WxH the
# screen mode (default 640x480); PLAYTEST_DEPTH=16 or 32 (default 16;
# 32 in a modern game directory);
# PLAYTEST_WINEDEBUG the Wine channels (default -all,+seh).
set -u
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
for t in wine xvfb-run xdotool import; do
    command -v $t >/dev/null 2>&1 || { echo "playtest.sh: no $t here -- run it in the build container (make test / make shell)"; exit 2; }
done
prefix() {
    export WINEPREFIX="$REPO/out/play/prefix"
    export WINEDLLOVERRIDES="mscoree,mshtml=;winedbg.exe=d"
    [ -d "$WINEPREFIX" ] || { mkdir -p "$REPO/out/play"; wineboot -i >/dev/null 2>&1; wineserver -w; }
}
# (`make test` makes the prefix before it starts the tests together)
[ "${1:-}" = prefix ] && { prefix; exit 0; }
GAMEDIR="${1:-out/retail/kiss-eu-1.13/game}"
WORLD="${2:--}"
SCRIPT="${PLAYTEST_SCRIPT:-}"
if [ -n "$SCRIPT" ]; then SECS="${3:-0}"; else SECS="${3:-60}"; fi
abs() { case "$1" in /*) echo "$1" ;; *) echo "$REPO/$1" ;; esac; }
GAME="$(abs "$GAMEDIR")"
for f in client.exe PSYCHO.REZ default.cfg; do
    [ -f "$GAME/$f" ] || { echo "$GAME/$f missing -- not a game directory (build/all.sh makes one)"; exit 2; }
done
NAME="${PLAYTEST_NAME:-$(basename "$GAME")}"
RUN="$REPO/out/play/$NAME"
rm -rf "$RUN"; mkdir -p "$RUN/shots"

# binaries and small files copied, archives and directories linked (relative)
REL="$(python3 -c 'import os,sys; print(os.path.relpath(sys.argv[1], sys.argv[2]))' "$GAME" "$RUN")"
for f in "$GAME"/*; do
    b=$(basename "$f")
    case "$b" in autoexec.cfg|Save) continue ;; esac
    # The music system writes in the directory of the music that it plays:
    # the run gets its own copy.
    if [ "$b" = Music ]; then cp -r "$f" "$RUN/$b"; continue; fi
    if [ -f "$f" ] && { [ "$(head -c 2 "$f" | tr -d '\0')" = MZ ] || [ "$(stat -c %s "$f")" -lt 1048576 ]; }; then
        cp "$f" "$RUN/$b"
    else
        ln -s "$REL/$b" "$RUN/$b"
    fi
done
[ -n "$SCRIPT" ] && { cp "$(abs "$SCRIPT")" "$RUN/script.txt" || exit 2; }
mkdir -p "$RUN/Save"

# our binaries
OURS="${PLAYTEST_OURS:-}"
[ "$OURS" = all ] && OURS="client.exe server.dll d3d.ren cshell.dll object.lto cdaudio.dll ima.dll DE_Msg.dll cres.dll sres.dll psycho.exe dedicated.exe"
for b in $OURS; do
    f="$(ls "$REPO"/src/*/Release/"$b" "$REPO"/src/*/*/Release/"$b" 2>/dev/null | head -1)"
    [ -n "$f" ] || { echo "$b: not built (make compile)"; exit 2; }
    cp "$f" "$RUN/$b"
done

EXE=client.exe
# The screen mode: PLAYTEST_RES (default 640x480) and PLAYTEST_DEPTH
# (default 16, or 32 in a modern game directory: it has PsychoLauncher.exe).
# The Xvfb screen has the size of the mode.
RES="${PLAYTEST_RES:-640x480}"
RES_W="${RES%x*}"; RES_H="${RES#*x}"
case "$RES_W$RES_H" in *[!0-9]*|"") echo "PLAYTEST_RES=$RES: not <width>x<height>"; exit 2 ;; esac
MODERN=""; [ -f "$RUN/PsychoLauncher.exe" ] && MODERN=1
DEPTH="${PLAYTEST_DEPTH:-$([ -n "$MODERN" ] && echo 32 || echo 16)}"
W="$(echo "Z:$RUN" | tr / '\\')"
ARGV=(-windowtitle "The Nightmare Child" -exedir "$W" -rez "$W\\psycho.rez" -rez "$W")
[ -f "$RUN/KPCPatch.rez" ] && ARGV+=(-rez "$W\\KPCPatch.rez")
ARGV+=(++RenderDll "${PLAYTEST_RENDERER:-d3d.ren}" ++screenwidth "$RES_W" ++screenheight "$RES_H"
       ++screendepth "$DEPTH")
[ -n "${PLAYTEST_MOVIES:-}" ] || ARGV+=(+c_DisableMovies 1)
[ "$WORLD" != - ] && ARGV+=(+runworld "$WORLD")
# shellcheck disable=SC2206
[ -n "${PLAYTEST_ARGS:-}" ] && ARGV+=($PLAYTEST_ARGS)
PROGRAM="${PLAYTEST_PROGRAM:-client}"
case "$PROGRAM" in
    client) ;;
    launcher) EXE=psycho.exe; ARGV=(-nocd)
              [ -z "$MODERN" ] || { EXE=PsychoLauncher.exe; ARGV=(); } ;;
    game) [ -n "$MODERN" ] || { echo "PLAYTEST_PROGRAM=game: $GAMEDIR is not a modern build"; exit 2; }
          # shellcheck disable=SC2206
          EXE=psycho.exe; ARGV=(${PLAYTEST_ARGS:-}) ;;
    *) echo "PLAYTEST_PROGRAM=$PROGRAM: not client, launcher or game"; exit 2 ;;
esac
printf '%s\n' "${ARGV[@]}" > "$RUN/argv.txt"
echo "$EXE" > "$RUN/exe.txt"

cat > "$RUN/runner.sh" <<'RUNNER'
#!/bin/bash
SECS=$1
mapfile -t ARGV < argv.txt
EXE="$(cat exe.txt)"
if [ "$EXE" = psycho.exe ] && [ ! -f PsychoLauncher.exe ]; then
    # what the retail setup and the 1.12 patch write (docs/INSTALL.md)
    KEY='HKCU\Software\Third Law Interactive\Psycho Circus Launcher\1.0'
    wine reg delete "$KEY" /f >/dev/null 2>&1
    for v in RezInstalled MoviesInstalled MusicInstalled; do
        wine reg add "$KEY" /v $v /t REG_DWORD /d 1 /f >/dev/null 2>&1
    done
    wine reg add "$KEY" /v InstallPath /t REG_SZ /d "$(winepath -w "$PWD" 2>/dev/null)" /f >/dev/null 2>&1
    wine reg add "$KEY" /v PatchRez /t REG_SZ /d KPCPatch.rez /f >/dev/null 2>&1
fi
PID=""
# (the commands of a dedicated server can come before the game starts)
start() { [ -n "$PID" ] || { wine "$EXE" "${ARGV[@]}" > wine.log 2>&1 & PID=$!; }; }
FOLLOW=""
alive() { if [ -n "$FOLLOW" ]; then pgrep -i -f "$FOLLOW" >/dev/null; else kill -0 $PID 2>/dev/null; fi; }
WIN=""
STOPPED=""; QUIT=""
if [ -f script.txt ]; then
    while IFS= read -r line || [ -n "$line" ]; do
        line="${line%%#*}"; set -- $line
        [ $# -eq 0 ] && continue
        case "$1" in server|console|log|mkdir|wait) ;; *) start ;; esac
        if [ "$1" = quit ] && ! alive; then QUIT=1; break; fi
        [ -z "$PID" ] || alive || { STOPPED="the game stopped during the script, before: $line"; break; }
        cmd=$1; shift
        case "$cmd" in
            window)
                t=${1:-120}; WIN=""; [ $# -gt 0 ] && shift; TITLE="${*:-The Nightmare Child}"
                for _ in $(seq "$t"); do
                    WIN=$(xdotool search --name "^$TITLE\$" 2>/dev/null | head -1)
                    [ -n "$WIN" ] && break; sleep 1
                done
                [ -z "$WIN" ] && { STOPPED="no game window after ${t}s"; break; }
                xdotool windowactivate "$WIN" 2>/dev/null; xdotool windowfocus "$WIN" 2>/dev/null
                xdotool mousemove 320 240 ;;
            wait) sleep "$1" ;;
            mkdir) mkdir -p "$1" ;;
            point) xdotool mousemove "$1" "$2" ;;
            follow) for _ in $(seq 60); do pgrep -i -f "$1" >/dev/null && break; sleep 1; done
                    FOLLOW="[${1:0:1}]${1:1}" ;;
            server) # Wine reads the terminal only after a read that blocks, and
                    # dedicated.exe only polls: "pause" does the first read
                    mkfifo server.in
                    script -qfc "stty cols 200; WINEDEBUG=-all wine cmd /c \"pause >nul & dedicated.exe $*\"" server.log < server.in > /dev/null 2>&1 &
                    exec 9> server.in; sleep 4; printf '\r' >&9 ;;
            console) printf '%s\r' "$*" >&9; sleep 1 ;;
            log) t=$1; shift; for _ in $(seq "$t"); do grep -a -q -F -- "$*" server.log && break; sleep 1; done
                 grep -a -q -F -- "$*" server.log || { STOPPED="server.log does not have: $*"; break; } ;;
            key)  for k in "$@"; do xdotool key --delay 100 "$k"; sleep 0.2; done ;;
            hold) xdotool keydown "$1"; sleep "$2"; xdotool keyup "$1" ;;
            down) xdotool keydown "$1" ;;
            up)   xdotool keyup "$1" ;;
            shot) import -window root "shots/$1.png" ;;
            pad)  echo "$*" > pad.tmp; mv pad.tmp pad.txt ;;
            expect) [ -s "$1" ] || { STOPPED="script: $1 was not written"; break; } ;;
            turn) st=${3:-10}; dx=$(( $1 / st )); dy=$(( $2 / st ))
                  for _ in $(seq "$st"); do xdotool mousemove_relative -- $dx $dy; sleep 0.03; done ;;
            click) for b in "$@"; do xdotool click "$b"; sleep 0.3; done ;;
            quit) for _ in $(seq "${1:-30}"); do alive || break; sleep 1; done
                  if alive; then STOPPED="script: the game did not stop after ${1:-30}s"; else QUIT=1; fi
                  break ;;
            *) STOPPED="script: unknown command $cmd"; break ;;
        esac
    done < script.txt
fi
start
[ -z "$STOPPED" ] && sleep "$SECS"
import -window root shot.png 2>/dev/null
ps -ef > ps.txt
if grep -q -E 'Unhandled (page fault|exception)|wine: .*(crash|exception)|stack overflow|code=c0000005' wine.log; then
    echo "CRASHED: $(grep -m1 -E 'Unhandled' wine.log)" > result.txt
elif [ -n "$QUIT" ]; then
    echo "QUIT: the game stopped when the script quit it" > result.txt
elif ! alive; then
    echo "EXITED${STOPPED:+: $STOPPED}" > result.txt
elif [ -n "$STOPPED" ]; then
    echo "EXITED: $STOPPED" > result.txt
else
    echo "ALIVE" > result.txt
fi
wineserver -k 2>/dev/null
RUNNER

[ -z "${PLAYTEST_PAD:-}" ] || { echo "0 0 0 0 0 0 0" > "$RUN/pad.txt"; export KISSSRC_PADTEST=pad.txt; }
export WINEDEBUG="${PLAYTEST_WINEDEBUG:--all,+seh}"
prefix
cd "$RUN"
printf '</usr/share/alsa/alsa.conf>\npcm.!default { type null }\n' > asound.conf
export ALSA_CONFIG_PATH="$RUN/asound.conf"
echo "== $NAME: $EXE $(tr '\n' ' ' < argv.txt)"
xvfb-run -a -s "-screen 0 ${PLAYTEST_SCREEN:-${RES_W}x${RES_H}}x24" bash runner.sh "$SECS"
cat result.txt
grep -q -E '^(ALIVE|QUIT)' result.txt
