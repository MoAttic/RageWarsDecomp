include layout.mk
# Refuse missing matching inputs before expanding any build recipe.
MATCHING_INPUTS := RageWars.ld $(foreach v,de eu eu-x us us-rev1,$(LAYOUT_VERSIONS)/$(VDIR_$(v))/text_sizes.mk $(LAYOUT_VERSIONS)/$(VDIR_$(v))/splat.yaml)
$(foreach path,$(MATCHING_INPUTS),$(if $(wildcard $(path)),,$(error $(path) is missing from the checkout)))
# Turok: Rage Wars matching build. local.mk can override tool paths.
NAME := RageWars
VERSIONS := de eu eu-x us us-rev1
TOOLCHAIN := gcc_2_8_1_sn64
NM_DEFINE := NON_MATCHING
LABEL := [A-Za-z_.]*auto_
comma := ,
ASFLAGS := -march=vr4300 -mabi=32 -EB --no-pad-sections -mips3
AS_CPPFLAGS := -D_LANGUAGE_ASSEMBLY -Dmips -D_MIPS_SIM_ABI32=1 -D_MIPS_SIM=1 -D_LANGUAGE_C -DF3DEX_GBI_2 -I$(LAYOUT_SDK)/Libgcc -I$(LAYOUT_SDK_HEADER)
# The tools and toolchains: a variable local.mk sets wins.
ifneq ($(filter default undefined,$(origin ABUMAS)),)
ABUMAS := Tools/abumas/abumas
endif
ifneq ($(filter default undefined,$(origin AS)),)
AS := mips-linux-gnu-as
endif
ifneq ($(filter default undefined,$(origin CPP)),)
CPP := cpp
endif
ifneq ($(filter default undefined,$(origin LD)),)
LD := mips-linux-gnu-ld
endif
ifneq ($(filter default undefined,$(origin OBJCOPY)),)
OBJCOPY := mips-linux-gnu-objcopy
endif
ifneq ($(filter default undefined,$(origin SPLAT)),)
SPLAT := splat
endif
CC_gcc_2_7_2_sn64 ?= Tools/gcc-2.7.2-sn64/cc1
AS_gcc_2_7_2_sn64 ?= $(AS)
TOOLCHAIN_gcc_2_7_2_sn64 ?= Tools/gcc-2.7.2-sn64/.stamp
CC_gcc_2_8_1_sn64 ?= Tools/gcc-2.8.1-sn64/cc1
AS_gcc_2_8_1_sn64 ?= $(AS)
TOOLCHAIN_gcc_2_8_1_sn64 ?= Tools/gcc-2.8.1-sn64/.stamp
CPPFLAGS_gcc_2_7_2_sn64 := -P -undef -nostdinc -D_LANGUAGE_C -D__GNUC__=2 -D__STDARG_GCC -D_LANGUAGE_C -DF3DEX_GBI_2 -I$(LAYOUT_SDK)/Libgcc -I$(LAYOUT_SDK_HEADER)
CFLAGS_gcc_2_7_2_sn64 := -G0 -mips3 -mgp32 -mfp32 -O2 -fno-exceptions
CPPFLAGS_gcc_2_8_1_sn64 := -P -undef -nostdinc -D_LANGUAGE_C -D__GNUC__=2 -D__STDARG_GCC -D_LANGUAGE_C -DF3DEX_GBI_2 -I$(LAYOUT_SDK)/Libgcc -I$(LAYOUT_SDK_HEADER)
# Source units refuse calls to undeclared functions; gcc 2.7.2 has no such flag.
WERROR_gcc_2_8_1_sn64 := -Werror-implicit-function-declaration
CFLAGS_gcc_2_8_1_sn64 := -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mgp32 -mfp64 -mno-fix4300
STAMPS := Tools/abumas/.stamp $(TOOLCHAIN_gcc_2_7_2_sn64) $(TOOLCHAIN_gcc_2_8_1_sn64)
# The program of each toolchain in use. N64 runs a build pass of CakeUnbake.
CAKEUNBAKE ?= cakeunbake
N64 = $(CAKEUNBAKE) n64
NOALIGN_START = $(firstword $(subst :, ,$(NOALIGN)))
NOALIGN_SECTIONS = $(word 2,$(subst :, ,$(NOALIGN)))
STRIP_ALIGN = $(N64) strip-align $(@:.o=.s) --start $(NOALIGN_START)$(if $(NOALIGN_SECTIONS), --sections $(NOALIGN_SECTIONS))
define PREPROCESS_gcc_2_7_2_sn64
$(Q)$(N64) preprocess --build $(LAYOUT_BUILD) --flags $(call shq,$(PP_FLAGS)) --hdrkey $(HDRKEY) --preprocessor $(CPP) $@ $(CPPFLAGS) -MMD -MP -MF $(@:.i.ok=.d) -MT $@ $(DEFINES) $(INCLUDES) $<
endef
COMPILE_gcc_2_7_2_sn64 = $(PROGRAM_gcc_2_7_2_sn64)
PROGRAM_gcc_2_7_2_sn64 = @rotate $(@:.o=.s) $(@:.o=.s.prev) '&&' $(CC_gcc_2_7_2_sn64) -quiet $(CFLAGS) $(@:.o=.i) -o $(@:.o=.s) '&&' @nonempty $(@:.o=.s) $(if $(NOALIGN),'&&' $(STRIP_ALIGN)) $(if $(HILO),'&&' $(N64) hilo-hazard $(@:.o=.s)) '&&' @jumptable $(@:.o=.s) 80000000 '&&' @settle $(@:.o=.s) $(@:.o=.s.prev) '&&' $(ABUMAS) asn64 --as $(AS_gcc_2_7_2_sn64) $(ASFLAGS) $(ASINC) $(@:.o=.s) -o $@ $(if $(UNRELOC),'&&' $(N64) unreloc $@) $(if $(TEXTCUT),'&&' $(N64) textcut $@ $(TEXTCUT)) $(if $(DATATEXT),'&&' $(OBJCOPY) $(foreach f,$(DATATEXT),--rename-section .text.$(f)=.data.$(f)$(comma)alloc$(comma)load$(comma)readonly$(comma)data$(comma)contents) $@)
define PREPROCESS_gcc_2_8_1_sn64
$(Q)$(N64) preprocess --build $(LAYOUT_BUILD) --flags $(call shq,$(PP_FLAGS)) --hdrkey $(HDRKEY) --preprocessor $(CPP) $@ $(CPPFLAGS) -MMD -MP -MF $(@:.i.ok=.d) -MT $@ $(DEFINES) $(INCLUDES) $<
endef
COMPILE_gcc_2_8_1_sn64 = $(PROGRAM_gcc_2_8_1_sn64)
PROGRAM_gcc_2_8_1_sn64 = @rotate $(@:.o=.s) $(@:.o=.s.prev) '&&' $(CC_gcc_2_8_1_sn64) -quiet $(CFLAGS) $(if $(FSPLIT),-ffunction-sections) $(@:.o=.i) -o $(@:.o=.s) '&&' @nonempty $(@:.o=.s) $(if $(NOALIGN),'&&' $(STRIP_ALIGN)) $(if $(HILO),'&&' $(N64) hilo-hazard $(@:.o=.s)) '&&' @jumptable $(@:.o=.s) 80000000 '&&' @settle $(@:.o=.s) $(@:.o=.s.prev) '&&' $(if $(FSPLIT),@out $(@:.o=.n.s) $(ABUMAS) asn64 $(@:.o=.s) '&&' $(N64) fsplit $(@:.o=.n.s) $(@:.o=.f.s) $(addprefix --phase ,$(POOLPHASE)) '&&' $(AS_gcc_2_8_1_sn64) $(ASFLAGS) $(ASINC) $(@:.o=.f.s) -o $@,$(ABUMAS) asn64 --as $(AS_gcc_2_8_1_sn64) $(ASFLAGS) $(ASINC) $(@:.o=.s) -o $@) '&&' $(OBJCOPY) --set-section-flags .rdata=alloc,load,readonly,data,contents $@ $(if $(UNRELOC),'&&' $(N64) unreloc $@) $(if $(TEXTCUT),'&&' $(N64) textcut $@ $(TEXTCUT)) $(if $(DATATEXT),'&&' $(OBJCOPY) $(foreach f,$(DATATEXT),--rename-section .text.$(f)=.data.$(f)$(comma)alloc$(comma)load$(comma)readonly$(comma)data$(comma)contents) $@)
# The [file] rows of config.toml.
FILE.Source/Ui/Tsmos/screens.c := gcc_2_8_1_sn64
CFLAGS.Source/Ui/Tsmos/screens.c := -O0 -fno-builtin
OMIT.Source/Ui/Tsmos/screens.c := -O2 -mgas
UNRELOC.Source/Ui/Tsmos/screens.c := 1
FILE.Source/Ui/Tsmos/pakinterface_updatestartgroup.c := gcc_2_8_1_sn64
CFLAGS.Source/Ui/Tsmos/pakinterface_updatestartgroup.c := -O0
OMIT.Source/Ui/Tsmos/pakinterface_updatestartgroup.c := -O2 -mgas
UNRELOC.Source/Ui/Tsmos/pakinterface_updatestartgroup.c := 1
FILE.$(LAYOUT_SDK_HEADER)/Pr/ := gcc_2_8_1_sn64
FILE.$(LAYOUT_SDK)/LIBGCC2.c := gcc_2_8_1_sn64
CFLAGS.$(LAYOUT_SDK)/LIBGCC2.c := -mfp32
OMIT.$(LAYOUT_SDK)/LIBGCC2.c := -mfp64
FILE.$(LAYOUT_SDK)/Math/ := gcc_2_8_1_sn64
FILE.$(LAYOUT_SDK_HEADER)/ := gcc_2_8_1_sn64
FILE.$(LAYOUT_SDK)/Libgcc/ := gcc_2_8_1_sn64
FILE.$(LAYOUT_SDK)/Libsn/ := gcc_2_7_2_sn64
FILE.$(LAYOUT_SDK)/Libsn/libsn_spindelay_data.c := gcc_2_8_1_sn64
FILE.$(LAYOUT_SDK)/Libsn/libsn_writememorybyte.c := gcc_2_8_1_sn64
FILE.$(LAYOUT_SDK)/Libsn/nav_isballisticarcobstructed_data.c := gcc_2_8_1_sn64
FILE.$(LAYOUT_SDK)/Libultra/ := gcc_2_8_1_sn64
FILE.$(LAYOUT_SDK)/Libultra/Audio/_udivdi3.CPP.c := gcc_2_8_1_sn64
CFLAGS.$(LAYOUT_SDK)/Libultra/Audio/_udivdi3.CPP.c := -msplit-addresses
FILE.$(LAYOUT_SDK)/Libultra/Audio/env.c := gcc_2_8_1_sn64
CFLAGS.$(LAYOUT_SDK)/Libultra/Audio/env.c := -fforce-addr
FILE.$(LAYOUT_SDK)/Libultra/Gu/sqrtf.c := gcc_2_8_1_sn64
CFLAGS.$(LAYOUT_SDK)/Libultra/Gu/sqrtf.c := -ffast-math -fno-delayed-branch
FILE.$(LAYOUT_SDK)/Libultra/Io/Pfschecker/pfschecker.c := gcc_2_8_1_sn64
CFLAGS.$(LAYOUT_SDK)/Libultra/Io/Pfschecker/pfschecker.c := -fforce-addr
FILE.$(LAYOUT_SDK)/Libultra/Libc/LIBC_SIGNEDLONGLONGTODOUBLE_USREV1.CPP.c := gcc_2_8_1_sn64
CFLAGS.$(LAYOUT_SDK)/Libultra/Libc/LIBC_SIGNEDLONGLONGTODOUBLE_USREV1.CPP.c := -mfp32
FILE.$(LAYOUT_SDK)/Libultra/Libc/_divdi3.c := gcc_2_8_1_sn64
CFLAGS.$(LAYOUT_SDK)/Libultra/Libc/_divdi3.c := -msplit-addresses
HILO.$(LAYOUT_SDK)/Libultra/Libc/_divdi3.c := 1
FILE.$(LAYOUT_SDK)/Libultra/Libc/Moddi3Cpp/_moddi3.CPP.c := gcc_2_8_1_sn64
CFLAGS.$(LAYOUT_SDK)/Libultra/Libc/Moddi3Cpp/_moddi3.CPP.c := -msplit-addresses
HILO.$(LAYOUT_SDK)/Libultra/Libc/Moddi3Cpp/_moddi3.CPP.c := 1
FILE.$(LAYOUT_SDK)/Libultra/Libc/_umoddi3.c := gcc_2_8_1_sn64
CFLAGS.$(LAYOUT_SDK)/Libultra/Libc/_umoddi3.c := -msplit-addresses
HILO.$(LAYOUT_SDK)/Libultra/Libc/_umoddi3.c := 1
FILE.$(LAYOUT_SDK)/Libultra/Libc/gfx_getconvertedcounterratio_data.CPP.c := gcc_2_8_1_sn64
CFLAGS.$(LAYOUT_SDK)/Libultra/Libc/gfx_getconvertedcounterratio_data.CPP.c := -mfp32
FILE.$(LAYOUT_SDK)/Libultra/Libc/longarith.c := gcc_2_8_1_sn64
CFLAGS.$(LAYOUT_SDK)/Libultra/Libc/longarith.c := -mfp32
FILE.$(LAYOUT_SDK)/Rnc/ := gcc_2_8_1_sn64
FILE.Source/Engine/Audio/decoder.c := gcc_2_8_1_sn64
CFLAGS.Source/Engine/Audio/decoder.c := -fforce-addr
FILE.Source/Engine/particle.c := gcc_2_8_1_sn64
CFLAGS.Source/Engine/particle.c := -ffast-math
FILE.Source/Ui/Smos/SM_Xlate.c := gcc_2_8_1_sn64
CFLAGS.Source/Ui/Smos/SM_Xlate.c := -fno-thread-jumps -fno-rerun-cse-after-loop
FILE.Source/Ui/Tsmos/Screens/pakinterfacescreen.c := gcc_2_8_1_sn64
Tools/abumas/.stamp:
	$(Q)mkdir -p Tools/abumas && curl -fsSL https://github.com/MoAttic/AbuMasN64/releases/download/v0.5.0/abumas-v0.5.0-linux-x86_64.tar.gz -o Tools/abumas.tar.gz && echo 'ae0b8f048edcb904f58f820522c71d68782d10f5744fcb5f4021d6c8cac95954  Tools/abumas.tar.gz' | sha256sum -c - >/dev/null && tar -xzf Tools/abumas.tar.gz -C Tools/abumas --strip-components=1 abumas-v0.5.0-linux-x86_64/abumas && rm -f Tools/abumas.tar.gz && cd Tools/abumas && printf '%s\n' '3753bff597e135907429ad7629594ba6729d8d38fedc092857d64aab6d6111ea  abumas' | sha256sum -c - >/dev/null && touch .stamp

