#!/usr/bin/env bash
# THE build: KISS Psycho Circus: The Nightmare Child in
# out/kiss-legacy-release/, with each binary compiled here and the data
# taken from the retail game.
#
#   make              (on the host: runs this in the build container)
#   make debug        (build/variant.sh runs this in its own tree, into
#                     out/kiss-legacy-debug/, with symbols)
#   build/all.sh      (inside the build container, e.g. `make shell`)
#
# Needs: the toolchains (ext/toolchains/), Wine (the container has it), and
# the retail game as `make retail` installs it (build/retail.sh). It only
# reads the retail game.
#
#   1. data      the data and the third-party runtime (Miles, Smacker) from
#                the retail game (build/gamedir.py data). The large files are
#                hard links, thus they use no more disk
#   2. compile   each binary (build/compile.sh)
#   3. assemble  our binaries, and the run scripts of build/game-scripts/
#   4. audit     each PE file in the directory, with its origin
#                (ext/tools/retailextract.py audit). A PE file that we did
#                not build and that is not third-party is an error
#
# The player's files in the directory (autoexec.cfg, Save/, the server
# configurations) stay when the build runs again. KISSSRC_GAME_OUT sets
# another directory.
set -e
cd "$(dirname "${BASH_SOURCE[0]}")/.."
command -v wine >/dev/null 2>&1 || {
    echo "error: no wine here -- run \`make\` from the repository root (it runs this" >&2
    echo "       script in the build container), or run it inside \`make shell\`." >&2
    exit 1; }
source build/retail.sh
RETAIL="$(retail_dir)"
retail_verify
OUT="${KISSSRC_GAME_OUT:-out/kiss-legacy-release}"

echo "######## 1. data -> $OUT"
python3 build/gamedir.py data "$RETAIL" "$OUT"

echo "######## 2. compile"
bash build/compile.sh all

echo "######## 3. assemble"
E=src/engine; G=src/game
python3 build/gamedir.py built "$OUT" "${KISSSRC_VARIANT:-legacy}" \
    $E/client/Release/client.exe=client.exe $E/server/Release/server.dll=server.dll \
    $E/d3d/Release/d3d.ren=d3d.ren $E/cdaudio/Release/cdaudio.dll=cdaudio.dll \
    $E/ima/Release/ima.dll=ima.dll $E/DE_Msg/Release/DE_Msg.dll=DE_Msg.dll \
    $G/ClientShellDLL/Release/cshell.dll=cshell.dll $G/ObjectDLL/Release/object.lto=object.lto \
    $G/ClientRes/Release/cres.dll=cres.dll $G/ServerRes/Release/sres.dll=sres.dll \
    src/launcher/Release/psycho.exe=psycho.exe src/server/Release/dedicated.exe=dedicated.exe

echo "######## 4. audit"
python3 ext/tools/retailextract.py audit "$OUT"

echo "######## done: $OUT"
echo "Start the game with $OUT/linux-run.sh (Wine), or windows-run.bat on Windows."
