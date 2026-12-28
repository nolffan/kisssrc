# build/build.mk -- every compile and link of the game, as one Makefile.
#
# The projects of the workspace build/Kiss.dsw, as Developer Studio would
# build their "Release" configurations: ext/tools/dsp2mk.py reads the
# workspace and its project files and writes the rules (out/build/*.mk) --
# every compile with the flags its project gives it, one source per
# compile, every link. `make -j` then runs the projects at once, and a
# rebuild redoes only what changed: an object is rebuilt when its source, a
# header it includes (ext/tools/mkdeps.py finds them), or its command line
# changes (the line is kept in <object>.cmd), a binary when any of its
# inputs does. The machinery is shogosrc's.
#
# Run it from the root of the tree, as build/compile.sh does:
#
#   make -f build/build.mk -j<N> [target...]
#
# Targets: all (the default); a project by its workspace name (client,
# server, d3d, cdaudio, ima, dedicated, DE_Msg, ClientRes, ServerRes, and the libraries
# that they link); any single output.
#
# The compilers see the tree's src/ as drive S: and ext/toolchains/ as T:,
# so they see the same paths wherever the tree is.
#
# From the environment (empty for the legacy build, whose command lines are
# then exactly the project files' ones):
#   KISSSRC_CFLAGS   appended to every compile
#   KISSSRC_LDFLAGS  put first on every link
#   KISSSRC_RCFLAGS  put first on every resource compile

ROOT := $(CURDIR)
SHELL := /bin/bash
.SUFFIXES:
.DELETE_ON_ERROR:
MAKEFLAGS += --no-builtin-rules --no-builtin-variables
.DEFAULT_GOAL := all

ifeq ($(wildcard $(ROOT)/build/Kiss.dsw),)
$(error run build/build.mk from the root of a tree, as build/compile.sh does)
endif

empty :=
space := $(empty) $(empty)
comma := ,
tab := $(empty)	$(empty)
define nl


endef
# one shell word per make word, quoted: Windows paths keep their backslashes
q = $(foreach w,$(1),'$(subst ','\'',$(w))')

KISSSRC_CFLAGS  ?=
KISSSRC_LDFLAGS ?=
KISSSRC_RCFLAGS ?=
# The modern build (KISSSRC_MODERN, build/variant.sh) adds objects and
# programs (docs/MODERN.md). In the legacy build, this is empty.
MODERN := $(if $(findstring KISSSRC_MODERN,$(KISSSRC_CFLAGS)),1)

# ---------------------------------------------------------------------------
# Wine and the toolchains
export WINEDEBUG := -all
export WINEDLLOVERRIDES := mscoree,mshtml=
WINE := wine
PFX := $(ROOT)/out/wine-build

# The compilers: Visual C++ 6.0 in the revision that each binary's Rich
# header names (progress/COMPILERS.md), each with its own headers and
# libraries: RTM (8168), Service Pack 3 (8447), Service Pack 4 (8799).
TC   := $(ROOT)/ext/toolchains
RTM  := msvc-6.00-8168
SP3  := msvc-6.00-8447
SP4  := msvc-6.00-8799
RC   := $(TC)/msvc-6.00-9782/Common/MSDev98/Bin/RC.EXE
# The DirectX SDK of each project comes first on its paths.
DX6  := $(TC)/dxsdk-6.0
DX8  := $(TC)/dxsdk-8.0

# Windows paths: src/ is S:, ext/toolchains/ T:, the rest Z:
wz = z:$(subst /,\,$(1))
ws = $(if $(filter $(ROOT)/src $(ROOT)/src/%,$(1)),s:$(subst /,\,$(patsubst $(ROOT)/src%,%,$(1))),$(if $(filter $(TC) $(TC)/%,$(1)),t:$(subst /,\,$(patsubst $(TC)%,%,$(1))),$(call wz,$(1))))