Tools/gcc-2.7.2-sn64/.stamp:
	$(Q)mkdir -p Tools/gcc-2.7.2-sn64 && curl -fsSL https://github.com/decompals/SN64-gcc/releases/download/gcc-2.7.2-970404/SN64-gcc-2.7.2-970404-linux.tar.gz -o Tools/gcc-2.7.2-sn64.tar.gz && echo '60abe17c2562f5ae28444fe4f783fa8217d84b73e59e29cf39c41f7551d968f4  Tools/gcc-2.7.2-sn64.tar.gz' | sha256sum -c - >/dev/null && tar -xzf Tools/gcc-2.7.2-sn64.tar.gz -C Tools/gcc-2.7.2-sn64 cc1 && rm -f Tools/gcc-2.7.2-sn64.tar.gz && cd Tools/gcc-2.7.2-sn64 && printf '%s\n' '566d91772fc1435d23dbca5e8040d3e441b31375b2aec4f430e5cddc5d70d8d4  cc1' | sha256sum -c - >/dev/null && touch .stamp

Tools/gcc-2.8.1-sn64/.stamp:
	$(Q)mkdir -p Tools/gcc-2.8.1-sn64 && curl -fsSL https://github.com/pmret/gcc-papermario/releases/download/master/linux.tar.gz -o Tools/gcc-2.8.1-sn64.tar.gz && echo '1156cf0d6a88a64c20e2a10fc9445d99cb9a38518f432b1669528dfa82ebb45f  Tools/gcc-2.8.1-sn64.tar.gz' | sha256sum -c - >/dev/null && tar -xzf Tools/gcc-2.8.1-sn64.tar.gz -C Tools/gcc-2.8.1-sn64 cc1 && rm -f Tools/gcc-2.8.1-sn64.tar.gz && cd Tools/gcc-2.8.1-sn64 && printf '%s\n' 'd1ddfe21dfa61840a83f833c8bd45ed7e2f606c3d9c351d2ec732fb6e4f97c89  cc1' | sha256sum -c - >/dev/null && touch .stamp


