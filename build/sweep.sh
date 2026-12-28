#!/usr/bin/env bash
# build/sweep.sh -- plays each level of the game for a short time, to find
# crashes. It uses the debug build (make debug), whose kisssrc.log gives the
# place of a crash.
#
#   make sweep                        all levels, five at a time
#   make sweep SWEEP=R1M SWEEP_JOBS=8 the levels with R1M in the name
#   make sweep SWEEP_GAME=out/kiss-modern-debug  the modern build
#
# On the host, `build/sweep.sh run IMAGE` starts one container for each level.
# In the container, `build/sweep.sh level NAME WORLD` starts the level under
# Wine and Xvfb, gives the player all weapons ("gimme"), and sends random keys
# and mouse movements for SWEEP_TIME seconds. The keys are the same in each run
# (SWEEP_SEED). The result is one line for each level:
#
#   ALIVE      the game ran until the end
#   CRASH      kisssrc.log has a crash; the place comes after it
#   ENDED      the game stopped without a crash
#   NOTLOADED  the level did not start
#
# ALIVE shows only that the game did not stop. It does not compare anything
# with the retail game. Each level gets a game directory out/play/sweep-<level>/
# (hard links), and its two pictures are there too.
set -eu
cd "$(dirname "${BASH_SOURCE[0]}")/.."
GAME="${SWEEP_GAME:-out/kiss-legacy-debug}"

level() {
    cd "out/play/$1"
    printf '</usr/share/alsa/alsa.conf>\npcm.!default { type null }\n' > /tmp/asound.conf
    export HOME=/tmp/home DISPLAY=:9 ALSA_CONFIG_PATH=/tmp/asound.conf WINEDEBUG=-all
    export WINEDLLOVERRIDES="mscoree,mshtml=;winedbg.exe=d"
    mkdir -p "$HOME" Save/test
    Xvfb :9 -screen 0 640x480x24 > /dev/null 2>&1 &
    sleep 1
    ./linux-run.sh --windowed +c_DisableMovies 1 +c_ProfileName test +runworld "$2" > game.log 2>&1 &
    local game=$! end key result keys=(Up+w Up+w Up+w Left Right Down+s space c)
    for _ in $(seq 90); do
        ! grep -q 'Master palette' kisssrc.log 2> /dev/null || break
        kill -0 $game 2> /dev/null || break
        sleep 1
    done
    sleep 6
    import -window root start.png || true
    RANDOM=${SWEEP_SEED:-7}
    xdotool key grave; sleep 1; xdotool type --delay 40 gimme; xdotool key Return; sleep .5; xdotool key grave; sleep 1
    end=$((SECONDS + ${SWEEP_TIME:-35}))
    while [ $SECONDS -lt $end ] && kill -0 $game 2> /dev/null; do
        key=${keys[$((RANDOM % 8))]}
        xdotool key $((RANDOM % 7 + 1))
        xdotool mousemove_relative -- $((RANDOM % 400 - 200)) $((RANDOM % 40 - 20))
        xdotool keydown $key mousedown 1; sleep 1.$((RANDOM % 9)); xdotool keyup $key mouseup 1
        xdotool key x
    done
    import -window root end.png || true
    result=ALIVE
    kill -0 $game 2> /dev/null || result=ENDED
    grep -q 'Master palette' kisssrc.log 2> /dev/null || result=NOTLOADED
    if grep -q 'CRASH: exc' kisssrc.log 2> /dev/null; then
        result="CRASH $(grep -m1 -A9 'CRASH: exc' kisssrc.log | grep -m1 '#0' | sed 's/.*#0 *//')"
    fi
    echo "$2 $result"
}

one() {
    local name
    name=sweep-$(basename "$1" | tr '[:upper:]' '[:lower:]')
    mkdir -p "out/play/$name"
    cp -alf "$GAME/." "out/play/$name/"
    # You can play the debug build too: its log, saves and settings are yours.
    # Remove the links to them here, because the game writes to these files.
    (cd "out/play/$name" && rm -rf ./Save ./profiles ./autoexec.cfg ./kisssrc.log ./savescreen.pcx)
    docker run --rm --init --network none --name "$CONTAINER-$name" -u "$(id -u):$(id -g)" \
        -e SWEEP_TIME -e SWEEP_SEED -v "$PWD:/repo" -w /repo --entrypoint timeout "$IMAGE" \
        200 build/sweep.sh level "$name" "$1" 2> /dev/null || echo "$1 NOTRUN"
}

case "${1:-}" in
    level) level "$2" "$3" ;;
    run)
        export IMAGE="$2" CONTAINER="$3" GAME
        export SWEEP_TIME="${SWEEP_TIME:-35}" SWEEP_SEED="${SWEEP_SEED:-7}"
        [ -f "$GAME/client.pdb" ] || { echo "error: $GAME is not there: run make debug (or make modern-debug)" >&2; exit 1; }
        export -f one
        grep -i -E "${SWEEP:-.}" build/worlds.txt | tr '\\' '/' \
            | xargs -d '\n' -P "${SWEEP_JOBS:-5}" -I{} bash -c 'one "$1"' _ {} | tee out/sweep.txt
        echo "$(grep -c ' ALIVE$' out/sweep.txt) of $(wc -l < out/sweep.txt) levels ran without a crash"
        ! grep -qv ' ALIVE$' out/sweep.txt ;;
    *) sed -n '2,24p' "${BASH_SOURCE[0]}"; exit 2 ;;
esac
