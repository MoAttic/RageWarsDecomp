# Authored build layout; keep aligned with config.toml [layout].
LAYOUT_SOURCE := Source
LAYOUT_SOURCE_LANGUAGE := c
LAYOUT_HEADER := Include
LAYOUT_LEFTOVER := Leftover
LAYOUT_SDK := Sdk
LAYOUT_SDK_HEADER := Sdk/Include
LAYOUT_ASM := asm
LAYOUT_VERSIONS := Versions
LAYOUT_ROMS := roms
LAYOUT_BUILD := build
LAYOUT_ASSETS := assets
LAYOUT_SOURCE_LIST := Source,Sdk,Include,Leftover
# The folder of each version under $(LAYOUT_VERSIONS): PascalCase, the version name with its dashes dropped.
VDIR_de := De
VDIR_eu := Eu
VDIR_eu-x := EuX
VDIR_us := Us
VDIR_us-rev1 := UsRev1
