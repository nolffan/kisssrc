# KISS Psycho Circus: The Nightmare Child, built from source.
#
#   make          the retail game (once), then the build: the game directory
#                 out/kiss-legacy-release/ (build/all.sh)
#   make retail   install the retail game from your disc image and the two
#                 patches (once), and check it
#   make help     everything else
#
# Needs only docker on the host, the submodules (`git submodule update
# --init`): ext/toolchains/, the compilers (ext/toolchains/README.md);
# ext/tools/, the reconstruction tools -- and your own image of the disc and
# the two patch programs, in isos/ (or KISSSRC_ISOS=<dir>), from which `make
# retail` installs the retail game (build/discs.py). Every step runs in a
# throwaway container of the image docker/Dockerfile describes, with this
# checkout mounted at /repo, as you.

# NODISCS=1: build without the retail game, any variant, as CI does: into
# out/<name>-nodiscs/, which does not play, and out/<name>-public.tar.gz.
NODISCS ?=

IMAGE     ?= kisssrc-build
CONTAINER ?= kisssrc-build

# Your disc image and patches, if they are not in isos/:
# KISSSRC_ISOS=<directory> (mounted read-only). KISSSRC_IMAGE_CHECK=0
# accepts a disc image that is not in isos/SHA256SUMS (every installed file
# is still checked).
KISSSRC_ISOS ?=
ISO_MOUNT := $(if $(KISSSRC_ISOS),-v $(abspath $(KISSSRC_ISOS)):/isos:ro -e KISSSRC_ISOS=/isos)

DOCKER_RUN = $(call DOCKER_OPTS,$(CONTAINER)) $(IMAGE)
DOCKER_OPTS = docker run --rm --init --name $(1) \
	-u $(shell id -u):$(shell id -g) -e HOME=/tmp/home \
	$(if $(filter 1,$(NODISCS)),-e KISSSRC_NODISCS=1) \
	$(if $(KISSSRC_IMAGE_CHECK),-e KISSSRC_IMAGE_CHECK=$(KISSSRC_IMAGE_CHECK)) \
	$(if $(KISSSRC_SKIP_RETAIL_CHECK),-e KISSSRC_SKIP_RETAIL_CHECK=$(KISSSRC_SKIP_RETAIL_CHECK)) \
	-v $(CURDIR):/repo -w /repo $(ISO_MOUNT)

.PHONY: all debug modern modern-debug compile image retail retail-list reference progress progress-update progress-ci test mptest sweep package ci \
	check-tools check-ext check-toolchain shell clean distclean help

all: check-tools check-toolchain retail
	$(DOCKER_RUN) bash build/all.sh

# The debug build (build/variant.sh), into out/kiss-legacy-debug/.
debug: check-tools check-toolchain retail
	$(DOCKER_RUN) bash build/variant.sh debug

# The modern build (docs/MODERN.md), into out/kiss-modern-release/ and, with
# symbols and a crash log, out/kiss-modern-debug/.
modern modern-debug: check-tools check-toolchain check-ext retail
	$(DOCKER_RUN) bash build/variant.sh $@

# What CI runs for the legacy build (.github/workflows/ci.yml).
ci:
	$(MAKE) --no-print-directory NODISCS=1 all
	$(MAKE) --no-print-directory progress-ci

# The two archives of a game directory that is there (build/package.py).
# PACKAGE: which game directory. The private one has the data of your disc.
PACKAGE ?= out/kiss-modern-release
package: image
	$(DOCKER_RUN) python3 build/package.py $(PACKAGE) public private

# The compilers the build uses (progress/COMPILERS.md, build/build.mk):
# Visual C++ 6.0 RTM, SP3 and SP4, the msvcrt.dll of VC5 SP3 (for the
# linkers), and the DirectX 6.0 and 8.0 SDKs.
TOOLCHAIN_FILES = $(foreach t,8168 8447 8799,ext/toolchains/msvc-6.00-$(t)/BIN/cl.exe \
	ext/toolchains/msvc-6.00-$(t)/BIN/link.exe ext/toolchains/msvc-6.00-$(t)/LIB/libcmt.lib) \
	ext/toolchains/msvc-6.00-8168/MFC/LIB/nafxcw.lib ext/toolchains/msvc-5.00-7303/BIN/msvcrt.dll \
	ext/toolchains/dxsdk-6.0/include/ddraw.h ext/toolchains/dxsdk-8.0/lib/dinput.lib

