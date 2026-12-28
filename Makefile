# make                     build a .prg from every .bas, .asm and .c file here and in examples
# make examples/hello.prg  build one program
# make run P=hello         build one program, then run it on the C64U (this resets the C64)
# make viewer              show the C64U's screen live in a window
# make viewer SCALE=3      the same, in a smaller window (1 to 8, normally 5)
# make menu                browse files, drives and settings on the C64U with c64u.exe
# make publish-check       check that nothing private would be published. URL=... checks a published repo
# make publish URL=...     publish a clean copy, for example on GitHub. It asks before sending anything
#
# .bas  Commodore BASIC V2, converted by build-prg.ps1
# .asm  assembly, built with 64tass
# .c    C, built with Oscar64
#
# The address of the C64U and the paths of the tools are in .env. See env.example.
# To use another address just once: make viewer C64U=192.168.1.50

# An environment variable wins over .env, as in settings.ps1. So keep the values from before .env,
# and use them again after it.
SETTINGS := C64U OSCAR64 TASS64 C64U_CLI
$(foreach name,$(SETTINGS),$(eval GIVEN_$(name) := $$($(name))))
-include .env
$(foreach name,$(SETTINGS),$(eval $(name) := $$(strip $$(or $$(GIVEN_$(name)),$$($(name))))))

# $(call need,NAME) stops with this message if a setting is empty, or still has the <root> of env.example
WHAT_C64U        := The address of your C64U
EXAMPLE_C64U     := 192.168.1.50
WHAT_OSCAR64     := The path of Oscar64, which builds programs in C,
EXAMPLE_OSCAR64  := C:/c64/oscar64/bin/oscar64.exe
WHAT_TASS64      := The path of 64tass, which builds programs in assembly,
EXAMPLE_TASS64   := C:/c64/64tass/64tass.exe
WHAT_C64U_CLI    := The path of c64u.exe, which shows the menu,
EXAMPLE_C64U_CLI := C:/c64/c64u/c64u.exe
define MISSING

  $(WHAT_$1) is missing.

  Put it in the file .env, for example:

      $1=$(EXAMPLE_$1)

  No .env yet? Copy env.example to .env first, then fill it in.

endef
need = $(if $(and $($1),$(if $(findstring <root>,$($1)),,yes)),,$(info $(call MISSING,$1))$(error $1 is not set))

PWSH := pwsh -NoProfile

SOURCES := $(wildcard *.bas *.asm *.c) $(wildcard examples/*.bas examples/*.asm examples/*.c)
PRGS    := $(addsuffix .prg,$(basename $(SOURCES)))
HEADERS := $(wildcard *.h examples/*.h examples/*/*.h)
ifneq ($(words $(PRGS)),$(words $(sort $(PRGS))))
$(error Two source files in one folder have the same name, so both would build the same .prg. Rename one of them)
endif

.PHONY: prg run viewer menu publish-check publish
.DELETE_ON_ERROR:

prg: $(PRGS)

%.prg: %.bas build-prg.ps1
	$(PWSH) -File build-prg.ps1 $< $@

%.prg: %.asm
	$(call need,TASS64)
	"$(TASS64)" --ascii --quiet --output=$@ $<

# Oscar64 also writes listings, including an .asm file, so keep its output out of this folder.
%.prg: %.c $(HEADERS) | build build/oscar64/copied.txt
	$(call need,OSCAR64)
	"$(OSCAR64)" -O2 -o=build/$(@F) $<
	$(PWSH) -Command "Copy-Item build/$(@F) $@"

build:
	$(PWSH) -Command "New-Item -ItemType Directory -Force build | Out-Null"

# A copy of Oscar64's headers, only for VS Code. The - lets the build go on if copying fails.
build/oscar64/copied.txt: vscode-headers.ps1 $(wildcard .env) | build
	$(call need,OSCAR64)
	-$(PWSH) -File vscode-headers.ps1

# P can be a name (hello) or a path (examples/hello). A name in this folder wins over one in examples.
P_PRG := $(addsuffix .prg,$(basename $(P)))
run: $(or $(firstword $(if $(P),$(filter $(P_PRG) %/$(P_PRG),$(PRGS)))),$(P_PRG))
	$(if $(P),,$(error Say which program to run, for example: make run P=hello))
	$(call need,C64U)
	$(PWSH) -File run-prg.ps1 $< -C64u $(C64U)

viewer:
	$(call need,C64U)
	$(PWSH) -File viewer.ps1 -C64u $(C64U)$(if $(SCALE), -Scale $(SCALE))

menu:
	$(call need,C64U)$(call need,C64U_CLI)
	"$(C64U_CLI)" --host $(C64U) ui

publish-check:
	$(PWSH) -File publish-check.ps1$(if $(URL), -Url "$(URL)")

publish:
	$(if $(URL),,$(error Say where to publish, for example: make publish URL=https://github.com/you/c64u))
	$(PWSH) -File publish.ps1 -Url "$(URL)"
