#!/bin/sh
# linux-server.sh -- run a KISS Psycho Circus: The Nightmare Child dedicated
# server (dedicated.exe, built from source) with Wine, in a terminal.
#
#   ./linux-server.sh [dedicated.exe args...]
#   ./linux-server.sh --help        this text
#
# Without arguments, the server starts with: -exec server.cfg (it holds the
# settings). The legacy build also gets -nogamespy: the GameSpy master server
# is gone. The modern build uses the server of the variable MasterServer.
#
# Press a key when the script asks for it. Then type the commands of the
# server (dedicated.txt), for example:
#   port 27888       the UDP port of the game (default 42972)
#   start            start the game with the list of maps
#   list_ids         the players
#   nextlevel        the next map
#   quit             stop the server
# A player joins with: ./linux-run.sh +connect <address>:<port>
# Open the UDP port in the firewall.
#
# The script needs a terminal. On a machine that you leave, run it in
# screen or tmux. It needs no display.
#
# Environment: WINEPREFIX (default: $HOME/.wine-kiss-server), WINE, and
# WINEDEBUG (default: -all).
set -e
cd "$(dirname "$0")"
case "${1:-}" in
--help|-h) sed -n '2,/^set -e$/{/^set -e$/d;p}' "./${0##*/}" | sed 's/^# \{0,1\}//'; exit 0 ;;
esac
[ -f PSYCHO.REZ ] || { echo "linux-server.sh: no PSYCHO.REZ here: run ./linux-install.sh first" >&2; exit 1; }
[ -t 0 ] || { echo "linux-server.sh: this needs a terminal (use screen or tmux)" >&2; exit 1; }
export WINEPREFIX="${WINEPREFIX:-$HOME/.wine-kiss-server}" WINEDEBUG="${WINEDEBUG:--all}"
WINE="${WINE:-wine}"
command -v "$WINE" >/dev/null 2>&1 || { echo "linux-server.sh: '$WINE' not found: install Wine (with 32-bit support)" >&2; exit 1; }
[ -d "$WINEPREFIX/dosdevices" ] || "$WINE" wineboot -i >/dev/null 2>&1 || true
if [ $# -eq 0 ]; then
    set -- -exec server.cfg
    [ -f PsychoLauncher.exe ] || set -- -nogamespy "$@"
fi
# Wine reads the terminal only after a console read that waits. The server
# never waits for a key (_kbhit), thus "pause" does the first read.
echo "Press a key to start the server."
exec "$WINE" cmd /c "pause >nul & dedicated.exe $*"