# The build rules. The project facts sit above them and each version's facts live in $(LAYOUT_VERSIONS)/$(VDIR_<version>)/text_sizes.mk.
#
# make check             builds every version ROM from the committed sources and verifies its SHA-1.
# make check CHECK=tree  verifies only that the generated build inputs are present (no ROMs needed).
# make extract           splits every baserom into $(LAYOUT_ASM)/<version>/ with splat; a data file's section is its stand-in's.
#                        A build extracts a version that has no $(LAYOUT_ASM)/<version>/ yet on its own.
# make nm                (or NON_MATCHING=1) links one ROM per version with every draft compiled in (see below).
# make blobs-decoded     writes $(LAYOUT_BUILD)/<version>/blobs-decoded.json, the ROM spans the decoders in Tools/Blobs verified.
# make report            checks every version, writes the blob spans, then runs cakeunbake report.
# make V=1               echoes every command; JOBS (local.mk) sets the parallel jobs.
# local.mk can override tool paths.
SHELL := /bin/sh
.SUFFIXES:
.DELETE_ON_ERROR:
.SECONDARY:
.SECONDEXPANSION:
.DEFAULT_GOAL := all
Q = $(if $(filter 1,$(V)),,@)
CHECK ?= rom
-include local.mk
ifneq ($(JOBS),)
ifeq ($(filter -j% --jobserver%,$(MAKEFLAGS)),)
MAKEFLAGS += -j$(JOBS)
endif
endif
MKTOOLS := Tools/Build
HOSTCC ?= cc