# The environment of a tool run: $(call vc_env,<the VC6 tree>,<the DirectX
# SDK of the headers>,<the DirectX SDK of the libraries>,<more LIB>)
vc_env = WINEPREFIX=$(PFX) WINEPATH='$(call ws,$(TC)/$(1))\BIN' \
    INCLUDE='$(call ws,$(2))\include;$(call ws,$(TC)/$(1))\INCLUDE;$(call ws,$(TC)/$(1))\MFC\INCLUDE' \
    LIB='$(call ws,$(3))\lib;$(call ws,$(TC)/$(1))\LIB;$(call ws,$(TC)/$(1))\MFC\LIB$(4)'

# The linker with Microsoft's C runtime. When the linker folds identical
# functions into one copy (/OPT:ICF), it sorts them with the C runtime's
# qsort. Wine's msvcrt.dll sorts equal elements into a different order from
# Microsoft's, so under Wine the kept copies, and with them the address of
# every function after them, are not retail's (found for shogosrc). The VC6
# trees have no msvcrt.dll. So each linker runs from out/linkbin/<tree>/,
# which holds the tree's tools and the msvcrt.dll of msvc-5.00-7303.
LINK_ENV := WINEDLLOVERRIDES='mscoree,mshtml=;msvcrt=n'
LINKBIN  := $(ROOT)/out/linkbin
NATIVE_MSVCRT := $(TC)/msvc-5.00-7303/BIN/msvcrt.dll
LINKBINS := $(foreach t,$(RTM) $(SP3) $(SP4),$(LINKBIN)/$(t)/.ready)
$(LINKBINS): $(LINKBIN)/%/.ready: $(TC)/%/BIN/link.exe $(NATIVE_MSVCRT)
	@echo "   LINKBIN $*"
	@mkdir -p $(@D) && cp -f $(TC)/$*/BIN/{link,lib,cvtres}.exe $(TC)/$*/BIN/mspdb60.dll $(NATIVE_MSVCRT) $(@D)/ && touch $@

# $(call project,<name>,<VC6 tree>,<headers' SDK>,<libraries' SDK>,<more LIB>)
define project
CL_$(1) := $(TC)/$(2)/BIN/cl.exe
ENV_$(1) := $$(call vc_env,$(2),$(3),$(4),$(5))
LINK_$(1) := $(LINKBIN)/$(2)/link.exe
LIBEXE_$(1) := $(LINKBIN)/$(2)/lib.exe
endef

# The static libraries: VC6 RTM. The Rich headers of client.exe, server.dll
# and ima.dll count C++ objects of 8168 beside their own 8799 or 8447
# ones, more than the C runtime has.
$(foreach p,StdLith RezMgr Lith RedMgr IMAMgr,$(eval $(call project,$(p),$(RTM),$(DX6),$(DX6))))
# client.exe links the DirectX 8.0 SDK (progress/COMPILERS.md); its Miles
# libraries are in out/build/engine/ (below). SP4's link.exe is SP3's (8447).
$(eval $(call project,client,$(SP4),$(DX8),$(DX8),;$(call ws,$(ROOT)/out/build/engine)))
$(eval $(call project,server,$(SP3),$(DX6),$(DX6)))
$(eval $(call project,d3d,$(SP3),$(DX6),$(DX6)))
$(eval $(call project,cdaudio,$(RTM),$(DX6),$(DX6)))
$(eval $(call project,ima,$(SP3),$(DX6),$(DX6)))
$(eval $(call project,launcher,$(SP3),$(DX6),$(DX6)))
$(eval $(call project,dedicated,$(SP3),$(DX6),$(DX6)))
# The game (SP4)
$(eval $(call project,ObjectDLL,$(SP4),$(DX6),$(DX6)))
# cshell.dll has the GUIDs of the dmusici.h of the DirectX 8 SDK.
$(eval $(call project,ClientShellDLL,$(SP4),$(DX8),$(DX8)))
# The resource-only DLLs: one 8447 object each, and the C runtime
$(foreach p,DE_Msg ClientRes ServerRes,$(eval $(call project,$(p),$(SP3),$(DX6),$(DX6))))
# What a project that is not named above would get
CL       := $(CL_server)
ENV_GAME := $(ENV_server)
LINK     := $(LINK_server)
LIBEXE   := $(LIBEXE_server)

