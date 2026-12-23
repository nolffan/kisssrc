# Source this to get the build environment: Visual C++ 6.0 in the revisions
# that built the game, under Wine (progress/COMPILERS.md). It runs inside
# the build container (docker/Dockerfile; `make shell` gives you one), where
# Wine is on PATH and the toolchains are ext/toolchains/ in this checkout
# (ext/toolchains/README.md). The compile and link command lines themselves
# are build/build.mk's.

REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
if ! command -v wine >/dev/null 2>&1; then
    echo "error: wine is not on PATH -- run this inside the build container (make shell)" >&2
    return 1 2>/dev/null || exit 1
fi

# The variant macros ext/tools/releasesrc.py resolves, and the directories
# the project files put their outputs in (each a build output, never a
# source).
export RELEASESRC_VARIANTS="KISSSRC_MODERN KISSSRC_DEBUG"
export RELEASESRC_OUTPUT_DIRS="release debug"

# Extra flags for every compile, link and resource compile, for the debug
# and modern builds (docs/PLAN.md, package 3: build/variant.sh, not made
# yet). Empty otherwise -- and the legacy build's command lines are then
# exactly what the project files say.
export KISSSRC_CFLAGS="${KISSSRC_CFLAGS:-}"
export KISSSRC_LDFLAGS="${KISSSRC_LDFLAGS:-}"
export KISSSRC_RCFLAGS="${KISSSRC_RCFLAGS:-}"
# They are allowed only in the trees of the variants (out/build-*/):
# anywhere else they would put KISSSRC_DEBUG or KISSSRC_MODERN code into the
# binaries `make progress` scores, which must be the legacy build.
if [ -n "$KISSSRC_CFLAGS$KISSSRC_LDFLAGS$KISSSRC_RCFLAGS" ]; then
    case "$REPO" in
        */out/build-*) ;;
        *) echo "error: KISSSRC_CFLAGS / LDFLAGS / RCFLAGS are set, but this is not a" >&2
           echo "       variant's tree ($REPO). Unset them." >&2
           return 1 2>/dev/null || exit 1 ;;
    esac
fi

# The legacy build compiles src/ WITHOUT its KISSSRC_MODERN /
# KISSSRC_DEBUG blocks, not merely
# with them switched off: a block the compiler skips still moves the lines
# below it, and the compiler lets the
# layout of a file decide where some out-of-line inline functions go
# (ext/tools/releasesrc.py; nolfsrc's lesson).
# build/compile.sh calls this first, with its own arguments. In a checkout
# it brings out/release-tree/ up to date -- src/ with those blocks resolved
# as the legacy build sees them, the same build/ and ext/tools/, this
# checkout's build outputs -- runs the script there, copies the build
# outputs back into this checkout's src/ (where `make progress` reads them)
# and exits with the script's status. In a build/variant.sh tree
# (out/build-*/, which must see the blocks), or in the release tree, it
# does nothing.
kisssrc_release_tree() {
    [ -n "${KISSSRC_IN_RELEASE_TREE:-}" ] && return 0
    case "$REPO" in */out/build-*) return 0 ;; esac
    local tree="$REPO/out/release-tree" script rc=0
    script="$(basename "${BASH_SOURCE[1]}")"
    mkdir -p "$tree"
    python3 "$REPO/ext/tools/releasesrc.py" sync "$REPO/src" "$tree/src" || exit 1
    python3 "$REPO/ext/tools/releasesrc.py" outputs "$REPO/src" "$tree/src" || exit 1
    rm -rf "$tree/build" "$tree/ext/tools"
    mkdir -p "$tree/ext"
    tar -C "$REPO" -cf - --exclude='__pycache__' --exclude=.git build ext/tools | tar -C "$tree" -xf -
    [ -L "$tree/progress" ] || ln -s ../../progress "$tree/progress"
    [ -L "$tree/assets" ] || ln -s ../../assets "$tree/assets"
    [ -L "$tree/ext/toolchains" ] || ln -s ../../../ext/toolchains "$tree/ext/toolchains"
    ( cd "$tree" && KISSSRC_IN_RELEASE_TREE=1 bash "build/$script" "$@" ) || rc=$?
    python3 "$REPO/ext/tools/releasesrc.py" outputs "$tree/src" "$REPO/src" || exit 1
    exit $rc
}

# Compile and link through build/build.mk, in this tree: every listed
# target, KISSSRC_JOBS at a time (default: one per CPU), each job's output
# kept together.
kisssrc_make() {
    make -C "$REPO" -f build/build.mk --no-print-directory -Otarget \
        -j"${KISSSRC_JOBS:-$(nproc)}" "$@"
}