# ---------------------------------------------------------------- paths and facts
# $(LAYOUT_BUILD)/<version>/<source path>.o is a matching object; $(LAYOUT_BUILD)/nmraw/<version>/ holds the objects of a NON_MATCHING
# compile and $(LAYOUT_BUILD)/nm/<version>/ the ones the NM link uses. The version is the first path word that is neither.
ver = $(firstword $(filter-out nm nmraw,$(subst /, ,$1)))
src = $(patsubst $(call ver,$1)/%,%,$(patsubst nmraw/%,%,$(patsubst nm/%,%,$1)))
# The [file] row of a source: its own path, else its longest directory with a row (FILE.<key> names its toolchain).
parents = $(if $(findstring /,$1),$(dir $1) $(call parents,$(patsubst %/,%,$(dir $1))))
row = $(firstword $(foreach k,$1 $(call parents,$1),$(if $(FILE.$k),$k)))
# Looked up once per source and once per target stem: make reads each object's row many times (its flags, its
# passes) for every version. Only the row is kept so: a value that holds a target-specific variable (FSPLIT) is not.
rowof = $(if $(filter undefined,$(origin ROWOF.$1)),$(eval ROWOF.$1 := $(call row,$1)))$(ROWOF.$1)
ROW = $(if $(filter undefined,$(origin ROW@$*)),$(eval ROW@$* := $(call rowof,$(call src,$*))))$(ROW@$*)
# A row's toolchain and flags: the toolchain's flags and the project's, less the row's OMIT, plus the row's own.
TC = $(or $(FILE.$(ROW)),$(TOOLCHAIN))
CPPFLAGS = $(strip -x $(LAYOUT_SOURCE_LANGUAGE) $(CPPFLAGS_$(TC)) $(CPPFLAGS.$(ROW)))
CFLAGS = $(strip $(filter-out $(OMIT.$(ROW)),$(CFLAGS_$(TC))) $(if $(filter Source/%,$(ROW)),$(WERROR_$(TC))) $(CFLAGS.$(ROW)))
HILO = $(HILO.$(ROW))
UNRELOC = $(UNRELOC.$(ROW))
DEFINES = -D$(VMACRO_$(call ver,$*)) $(if $(filter nmraw/%,$*),-D$(NM_DEFINE))
INCLUDES = -I$(LAYOUT_HEADER) -I$(LAYOUT_LEFTOVER)/Include -I$(dir $<)
ASINC = -Iasm/$(call ver,$*)
# Every version macro for the assembler, 1 for the version built and 0 for the others: library assembly keeps the
# lines its versions disagree on in `.if VERSION_A || VERSION_B` blocks
ASDEFS = $(foreach w,$(VERSIONS),--defsym $(VMACRO_$(w))=$(if $(filter $(w),$(call ver,$*)),1,0))
# Each version's facts (VMACRO_, SHA1_, ROM0_, ROM_SECTIONS_) and the size each object's .text has in the ROM: a
# compiler may pad the section past its last function, and a zero tail past that size is cut before the object links.
include $(foreach v,$(VERSIONS),$(LAYOUT_VERSIONS)/$(VDIR_$(v))/text_sizes.mk)
# Compare each object's last successful size with its own target-specific value during second expansion.
# A shared text_sizes.mk timestamp would rebuild every object; removed sizes must also invalidate the old trim.
text_size_changed = $(if $(filter x$(TEXTSIZE),x$(file <$@.textsize)),,text-size-changed)
.PHONY: text-size-changed
text-size-changed:
TRIM_TEXT = $(N64) trim-text

.PHONY: all check extract splat-check
all: check
# make splat-check fails when a symbol of a version starts inside another declared symbol.
splat-check:
	$(Q)$(N64) splat-check $(foreach v,$(VERSIONS),$(LAYOUT_VERSIONS)/$(VDIR_$(v))/symbol_addrs.txt)

ifeq ($(CHECK),tree)
check:
	$(Q)for f in Makefile $(NAME).ld $(foreach v,$(VERSIONS),$(LAYOUT_VERSIONS)/$(VDIR_$(v))/splat.yaml); do test -s $$f || { echo "$$f is missing" >&2; exit 1; }; done
else ifeq ($(CHECK),rom)
check: $(VERSIONS:%=$(LAYOUT_BUILD)/%/$(NAME).z64)
else
$(error CHECK must be rom or tree)
endif

# ---------------------------------------------------------------- report
# The spans are made again on every run: the report counts a blob byte only when a decoder just wrote it back.
PYTHON ?= python3
.PHONY: report blobs-decoded $(VERSIONS:%=blobs-decoded-%)
blobs-decoded: $(VERSIONS:%=blobs-decoded-%)
# The decoder checks the configured dump after removing any previous receipt.
$(VERSIONS:%=blobs-decoded-%): blobs-decoded-%:
	$(Q)$(PYTHON) -B -m Tools.Blobs $*
report: check blobs-decoded
	$(Q)$(CAKEUNBAKE) report

# ---------------------------------------------------------------- extraction
# A data file holds the ROM bytes from its symbol to the next one, in the section its stand-in names: its own
# section line goes, no .align asks more than its first address has (alignment counts from the section start),
# and a .double, which the assembler would align, is written as its two words.
DATA_SED := -e '/^\.section /d' -e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8})([0-9A-F]{8}) \*/\s*)\.double .*@\1.word 0x\2, 0x\3@'
# An instruction splat marks handwritten (a 64-bit load in 32-bit code, a coprocessor move) is written as the word it
# is: the assembler would expand or re-encode it. So is a 64-bit load, store or divide with no symbol operand: under
# the 32-bit ABI the assembler expands it into several instructions; one with a %lo(symbol) operand keeps the
# relocation on the word, whose low half the link fills. A `b` is spelled as the branch its word is: an
# assembler may encode `b` as either beq or bgez. A handwritten line that carries a relocation (%hi, %lo, %gp_rel)
# keeps its symbol: as a .word the link has no operand to fill, and the %lo of a lui/addiu pair is left unpaired.
CODE_SED := -e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/\s*)[^%]*/\* handwritten instruction \*/$$@\1.word 0x\2@' \
	-e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{4})[0-9A-F]{4} \*/\s*)(ld|sd|ldl|ldr|sdl|sdr|lld|scd)\s[^%]*%lo\(([A-Za-z0-9_.]+)\).*@\1.reloc ., R_MIPS_LO16, \4\n    .word 0x\20000@' \
	-e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/\s*)(ld|sd|ldl|ldr|sdl|sdr|lld|scd|ddiv|ddivu)\s[^%]*$$@\1.word 0x\2@' \
	-e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} 1000[0-9A-F]{4} \*/\s*)b(\s+)@\1beq\2$$zero, $$zero, @' \
	-e 's@^(\s*/\* [0-9A-F]+ [0-9A-F]{8} 0401[0-9A-F]{4} \*/\s*)b(\s+)@\1bgez\2$$zero, @'