# The prefix: made the first time, then only checked; every tool run waits
# for it (an order-only prerequisite, so it causes no rebuild). Then a
# wineserver for the prefix starts before any tool runs, and it stays 60
# seconds after the last one stops (-p60). Without it, the parallel jobs
# start the server themselves, and a build from a new prefix hung three
# times (all processes waiting, no CPU); with it, it did not hang again.
# A server that runs already makes it exit 2, which is no error.
# The first Wine program also starts Wine's services, and they keep its
# output open until the server stops. A tool's recipe reads the tool's
# output to its end, so a build waited 60 seconds for them. Thus a program
# without an output starts them here.
$(PFX)/.ready:
	@echo "   WINE prefix $(@D)"
	@mkdir -p $(@D) && export WINEPREFIX=$(@D) && { $(WINE) wineboot -i >/dev/null 2>&1; \
	  for v in TEMP TMP; do $(WINE) reg add 'HKCU\Environment' /v $$v /t REG_SZ /d 'C:\windows\temp' /f >/dev/null 2>&1; done; \
	  wineserver -w; } && test -f $(@D)/system.reg && touch $@
.PHONY: wine-drives FORCE
wine-drives: $(PFX)/.ready $(LINKBINS)
	@ln -sfn $(ROOT)/src $(PFX)/dosdevices/s:
	@ln -sfn $(TC) $(PFX)/dosdevices/t:
	@WINEPREFIX=$(PFX) wineserver -p60 || [ $$? = 2 ]
	@WINEPREFIX=$(PFX) $(WINE) cmd /c exit </dev/null >/dev/null 2>&1

# ---------------------------------------------------------------------------
# The machinery
#
# Every output's command is a variable, cmd_<output>, that the rule runs and
# keeps in <output>.cmd. An output whose command differs from the kept one
# is rebuilt (FORCE): a changed flag, a file added to a link.
cmd_changed = $(call str_ne,$(strip $(cmd_$(1))),$(strip $(file <$(1).cmd)),FORCE)
str_ne = $(if $(subst x$(1),,x$(2))$(subst x$(2),,x$(1)),$(3))

OBJECTS :=
DEPSPEC :=
TOOLS :=

# $(call compile,<object>,<working dir>,<source as spelled>,<env>,<exe>,<flags>,<prefix>)
# One compile: `<exe> <flags> <source> $(KISSSRC_CFLAGS)` in <working dir>.
define compile
OBJECTS += $(1)
cmd_$(1) := cd $(2) && $(4) $(WINE) $(5) $(call q,$(6) $(3) $(KISSSRC_CFLAGS))
DEPSPEC += $(subst $(space),|,$(1)$(tab)$(2)$(tab)$(3)$(tab)$(strip $(6)))
$(1): $$(call cmd_changed,$(1)) | $(7)
endef

# $(call tool,<output>,<prerequisites>,<command>): any other build step
define tool
cmd_$(1) := $(3)
$(1): $$(call cmd_changed,$(1)) $(2)
TOOLS += $(1)
endef

# $(call rcfile,<res>,<project dir>,<rc as spelled>,<rc in the tree>,<flags>)
define rcfile
DEPSPEC += $(subst $(space),|,$(1)$(tab)$(2)$(tab)$(3)$(tab)$(strip $(KISSSRC_RCFLAGS) $(5)))
$(call tool,$(1),$(4) | wine-drives,\
    cd $(2) && $(ENV_GAME) $(WINE) $(RC) $(KISSSRC_RCFLAGS) $(call q,$(5) $(3)))
