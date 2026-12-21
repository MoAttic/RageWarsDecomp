# Turok: Rage Wars Decomp

RageWarsDecomp reconstructs C source that rebuilds the original ROM byte for byte.

## ROM Map

[ROM Map](https://itsmo.me/attic/cake-unbake/nrw/) is the site map image of the ROM. It shows decompilation progress per region.

## Guide

- [Subsystems](Subsystems) maps source locations to engine parts.
- [RomVersionsAndBuild](RomVersionsAndBuild) lists the five versions, inputs, toolchain and make targets.
- [PointerHazards](PointerHazards) catalogs original game UB and 64 bit pointer patterns.
- [UnbakeRules](UnbakeRules) defines the four decompilation stages.
- [DocumentationMeta](DocumentationMeta) defines how to write and maintain these pages.