# One extraction per input: a version whose baserom, splat.yaml, symbol_addrs.txt, splat and extract recipe are those of its last
# extraction ($(LAYOUT_BUILD)/.extract-key-<v>) is not split again, so a build or probe extracts only a version whose inputs it changed.
# `make extract-force-<v>` (or removing $(LAYOUT_ASM)/<v>/.extracted) splits regardless. One recipe, no sub-make (parallel sub-makes raced
# on remaking the included files). Bump rev1 when the recipe changes.
export EXTRACT_RECIPE := rev1 $(DATA_SED) $(CODE_SED)
EXTRACT_KEY = { cat $(LAYOUT_ROMS)/baserom.$*.z64 $(LAYOUT_VERSIONS)/$(VDIR_$*)/splat.yaml $(LAYOUT_VERSIONS)/$(VDIR_$*)/symbol_addrs.txt $(wildcard $(LAYOUT_VERSIONS)/$(VDIR_$*)/earlier_build_symbols.txt); $(SPLAT) --version 2>&1; printf %s "$$EXTRACT_RECIPE"; } | sha1sum | cut -d" " -f1
# $(LAYOUT_ASM)/<v>/.extracted has only the ROM as prerequisite: a rebase that changed symbol_addrs.txt or splat.yaml left stale asm. A version whose
# two files differ from $(LAYOUT_BUILD)/.extract-src-<v> (or have no record) gets the phony extract-stale: the full key is checked once, then recorded.
SRC_KEY = cat $(LAYOUT_VERSIONS)/$(VDIR_$*)/splat.yaml $(LAYOUT_VERSIONS)/$(VDIR_$*)/symbol_addrs.txt $(wildcard $(LAYOUT_VERSIONS)/$(VDIR_$*)/earlier_build_symbols.txt) 2>/dev/null | sha1sum | cut -d" " -f1
.PHONY: extract-stale
$(foreach v,$(VERSIONS),$(if $(wildcard $(LAYOUT_BUILD)/.extract-key-$(v)),$(if $(filter $(shell cat $(LAYOUT_VERSIONS)/$(VDIR_$(v))/splat.yaml $(LAYOUT_VERSIONS)/$(VDIR_$(v))/symbol_addrs.txt $(wildcard $(LAYOUT_VERSIONS)/$(VDIR_$(v))/earlier_build_symbols.txt) 2>/dev/null | sha1sum | cut -d" " -f1),$(shell cat $(LAYOUT_BUILD)/.extract-src-$(v) 2>/dev/null)),,$(eval $(LAYOUT_ASM)/$(v)/.extracted: extract-stale))))
# $(LAYOUT_ASM)/<v>/.extracted holds the hash of the facts it was made from; an object of other facts is refused (an empty mark is not checked).
$(foreach v,$(VERSIONS),$(eval FACTS_NOW_$(v) := $(shell cat $(LAYOUT_VERSIONS)/$(VDIR_$(v))/symbol_addrs.txt $(LAYOUT_VERSIONS)/$(VDIR_$(v))/splat.yaml 2>/dev/null | sha1sum | cut -d' ' -f1)))
extract: $(VERSIONS:%=extract-%)
extract-force-%:
	$(Q)rm -f $(LAYOUT_BUILD)/.extract-key-$* && $(MAKE) --no-print-directory extract-$*
# Records the inputs $(LAYOUT_ASM)/<v>/ holds the extraction of (the tool that extracts runs it too).
extract-stamp-%:
	$(Q)mkdir -p build && { $(EXTRACT_KEY); } > $(LAYOUT_BUILD)/.extract-key-$* && { $(SRC_KEY); } > $(LAYOUT_BUILD)/.extract-src-$*
extract-%:
	$(Q)mkdir -p build; flock $(LAYOUT_BUILD)/.extract-lock-$* $(MAKE) --no-print-directory extract-do-$*
# n64 keep-dates gives a file splat wrote again with the same bytes its old date back; n64 fill-data rewrites each data
# file as its ROM slice (splat drops string padding, a partial last word and whole tiny pieces).
extract-do-%:
	$(Q)mkdir -p build; if test -f $(LAYOUT_ASM)/$*/.extracted && test "$$($(EXTRACT_KEY))" = "$$(cat $(LAYOUT_BUILD)/.extract-key-$* 2>/dev/null)"; then rm -f $(LAYOUT_BUILD)/.extract-run-$*; echo "extract-$*: inputs unchanged, not split again (make extract-force-$* splits)"; { $(SRC_KEY); } > $(LAYOUT_BUILD)/.extract-src-$*; else touch $(LAYOUT_BUILD)/.extract-run-$*; fi
	$(Q)test -e $(LAYOUT_BUILD)/.extract-run-$* || exit 0; $(N64) keep-dates --asm-root $(LAYOUT_ASM) --build $(LAYOUT_BUILD) save $*
	$(Q)test -e $(LAYOUT_BUILD)/.extract-run-$* || exit 0; $(SPLAT) split $(LAYOUT_VERSIONS)/$(VDIR_$*)/splat.yaml
	$(Q)test -e $(LAYOUT_BUILD)/.extract-run-$* || exit 0; find $(LAYOUT_ASM)/$* \( -name '*.data.s' -o -name '*.rodata.s' \) | while read f; do \
		case $$(grep -m1 -oE '^ */\* [0-9A-F]+ [0-9A-F]{8}' "$$f" | tail -c 2) in \
		0*) c='';; 8*) c='s/^\.align [4-9]/.align 3/';; [4C]*) c='s/^\.align [3-9]/.align 2/';; \
		[26AE]*) c='s/^\.align [2-9]/.align 1/';; *) c='s/^\.align [1-9]/.align 0/';; esac; \
		sed -E $(DATA_SED) -e "$$c" "$$f" > "$${f%.*.s}.s" && rm "$$f"; done
	$(Q)test -e $(LAYOUT_BUILD)/.extract-run-$* || exit 0; $(N64) fill-data --data $(LAYOUT_ASM)/$*/data --rom $(LAYOUT_ROMS)/baserom.$*.z64 --splat $(LAYOUT_VERSIONS)/$(VDIR_$*)/splat.yaml
	$(Q)test -e $(LAYOUT_BUILD)/.extract-run-$* || exit 0; find $(LAYOUT_ASM)/$*/nonmatchings -name '*.s' -exec sed -i -E $(CODE_SED) {} +
	$(Q)test -e $(LAYOUT_BUILD)/.extract-run-$* || exit 0; printf '%s\n' $(FACTS_NOW_$*) > $(LAYOUT_ASM)/$*/.extracted
	$(Q)test -e $(LAYOUT_BUILD)/.extract-run-$* || exit 0; $(N64) keep-dates --asm-root $(LAYOUT_ASM) --build $(LAYOUT_BUILD) restore $*
	$(Q)test -e $(LAYOUT_BUILD)/.extract-run-$* || exit 0; { $(EXTRACT_KEY); } > $(LAYOUT_BUILD)/.extract-key-$* && { $(SRC_KEY); } > $(LAYOUT_BUILD)/.extract-src-$* && rm -f $(LAYOUT_BUILD)/.extract-run-$*