endef

# $(call library,<lib>,<project dir>,<flags>,<objects>,<objects as the project dir sees them>,<env>,<lib.exe>)
define library
$(call tool,$(1),$(4) | wine-drives,\
    cd $(2) && { printf '%s\n' $(call q,$(3) $(subst /,\,$(5))) > $(1:%=$(ROOT)/%).rsp; } && \
    $(6) $(LINK_ENV) $(WINE) $(7) '@$(call ws,$(ROOT)/$(1)).rsp')
endef

# $(call binary,<dll or exe>,<project dir>,<flags>,<prerequisites>,<inputs as the project dir sees them>,
#   <the libraries' precompiled-header objects>,<env>,<link.exe>)
# Through a response file, as Developer Studio links; with a map beside it
# (the scoreboard reads both: progress/README.md).
# Links in one Wine prefix run one at a time (LINK_LOCK): two links at once
# can take the same temporary file name and one stops with LNK1104
# ("cannot open file C:\windows\temp\lnk3"), or hangs, as blood2src and
# avp2src found. The lock is beside the prefix, so each build tree
# (release and each variant) has its own. The compiles still run in
# parallel.
LINK_LOCK := flock $(PFX)/../link.lock
define binary
$(call tool,$(1),$(4) | wine-drives,\
    cd $(2) && { printf '%s\n' $(call q,$(KISSSRC_LDFLAGS) $(3) /map:$(call ws,$(ROOT)/$(basename $(1))).map $(subst /,\,$(5))) > $(1:%=$(ROOT)/%).rsp; } && \
    $(7) $(LINK_ENV) $(LINK_LOCK) $(WINE) $(8) '@$(call ws,$(ROOT)/$(1)).rsp')
endef

# $(call custom,<outputs>,<input>,<project dir>,<commands>): a source's
# custom build step, its commands run by cmd.exe
define custom
$(1) &: $(2) | wine-drives
	@echo "   GEN  $(1)"
	@cd $(3) && $(ENV_GAME) $(WINE) cmd /c $(call q,$(4)) >/dev/null
endef

# ---------------------------------------------------------------------------
# The projects (ext/tools/dsp2mk.py)

# M-21 (docs/MODERN.md): the modern d3d.ren draws with Direct3D 9. The
# drawing code is the same; src/engine/d3d9/ has the DirectDraw 6 and
# Direct3D 6 objects that it uses. ddemu.cpp includes the DirectX 6 headers,
# d9_device.cpp the DirectX 9 headers (the two sets have the same names).
D3D9_DIR := src/engine/d3d9
XLIBS_d3d := $(if $(MODERN),src/engine/d3d/Release/d3d_modern.obj $(D3D9_DIR)/Release/ddemu.obj $(D3D9_DIR)/Release/d9_device.obj)

# M-1: psycho.exe starts the game, PsychoLauncher.exe is the launcher.
M1_DIR := src/modern/launcher
XLIBS_launcher := $(if $(MODERN),$(M1_DIR)/Release/m1_game.obj)

DEPDIR := $(ROOT)/out/build
$(shell mkdir -p $(DEPDIR)/engine)
PROJECTS :=
WANTED := StdLith RezMgr Lith RedMgr IMAMgr client server d3d cdaudio ima dedicated DE_Msg ClientRes ServerRes launcher ObjectDLL ClientShellDLL
DSP_OK := $(shell python3 ext/tools/dsp2mk.py --drive s=src build/Kiss.dsw Release $(DEPDIR)/Kiss.mk $(WANTED) 2>$(DEPDIR)/dsp2mk.log && echo ok)
ifneq ($(DSP_OK),ok)
$(error ext/tools/dsp2mk.py failed: $(file <$(DEPDIR)/dsp2mk.log))
endif
include $(DEPDIR)/Kiss.mk

