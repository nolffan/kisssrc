#!/usr/bin/env bash
# Copy the retail binaries that the scoreboard scores (progress/targets.py)
# from the installed retail game (build/retail.sh) into out/reference/,
# with their function and vtable tables (<stem>-functions.csv,
# <stem>-vtables.csv), for the checks that compare our build against them.
# Every one of them is a loose file in the game directory: no REZ archive
# of the game holds code. Nothing in the build reads them, and nothing in
# out/reference/ is ever run.
#
#   build/reference.sh            (in the build container, or on a host with
#                                  Python 3; no Wine involved)
set -e
cd "$(dirname "${BASH_SOURCE[0]}")/.."
source build/retail.sh
game="$(retail_dir)/game"

# <stem>:<file>, as progress/targets.py names them. Not scored: Miles
# (mss32.dll, MSS16.DLL, the .M3D providers, Miles/), Smacker
# (smackw32.dll) and AphexInstallFull10b5.EXE (an installer the 1.12 patch
# runs), which are third-party.
IMAGES="client:client.exe server:server.dll d3d:d3d.ren cdaudio:cdaudio.dll ima:ima.dll
        DE_Msg:DE_Msg.dll psycho:psycho.exe dedicated:dedicated.exe
        cshell:cshell.dll object:object.lto cres:cres.dll sres:sres.dll"

mkdir -p out/reference
for pair in $IMAGES; do
    cp -f "$game/${pair#*:}" "out/reference/${pair#*:}"
done

# The function table of each image with code (ext/tools/enumfuncs.py
# --csv): addr, size, how the start was found, and the name an export gives
# it. The reconstruction tools read these; like the images, they are
# derived, never committed.
for pair in $IMAGES; do
    case "${pair%%:*}" in DE_Msg|cres|sres) continue ;; esac
    python3 ext/tools/enumfuncs.py "out/reference/${pair#*:}" \
        --csv "out/reference/${pair%%:*}-functions.csv" | tail -1
done
# ... and the vtables of the C++ images, one row per slot
# (ext/tools/vtabaudit.py), which ext/tools/vtabcheck.py compares our
# linked images against.
for pair in client:client.exe server:server.dll d3d:d3d.ren cdaudio:cdaudio.dll ima:ima.dll \
            psycho:psycho.exe dedicated:dedicated.exe cshell:cshell.dll object:object.lto; do
    python3 ext/tools/vtabaudit.py "out/reference/${pair#*:}" \
        --csv="out/reference/${pair%%:*}-vtables.csv" | tail -1
done
