#!/usr/bin/env bash
# The multiplayer test of the modern build (docs/MODERN.md, M-18): a local
# master server, the dedicated server and a client, all in the build
# container, with no traffic to the Internet. `make mptest` runs it.
#
#   build/mptest.sh [gamedir]     (default out/kiss-modern-release)
#
#  1. build/gamespy.py stub is the master, on 127.0.0.1. The container has no
#     network, thus the test cannot send to a public master.
#  2. build/playtest.sh runs build/playtest-mp.txt: dedicated.exe starts on
#     port 27999, which is not the default port. The broadcast of the client
#     does not find it there: a server in the menu comes from the master.
#  3. The client opens the TCP/IP join menu, and joins the first server.
#
# out/play/mptest-stub.log has the packets of the master. The result is PASS
# only if the server sent a correct answer to the challenge, the client got
# the list, and the player came into the server.
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.."
STUB=out/play/mptest-stub.log
mkdir -p out/play
python3 -u build/gamespy.py stub --seconds 170 > "$STUB" 2>&1 &
export PLAYTEST_NAME=mptest PLAYTEST_SCRIPT=build/playtest-mp.txt
export PLAYTEST_ARGS="+MasterServer 127.0.0.1"
( while :; do sleep 4; python3 build/gamespy.py status 127.0.0.1:28010; done ) > out/play/mptest-status.log 2>&1 &
timeout 160 build/playtest.sh "${1:-out/kiss-modern-release}" - || { echo "FAIL: the play test"; kill %1 %2 2>/dev/null; exit 1; }
kill %1 %2 2>/dev/null
grep -q 'validate from .* OK' "$STUB" || { echo "FAIL: no correct answer from the server ($STUB)"; exit 1; }
grep -q 'list request .* validate OK' "$STUB" || { echo "FAIL: the client did not ask for the list ($STUB)"; exit 1; }
grep -q 'numplayers.1.maxplayers.8' out/play/mptest-status.log || { echo "FAIL: no player came into the server (out/play/mptest-status.log)"; exit 1; }
echo PASS