help:
	@echo "make            make retail, then build/all.sh: compile everything and make the"
	@echo "                game directory out/kiss-legacy-release/, which you can play"
	@echo "make debug      the same with symbols and a crash log, out/kiss-legacy-debug/"
	@echo "make modern     the modern build (docs/MODERN.md), out/kiss-modern-release/"
	@echo "make modern-debug  the same with symbols and a crash log, out/kiss-modern-debug/"
	@echo "make package    the public and the private archive of PACKAGE=<game directory>"
	@echo "                (out/kiss-modern-release)"
	@echo "make ci         what CI runs for the legacy build: make NODISCS=1, make progress-ci"
	@echo "make compile    compile and link what has source, in src/ (TARGETS=<build/build.mk's"
	@echo "                targets>, e.g. TARGETS=server; all by default)"
	@echo "make retail     install the retail game, KISS Psycho Circus (Europe) with the"
	@echo "                1.12 and 1.13 patches, from your disc image and the patches in"
	@echo "                isos/ into out/retail/kiss-eu-1.13/game/ (once), and check it"
	@echo "                against build/retail-files.txt"
	@echo "make retail-list  write build/retail-files.txt again from the disc image and"
	@echo "                the patches (build/discs.py scan; only when what the install takes"
	@echo "                changes)"
	@echo "make reference  copy the retail binaries and their function tables into out/reference/"
	@echo "make progress   score the build against the retail binaries; fails if a"
	@echo "                function recorded in progress/identical.txt stops matching"
	@echo "make progress-update  record the score in progress/ (the table in progress/README.md)"
	@echo "make progress-ci  the check without the retail game: the build against"
	@echo "                progress/hashes/ (finds no new matches)"
	@echo "make test       start the game under Wine with the binaries of our build: the menu,"
	@echo "                a level, save and load, the movies, the launcher, a dedicated server"
	@echo "                (TESTS=<tests>, TEST_OURS=<binaries>; screenshots in out/play/)"
	@echo "                (TEST_GAME=out/kiss-modern-release: the modern build)"
	@echo "make mptest     the server list and the master server of the modern build"
	@echo "make sweep      play each level of the debug build for a short time, to find crashes"
	@echo "                (SWEEP=<pattern> SWEEP_JOBS=5)"
	@echo "make shell      a shell in the build container"
	@echo "make image      (re)build the docker image $(IMAGE)"
	@echo "make clean      remove out/ (and with it the installed retail game)"
	@echo "make distclean  clean, and remove the docker image too"
	@echo
	@echo "Variables: NODISCS=1 (build without the retail game: only the public archive)"
	@echo "           KISSSRC_ISOS=<dir> (your disc image and patches, if not in isos/)"
	@echo "           KISSSRC_IMAGE_CHECK=0 (accept a disc image not in isos/SHA256SUMS)"
	@echo "           KISSSRC_SKIP_RETAIL_CHECK=1 (do not check the installed game again)"
	@echo "           IMAGE_BUILD=0 (use the docker image as it is, as CI does)"

# IMAGE_BUILD=0: use $(IMAGE) as it is.
IMAGE_BUILD ?= 1
image:
ifeq ($(IMAGE_BUILD),0)
	@docker image inspect $(IMAGE) >/dev/null 2>&1 || \
	  { echo "error: IMAGE_BUILD=0, but there is no docker image $(IMAGE)" >&2; exit 1; }
else
	@docker build -q -t $(IMAGE) docker/ >/dev/null || \
	  { echo "error: could not build the docker image (docker/Dockerfile)" >&2; exit 1; }
endif
	@echo "== docker image $(IMAGE) ready"

# The build (build/compile.sh, build/build.mk). TARGETS: build/build.mk's
# targets (a project by its workspace name, or an output); all by default.
TARGETS ?=
compile: check-tools check-toolchain image
	$(DOCKER_RUN) bash build/compile.sh $(TARGETS)

# The retail game the build takes its data from (build/retail.sh): installed
# from your disc image and patches (isos/, or KISSSRC_ISOS) by
# build/discs.py the first time, checked against build/retail-files.txt
# every time.
retail: image
	@[ "$(NODISCS)" = 1 ] || $(DOCKER_RUN) bash -c 'source build/retail.sh && retail_install && retail_verify'

retail-list: image
	$(DOCKER_RUN) python3 build/discs.py scan

reference: check-tools retail
	$(DOCKER_RUN) bash build/reference.sh