# An object assembles extracted files its source only names through a macro: every object follows the extraction.
$(LAYOUT_ASM)/%/.extracted: | $(LAYOUT_ROMS)/baserom.%.z64
	+$(Q)$(MAKE) --no-print-directory extract-$*

# ---------------------------------------------------------------- what make reads before any date
# Both run before make reads a directory of $(LAYOUT_BUILD)/: make keeps the listing it first read, so a stamp the sweep removes
# later would still look present. n64 asm-deps: every object depends on the extracted files its INCLUDE_ASM,
# INCLUDE_RODATA and INCLUDE_DATA lines name ($(LAYOUT_BUILD)/asm.deps). n64 stamp-sweep: a stamp or object whose inputs' bytes
# changed while its date did not (a tree copied, rebased or fast-forwarded) is dated long ago or removed. Only the
# top-level make sweeps: a recursive one (extract-<v> from a recipe) would drop an object its parent is about to link.
ifeq ($(CHECK),rom)
$(shell mkdir -p build)
$(shell $(N64) asm-deps --asm-root $(LAYOUT_ASM) --build $(LAYOUT_BUILD) --sources $(LAYOUT_SOURCE_LIST) --out $(LAYOUT_BUILD)/asm.deps $(VERSIONS) >&2)
-include $(LAYOUT_BUILD)/asm.deps
$(if $(filter 0,$(MAKELEVEL)),$(shell $(N64) stamp-sweep --build $(LAYOUT_BUILD) $(VERSIONS) >&2))
endif
# The link script names every object (a name ends at .o, so a section such as .text.osMotorInit names none), so no rule here lists a file: $(LAYOUT_BUILD)/<version>/objs.mk is its list, made again
# (and make restarted) only when the script changes.
$(LAYOUT_BUILD)/%/objs.mk: $(NAME).ld Makefile
	$(Q)mkdir -p $(@D)
	$(Q){ printf 'OBJS_$* :='; $(CPP) -P -undef -D$(VMACRO_$*) $< | LC_ALL=C grep -oE '[[:alnum:]_./+-]+[.]o\b' | sort -u | sed 's@^@ $(LAYOUT_BUILD)/$*/@' | tr -d '\n'; echo; } > $@.$$$$ && mv -f $@.$$$$ $@
ifeq ($(CHECK),rom)
-include $(VERSIONS:%=$(LAYOUT_BUILD)/%/objs.mk)
endif
# Reading the header list of every object costs seconds of one core in each make; a make that names objects needs only
# their own lists, whatever else the tree holds.
GOAL_OBJS := $(filter $(LAYOUT_BUILD)/%.o,$(MAKECMDGOALS))
-include $(if $(GOAL_OBJS),$(GOAL_OBJS:.o=.d),$(foreach v,$(VERSIONS),$(OBJS_$(v):.o=.d)))

# ---------------------------------------------------------------- objects
# An object follows the text its source preprocesses to, not the time its headers were written: the .i is replaced only
# when its bytes change, so a header edit that leaves a source's text alone preprocesses that source again and compiles
# nothing. The stamp (.i.ok) carries the header times; the object compiles when its .i is newer than it or another input
# (the extraction, the text size) changed, else it is only touched. A row's flags that change remake the objects it
# reaches: each object keeps the flags it was made with beside it (`.flags`, `.i.ok.flags`) and, when its own flags
# differ, make sees one more prerequisite that is out of date. hdrkey (the compile key of a unit: the .i without the
# declarations it never names) and stamprec (the input record each made output appends to $(LAYOUT_BUILD)/.inputs.log) are
# host C tools.
HDRKEY := $(LAYOUT_BUILD)/hdrkey
STAMPREC := $(LAYOUT_BUILD)/stamprec
$(LAYOUT_BUILD)/hdrkey $(LAYOUT_BUILD)/stamprec: $(LAYOUT_BUILD)/%: $(MKTOOLS)/%.c
	$(Q)mkdir -p build
	$(Q)$(HOSTCC) -O2 -o $@ $<
shq = '$(subst ','\'',$(1))'
# Every per-row switch of the object's passes (hilo, unreloc, noalign, textcut, datatext) is part of its flags, so a row that
# gains or loses a pass remakes the object (and keys the object store) like a compiler flag does.
CC_FLAGS = $(TC) $(CC_$(TC)) $(CFLAGS) $(ASFLAGS) $(DEFINES) $(FSPLIT) $(if $(HILO),pass=hilo) \
	$(if $(UNRELOC),pass=unreloc) $(addprefix noalign=,$(NOALIGN)) $(addprefix textcut=,$(TEXTCUT)) $(addprefix datatext=,$(DATATEXT))
PP_FLAGS = $(TC) $(CPPFLAGS) $(DEFINES)
same_flags = $(and $(findstring $(1),$(2)),$(findstring $(2),$(1)))
flags_changed = $(if $(wildcard $@.flags),$(if $(call same_flags,$(CC_FLAGS),$(file <$@.flags)),,flags-changed))
pp_flags_changed = $(if $(wildcard $@.flags),$(if $(call same_flags,$(PP_FLAGS),$(file <$@.flags)),,flags-changed))
.PHONY: flags-changed
flags-changed:
$(LAYOUT_BUILD)/%.i.ok: $$(call src,$$*) $$(pp_flags_changed) | $(STAMPS) $(HDRKEY) $(STAMPREC)
	$(PREPROCESS_$(TC))
# The extracted files an object assembles are an input by their bytes (`.asm`, their sum before the object is made; a
# make that extracts as it builds reads dates it cached): a different sum removes the object. The object rule's one
# command (stamprec `object`): the extracted facts it was made from, whether it stands, the compile
# (COMPILE_<toolchain>) when it does not, the flags/size/sum files and the input record.
# A failed object removes its version's linked ROM, so a make -k that cannot relink never leaves an earlier ROM
# (whose SHA-1 may still read exact) beside the failure.
ROM_OUTPUTS = $(foreach e,elf bin z64,$(LAYOUT_BUILD)/$(call ver,$*)/$(NAME).$(e))
OBJECT_ARGS = $@ $(call ver,$*) $(FACTS_NOW_$(call ver,$*)) $(call shq,$(filter-out %.i.ok,$?)$(flags_changed)) $(call shq,$(TEXTSIZE)) \
	$(call shq,$(CC_FLAGS)) $(STAMPREC) $(filter-out %/.extracted,$(filter $(LAYOUT_ASM)/%,$^)) -- $(COMPILE_$(TC))