ifneq ($(MODERN),)
D3D9_CL := /nologo /MT /W3 /O2 /Ob2 /I ..\inc /I ..\..\AppHeaders /I ..\lib\StdLith /D WIN32 /D NDEBUG /D _WINDOWS /D LT_RENDER_BUILD
$(eval $(call compile,src/engine/d3d/Release/d3d_modern.obj,src/engine/d3d,d3d_modern.cpp,$(ENV_d3d),$(CL_d3d),$(D3D9_CL) /FoRelease\d3d_modern.obj /c,wine-drives))
$(eval $(call compile,$(D3D9_DIR)/Release/ddemu.obj,$(D3D9_DIR),ddemu.cpp,$(ENV_d3d),$(CL_d3d),$(D3D9_CL) /FoRelease\ddemu.obj /c,wine-drives))
$(eval $(call compile,$(D3D9_DIR)/Release/d9_device.obj,$(D3D9_DIR),d9_device.cpp,$(call vc_env,$(SP3),$(TC)/dxsdk-9.0,$(TC)/dxsdk-9.0),$(CL_d3d),$(D3D9_CL) /FoRelease\d9_device.obj /c,wine-drives))

M1_CL := /nologo /MT /W3 /O2 /D WIN32 /D NDEBUG /D _WINDOWS
$(eval $(call compile,$(M1_DIR)/Release/m1_game.obj,$(M1_DIR),m1_direct.cpp,$(ENV_launcher),$(CL_launcher),$(M1_CL) /D M1_DIRECT=1 /FoRelease\m1_game.obj /c,wine-drives))
$(eval $(call compile,$(M1_DIR)/Release/m1_launcher.obj,$(M1_DIR),m1_direct.cpp,$(ENV_launcher),$(CL_launcher),$(M1_CL) /D M1_DIRECT=0 /FoRelease\m1_launcher.obj /c,wine-drives))
M1_OBJS := $(P_launcher_OBJS) src/launcher/Release/Psycho.res $(M1_DIR)/Release/m1_launcher.obj
$(eval $(call binary,src/launcher/Release/PsychoLauncher.exe,src/launcher,winmm.lib /nologo /subsystem:windows /machine:I386 /out:Release/PsychoLauncher.exe,$(M1_OBJS),$(foreach o,$(M1_OBJS),$(call ws,$(ROOT)/$(o))),,$(ENV_launcher),$(LINK_launcher)))
WANTED += src/launcher/Release/PsychoLauncher.exe
endif

.PHONY: all game
all: game
game: $(WANTED)

# client.exe's Miles import libraries: mss32.lib (LIB /DEF) gives the import
# descriptor, and mss32dec.lib (ext/tools/mkimplib.py) the imports, by the
# decorated names that retail has (_AIL_startup@0 and so on).
# RTM's tools make mss32.lib, as they made retail's: the Rich header of
# client.exe has its three objects with build 8168.
MSS32_DEF := src/engine/client/libs/mss32.def
MSS32_DECORATED := $(shell sed -n "s/^ *\(AIL_[A-Za-z0-9_]*@[0-9]*\) *$$/_\1/p" $(MSS32_DEF))
$(eval $(call tool,out/build/engine/mss32.lib,$(MSS32_DEF) | wine-drives,\
    cd src/engine/client && $(ENV_StdLith) $(LINK_ENV) $(WINE) $(LIBEXE_StdLith) /nologo /machine:i386 '/def:libs\mss32.def' \
    '/out:$(call ws,$(ROOT)/out/build/engine)\mss32.lib' >/dev/null))
$(eval $(call tool,out/build/engine/mss32dec.lib,$(MSS32_DEF),\
    python3 ext/tools/mkimplib.py --keep-decoration out/build/engine/mss32dec.lib mss32.dll $(MSS32_DECORATED) >/dev/null))
