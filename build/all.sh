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
#   5. package   the public archive out/<name>-public.tar.gz, for other
#                people (build/package.py). `make package` also makes the
#                private one
#
# KISSSRC_NODISCS=1 (make NODISCS=1): without the retail game, as CI builds
# it. The binaries and the public archive are the same, but the game
# directory, out/<name>-nodiscs/, has no data of the disc and does not play.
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
if [ "${KISSSRC_NODISCS:-0}" = 1 ]; then
    RETAIL=-
    OUT="${KISSSRC_GAME_OUT:-out/kiss-legacy-release-nodiscs}"
else
    source build/retail.sh
    RETAIL="$(retail_dir)"
    retail_verify
    python3 build/assets.py check "$RETAIL"
    OUT="${KISSSRC_GAME_OUT:-out/kiss-legacy-release}"
fi

echo "######## 1. data -> $OUT"
python3 build/gamedir.py data "$RETAIL" "$OUT"

case "${KISSSRC_CFLAGS:-}" in *KISSSRC_MODERN*)
    echo "######## 1b. the open middleware (build/ext.sh)"
    bash build/ext.sh ;;
esac

echo "######## 2. compile"
bash build/compile.sh all

echo "######## 3. assemble"
E=src/engine; G=src/game
MORE=()
case "${KISSSRC_CFLAGS:-}" in *KISSSRC_MODERN*)     # M-1 (docs/MODERN.md)
    MORE=(src/launcher/Release/PsychoLauncher.exe=PsychoLauncher.exe) ;;
esac
python3 build/gamedir.py built "$OUT" "${KISSSRC_VARIANT:-legacy}" \
    $E/client/Release/client.exe=client.exe $E/server/Release/server.dll=server.dll \
    $E/d3d/Release/d3d.ren=d3d.ren $E/cdaudio/Release/cdaudio.dll=cdaudio.dll \
    $E/ima/Release/ima.dll=ima.dll $E/DE_Msg/Release/DE_Msg.dll=DE_Msg.dll \
    $G/ClientShellDLL/Release/cshell.dll=cshell.dll $G/ObjectDLL/Release/object.lto=object.lto \
    $G/ClientRes/Release/cres.dll=cres.dll $G/ServerRes/Release/sres.dll=sres.dll \
    src/launcher/Release/psycho.exe=psycho.exe src/server/Release/dedicated.exe=dedicated.exe "${MORE[@]}"

echo "######## 4. audit"
python3 ext/tools/retailextract.py audit "$OUT"

if [ "$RETAIL" = - ]; then
    echo "Built without the retail game (make NODISCS=1): it has no data of the disc." > "$OUT/NOT-PLAYABLE.txt"
fi

echo "######## 5. package"
python3 build/package.py "$OUT" public

echo "######## done: $OUT"
[ "$RETAIL" != - ] || exit 0
echo "Start the game with $OUT/linux-run.sh (Wine), or windows-run.bat on Windows."