$(LAYOUT_BUILD)/%.o: $(LAYOUT_BUILD)/%.i.ok $(LAYOUT_ASM)/$$(call ver,$$*)/.extracted $$(text_size_changed) $$(flags_changed) | $(STAMPS) $(STAMPREC)
	$(Q)$(STAMPREC) object $(OBJECT_ARGS) \
	|| { rm -f $(ROM_OUTPUTS); exit 1; }
# A hand-written .s source is preprocessed first (its #include and #if VERSION_ lines); its .d names the headers.
$(LAYOUT_BUILD)/%.s.o: $$(call src,$$*).s $$(text_size_changed) | $(STAMPS)
	$(Q)mkdir -p $(@D)
	$(Q)$(CPP) -P -undef -x assembler-with-cpp $(AS_CPPFLAGS) -D$(VMACRO_$(call ver,$*)) -I$(LAYOUT_HEADER) -I$(dir $<) \
	-MMD -MP -MT $@ -MF $(@:.o=.d) $< -o $(@:.o=.pp.s)
	$(Q)$(AS) $(ASFLAGS) $(ASDEFS) $(ASINC) -I$(LAYOUT_HEADER) $(@:.o=.pp.s) -o $@
	$(Q)$(if $(TEXTSIZE),$(TRIM_TEXT) $@ $(TEXTSIZE))
	$(Q)printf '%s\n' '$(TEXTSIZE)' > $@.textsize
$(LAYOUT_BUILD)/%.bin.o: $(LAYOUT_ASM)/%.bin
	$(Q)mkdir -p $(@D)
	$(Q)$(OBJCOPY) -I binary -O elf32-tradbigmips -B mips $< $@
# splat writes a binary piece while it extracts the version.
$(LAYOUT_ASM)/%.bin: | $(LAYOUT_ASM)/$$(call ver,$$*)/.extracted
	$(Q)test -f $@ || { echo "$@ is missing: run make extract-$(call ver,$*)" >&2; exit 1; }

# ---------------------------------------------------------------- the ROM
# The whole ROM links once per version, from $(LAYOUT_BUILD)/<version>/, so object paths in the script stay short.
$(LAYOUT_BUILD)/%/link.ld: $(NAME).ld
	$(Q)mkdir -p $(@D)
	$(Q)$(CPP) -P -undef -D$(VMACRO_$*) $< > $@
# Every fact of symbol_addrs.txt and aliases.txt and every name splat left undefined, PROVIDEd: what no object defines
# (data outside the ROM). So is every name splat made up (LABEL) that the extracted assembly or a preprocessed source
# spells, at the address the name carries: a .L label the assembler keeps out of the object, or a label inside bytes
# a C file compiles. Every object of the version is a prerequisite (the .i/.s the grep reads are complete once it is
# built) but never an input of the sed.
$(LAYOUT_BUILD)/%/undefined_syms.ld: $(LAYOUT_VERSIONS)/$$(VDIR_$$*)/symbol_addrs.txt $(LAYOUT_BUILD)/%/undefined_syms_auto.txt $(LAYOUT_BUILD)/%/undefined_funcs_auto.txt $(LAYOUT_ASM)/%/.extracted $$(wildcard $(LAYOUT_VERSIONS)/$$(VDIR_$$*)/aliases.txt $(LAYOUT_VERSIONS)/$$(VDIR_$$*)/earlier_build_symbols.txt)
	$(Q)sed -nE 's/^([A-Za-z_.][A-Za-z0-9_.$$]*)[[:space:]]*=[[:space:]]*(0x[0-9A-Fa-f]+);.*/PROVIDE(\1 = \2);/p' $(filter-out %.o,$^) > $@
	$(Q)grep -rhoE --include='*.s' --include='*.i' '$(LABEL)[0-9A-F]{8}\b' $(LAYOUT_ASM)/$* $(LAYOUT_BUILD)/$* | sort -u | sed -E 's/^($(LABEL)(.*))$$/PROVIDE(\1 = 0x\2);/' >> $@
# The objects are prerequisites of each version's list by a plain rule, not by the pattern rule's second expansion:
# GNU make 4.4.1 segfaults expanding $(OBJS_$*) there once $(LAYOUT_BUILD)/<v>/undefined_syms_auto.txt exists.
$(foreach v,$(VERSIONS),$(eval $(LAYOUT_BUILD)/$(v)/undefined_syms.ld: $(OBJS_$(v))))
# splat writes these while it extracts the version.
$(LAYOUT_BUILD)/%/undefined_syms_auto.txt $(LAYOUT_BUILD)/%/undefined_funcs_auto.txt: | $(LAYOUT_ASM)/%/.extracted
	$(Q)test -f $@ || { echo "$@ is missing: run make extract-$*" >&2; exit 1; }
$(LAYOUT_BUILD)/%/$(NAME).elf $(LAYOUT_BUILD)/%/$(NAME).map: $$(OBJS_$$*) $(LAYOUT_BUILD)/%/link.ld $(LAYOUT_BUILD)/%/undefined_syms.ld Makefile
	$(Q)cd $(LAYOUT_BUILD)/$* && $(LD) -Map $(NAME).map -T link.ld -o $(NAME).elf
$(LAYOUT_BUILD)/%/$(NAME).bin: $(LAYOUT_BUILD)/%/$(NAME).elf
	$(Q)$(OBJCOPY) $(ROM_SECTIONS_$*) -O binary --gap-fill 0 $< $@
$(LAYOUT_BUILD)/%/$(NAME).z64: $(LAYOUT_BUILD)/%/$(NAME).bin $(LAYOUT_ROMS)/baserom.%.z64 $(LAYOUT_BUILD)/%/$(NAME).map
	$(Q){ head -c $(ROM0_$*) $(LAYOUT_ROMS)/baserom.$*.z64; cat $<; } > $@
	$(Q)truncate -s $$(wc -c < $(LAYOUT_ROMS)/baserom.$*.z64) $@
	$(Q)test "$$(sha1sum < $@ | cut -d' ' -f1)" = $(SHA1_$*) || { echo "$@: SHA-1 is not $(SHA1_$*)" >&2; exit 1; }