src/engine/client/Release/client.exe: out/build/engine/mss32dec.lib out/build/engine/mss32.lib
# ima.dll's import libraries (IMA's imusic25.dll and msynth25.dll): LIB
# /DEF gives the hints that retail has. They are not in git.
IMA_DIR := src/engine/ima
$(foreach l,imusic25 msynth25,$(eval $(call tool,$(IMA_DIR)/libs/$(l).lib,$(IMA_DIR)/libs/$(l).def | wine-drives,\
    cd $(IMA_DIR) && $(ENV_ima) $(LINK_ENV) $(WINE) $(LIBEXE_ima) /nologo /machine:i386 '/def:libs\$(l).def' '/out:libs\$(l).lib' >/dev/null)))
$(IMA_DIR)/Release/ima.dll: $(IMA_DIR)/libs/imusic25.lib $(IMA_DIR)/libs/msynth25.lib
# d3d.dsp names StdLith.lib by its path on its link line
src/engine/d3d/Release/d3d.ren: src/engine/lib/StdLith/Release/StdLith.lib

# ---------------------------------------------------------------------------
# The rules all compiles and tools share

dups := $(strip $(foreach o,$(sort $(OBJECTS)),$(if $(word 2,$(filter $(o),$(OBJECTS))),$(o))))
ifneq ($(dups),)
$(error two sources compile to one object: $(dups))
endif

# Under Wine, a compile that uses a precompiled header now and then dies
# with C1001 (an internal compiler error) or C1060 ("out of heap space")
# while other compiles run (nolfsrc, avp2src); the same compile run again
# succeeds, and gives the same object. Those two are retried, up to three
# tries in all (said so in the log); any other error fails the build.
$(OBJECTS):
	@echo "   CC   $@"
	@mkdir -p $(@D) && rm -f $@
	@for try in 1 2 3; do \
	  out=$$( { $(cmd_$@); } 2>&1 ); rc=$$?; \
	  if [ $$rc = 0 ] || [ $$try = 3 ] || ! grep -qE 'error C10(01|60)' <<< "$$out"; then printf '%s\n' "$$out"; break; fi; \
	  echo "   CC   $@: $$(grep -oE 'error C10(01|60)' <<< "$$out" | head -1), compiling it again"; rm -f $@; \
	done; exit $$rc
	@test -f $@ || { echo "error: $@ was not built" >&2; exit 1; }
	@printf '%s\n' '$(subst ','\'',$(cmd_$@))' > $@.cmd

$(TOOLS):
	@echo "   GEN  $@"
	@mkdir -p $(@D) && rm -f $@
	@$(cmd_$@)
	@test -f $@ || { echo "error: $@ was not built" >&2; exit 1; }
	@printf '%s\n' '$(subst ','\'',$(cmd_$@))' > $@.cmd

FORCE:

# The retail art of the launcher and of client.exe is committed in
# assets/art/launcher/ and assets/art/client/. The
# compilers see only src/ (as a drive), thus each run copies the art that
# changed to src/launcher/res/ and src/engine/client/res/ (git-ignored), before the dependencies.
ART_OK := $(shell mkdir -p src/launcher/res src/engine/client/res && cp -pu assets/art/launcher/* src/launcher/res/ && cp -pu assets/art/client/* src/engine/client/res/ && echo ok)
ifneq ($(ART_OK),ok)
$(error cannot copy assets/art/ to the res/ directories)
endif

# Header dependencies (ext/tools/mkdeps.py), brought up to date on every run
$(file >$(DEPDIR)/deps.spec,$(subst |, ,$(subst $(space),$(nl),$(DEPSPEC))))
DEPS_OK := $(shell MKDEPS_PROJECT_INCLUDE=src/AppHeaders MKDEPS_DRIVES="s=src t=ext/toolchains" \
    python3 ext/tools/mkdeps.py $(DEPDIR)/deps.spec $(DEPDIR)/deps.mk && echo ok)
ifneq ($(DEPS_OK),ok)
$(error ext/tools/mkdeps.py failed)
endif
include $(DEPDIR)/deps.mk