# The scoreboard (build/progress.sh, progress/README.md). COMPLETE=1,
# COVERED=1: the stricter checks; ACCEPT_LOSSES=1: record a run that lost
# functions.
# What ext/tools/evidence.py cannot ask git for in the container (the build
# image has no git): the revision, the count of modified files and the
# submodules' revisions, from the host.
EVIDENCE_ENV = EVIDENCE_REVISION=$(shell git rev-parse HEAD 2>/dev/null) \
	EVIDENCE_MODIFIED=$(shell git status --porcelain --untracked-files=no 2>/dev/null | wc -l) \
	EVIDENCE_SUBMODULES="$(shell git submodule status 2>/dev/null | sed 's/^ *//' | tr '\n' ';')"

progress: check-tools retail
	$(DOCKER_RUN) env COMPLETE=$(COMPLETE) COVERED=$(COVERED) $(EVIDENCE_ENV) bash build/progress.sh check

progress-update: check-tools retail
	$(DOCKER_RUN) env ACCEPT_LOSSES=$(ACCEPT_LOSSES) $(EVIDENCE_ENV) bash build/progress.sh update

progress-ci: check-tools image
	$(DOCKER_RUN) bash build/progress.sh ci

# The runtime tests (build/playtest.sh, build/playtest-<test>.txt), three at a
# time, each in its own container. TEST_OURS: the binaries that come from our
# build, "all" or a list; empty for the retail game. TESTS: which tests.
# TEST_GAME: a game directory in place of the retail one, for example
# out/kiss-modern-release (then TEST_OURS is empty: it has our binaries).
TEST_GAME ?= out/retail/kiss-eu-1.13/game
TEST_OURS ?= $(if $(filter out/retail/%,$(TEST_GAME)),all)
TESTS ?= menu level save movies launcher server
TEST_WORLD_level = WORLDS\REALM0\TUTORIAL
TEST_WORLD_save  = WORLDS\REALM2\R2M1A
TEST_ENV_save     = -e PLAYTEST_ARGS="+c_ProfileName test"
TEST_ENV_movies   = -e PLAYTEST_MOVIES=1
TEST_ENV_launcher = -e PLAYTEST_PROGRAM=launcher
TEST_ENV_server   = -e PLAYTEST_ARGS="+connect 127.0.0.1:27888"
test: image
	@$(DOCKER_RUN) build/playtest.sh prefix
	@$(MAKE) --no-print-directory -k -j3 $(addprefix test-,$(TESTS))

test-%:
	@$(call DOCKER_OPTS,$(CONTAINER)-test-$*) -e PLAYTEST_NAME=$* -e PLAYTEST_OURS="$(TEST_OURS)" \
	  -e PLAYTEST_SCRIPT=build/playtest-$*.txt $(TEST_ENV_$*) $(IMAGE) \
	  timeout 300 build/playtest.sh $(TEST_GAME) \
	  '$(or $(TEST_WORLD_$*),-)' > out/play-$*.log 2>&1; rc=$$?; \
	  echo "== test $*: $$(tail -n 1 out/play-$*.log)"; exit $$rc

# The server list and the master server of the modern build (build/mptest.sh).
# The container has no network.
mptest: image
	@$(call DOCKER_OPTS,$(CONTAINER)-mptest) --network none $(IMAGE) build/mptest.sh $(MPTEST_GAME)

# Plays each level of the debug build for a short time (build/sweep.sh).
# SWEEP: a pattern for the names of the levels; SWEEP_JOBS: how many at a time;
# SWEEP_GAME: a different debug game directory (out/kiss-modern-debug).
sweep: image
	@SWEEP="$(SWEEP)" SWEEP_GAME="$(SWEEP_GAME)" SWEEP_JOBS="$(or $(SWEEP_JOBS),5)" build/sweep.sh run $(IMAGE) $(CONTAINER)

check-tools:
	@[ -f ext/tools/progress.py ] || { echo "error: ext/tools/ is empty -- run git submodule update --init" >&2; exit 1; }

check-ext:
	@for d in ext/openmiles/build.zig ext/ffmpeg/configure; do \
	  [ -f "$$d" ] || { echo "error: $$(dirname $$d)/ is empty -- run git submodule update --init" >&2; exit 1; }; \
	done

check-toolchain:
	@for f in $(TOOLCHAIN_FILES); do \
	  [ -f "$$f" ] || { echo "error: $$f is missing -- the compilers are the ext/toolchains/ submodule: run git submodule update --init (see ext/toolchains/README.md)" >&2; exit 1; }; \
	done

shell: image
	docker run --rm -it --init -u $(shell id -u):$(shell id -g) -e HOME=/tmp/home \
	  -v $(CURDIR):/repo -w /repo $(ISO_MOUNT) $(IMAGE) bash

clean:
	rm -rf out/

distclean: clean
	-docker rmi $(IMAGE)