# ---------------------------------------------------------------- NON_MATCHING
# make NON_MATCHING=1 (or make nm): every draft compiles in (-D$(NM_DEFINE)) and one ROM per version links under
# $(LAYOUT_BUILD)/nm/<version>/. The drafts compile into a second tree $(LAYOUT_BUILD)/nmraw/<version>/ with the matching build's rules
# and flags. A unit whose NON_MATCHING object keeps the unit's size (n64 nm-pick: the same sections, a text no longer
# than the ROM's, zero-filled to it) takes the matching object's place in the link; any other unit keeps its matching
# object. The ROM so keeps its size and every unit's address, and matches no SHA-1, so nothing here checks one.
# $(LAYOUT_BUILD)/nm/<version>/report.txt names the units whose draft is in (and how many symbols move in them) and the ones
# left out (and the section that grew).
ifneq ($(NM_DEFINE),)
ifeq ($(NON_MATCHING),1)
.DEFAULT_GOAL := nm
endif
.PHONY: nm
nm: $(VERSIONS:%=$(LAYOUT_BUILD)/nm/%/$(NAME).z64)
$(foreach v,$(VERSIONS),$(eval OBJS_nm_$(v) := $(patsubst $(LAYOUT_BUILD)/$(v)/%,$(LAYOUT_BUILD)/nm/$(v)/%,$(OBJS_$(v)))))
-include $(foreach v,$(VERSIONS),$(patsubst $(LAYOUT_BUILD)/$(v)/%,$(LAYOUT_BUILD)/nmraw/$(v)/%,$(if $(GOAL_OBJS),$(filter $(LAYOUT_BUILD)/$(v)/%,$(GOAL_OBJS:.o=.d)),$(OBJS_$(v):.o=.d))))
# A raw object follows the extracted files its matching twin names, and takes the same text sizes.
ifeq ($(CHECK),rom)
$(shell sed -E 's@^$(LAYOUT_BUILD)/@$(LAYOUT_BUILD)/nmraw/@' $(LAYOUT_BUILD)/asm.deps > $(LAYOUT_BUILD)/asm-nmraw.deps.$$$$ && mv $(LAYOUT_BUILD)/asm-nmraw.deps.$$$$ $(LAYOUT_BUILD)/asm-nmraw.deps)
-include $(LAYOUT_BUILD)/asm-nmraw.deps
$(shell cat $(foreach v,$(VERSIONS),$(LAYOUT_VERSIONS)/$(VDIR_$(v))/text_sizes.mk) | sed -nE 's@^$(LAYOUT_BUILD)/@$(LAYOUT_BUILD)/nmraw/@p' > $(LAYOUT_BUILD)/text_sizes_nmraw.mk.$$$$ && mv $(LAYOUT_BUILD)/text_sizes_nmraw.mk.$$$$ $(LAYOUT_BUILD)/text_sizes_nmraw.mk)
-include $(LAYOUT_BUILD)/text_sizes_nmraw.mk
endif
$(LAYOUT_BUILD)/nm/%.o: $(LAYOUT_BUILD)/nmraw/%.o $(LAYOUT_BUILD)/%.o
	$(Q)mkdir -p $(@D)
	$(Q)$(N64) nm-pick $^ $@ --ld $(LD) >/dev/null
# An assembly or binary piece is the matching build's.
$(LAYOUT_BUILD)/nm/%.s.o: $(LAYOUT_BUILD)/%.s.o
	$(Q)mkdir -p $(@D)
	$(Q)cp -p $< $@
$(LAYOUT_BUILD)/nm/%.bin.o: $(LAYOUT_BUILD)/%.bin.o
	$(Q)mkdir -p $(@D)
	$(Q)cp -p $< $@
# Static pattern rules: $(LAYOUT_BUILD)/%/link.ld would also match $(LAYOUT_BUILD)/nm/<version>/link.ld and write an empty script.
$(VERSIONS:%=$(LAYOUT_BUILD)/nm/%/link.ld): $(LAYOUT_BUILD)/nm/%/link.ld: $(LAYOUT_BUILD)/%/link.ld
	$(Q)mkdir -p $(@D)
	$(Q)cp $< $@
$(VERSIONS:%=$(LAYOUT_BUILD)/nm/%/undefined_syms.ld): $(LAYOUT_BUILD)/nm/%/undefined_syms.ld: $(LAYOUT_BUILD)/%/undefined_syms.ld
	$(Q)mkdir -p $(@D)
	$(Q)cp $< $@
# A draft may define a name that this version's ROM keeps as data, or the other way round: the first definition in link
# order wins and link.err lists every such name; any other link error stops the build.
$(VERSIONS:%=$(LAYOUT_BUILD)/nm/%/$(NAME).elf): $(LAYOUT_BUILD)/nm/%/$(NAME).elf: $$(OBJS_nm_$$*) $(LAYOUT_BUILD)/nm/%/link.ld $(LAYOUT_BUILD)/nm/%/undefined_syms.ld
	$(Q)cd $(LAYOUT_BUILD)/nm/$* && { $(LD) -T link.ld -o $(NAME).elf 2> link.err \
	|| $(LD) -T link.ld --allow-multiple-definition -o $(NAME).elf 2>> link.err; } \
	|| { cat $(LAYOUT_BUILD)/nm/$*/link.err >&2; exit 1; }
$(VERSIONS:%=$(LAYOUT_BUILD)/nm/%/$(NAME).bin): $(LAYOUT_BUILD)/nm/%/$(NAME).bin: $(LAYOUT_BUILD)/nm/%/$(NAME).elf
	$(Q)$(OBJCOPY) $(ROM_SECTIONS_$*) -O binary --gap-fill 0 $< $@
$(VERSIONS:%=$(LAYOUT_BUILD)/nm/%/$(NAME).z64): $(LAYOUT_BUILD)/nm/%/$(NAME).z64: $(LAYOUT_BUILD)/nm/%/$(NAME).bin $(LAYOUT_ROMS)/baserom.%.z64
	$(Q){ head -c $(ROM0_$*) $(LAYOUT_ROMS)/baserom.$*.z64; cat $<; } > $@
	$(Q)truncate -s $$(wc -c < $(LAYOUT_ROMS)/baserom.$*.z64) $@
	$(Q)cat $(addsuffix .pick,$(OBJS_nm_$*)) 2>/dev/null | grep -v '^same ' | sort > $(LAYOUT_BUILD)/nm/$*/report.txt; \
	echo "NM ROM $*: $$(grep -c '^draft' $(LAYOUT_BUILD)/nm/$*/report.txt) unit(s) with drafts in," \
	"$$(grep -c '^left-out' $(LAYOUT_BUILD)/nm/$*/report.txt) left out ($(LAYOUT_BUILD)/nm/$*/report.txt)"
endif
