#!/usr/bin/env bash
# Compile one object of the tree, in the build container, for the
# reconstruction loop:
#
#   build/one.sh src/engine/server/Release/servermgr.obj [more objects...]
#   ext/tools/fndiff.py <retail address> src/engine/server/Release/servermgr.obj <function>
#
# It runs build/build.mk in this tree (not the release tree of
# build/compile.sh: the objects are the same, the KISSSRC_MODERN and
# KISSSRC_DEBUG blocks aside). Several sessions can run it at the same
# time: a lock (out/one.lock) lets one compile run at a time, so they do
# not share the Wine prefix and out/build/ at once.
set -eu
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$REPO"
[ $# -gt 0 ] || { echo "usage: build/one.sh <object>..."; exit 2; }
mkdir -p out
exec 9>out/one.lock
flock 9
docker run --rm --init -u "$(id -u):$(id -g)" -e HOME=/tmp/home \
    -v "$REPO:/repo" -w /repo kisssrc-build \
    make -s -f build/build.mk "$@"
