# Header

The ROM versions, the cartridge header, the segments and the compiler.

## Versions

The project builds five cartridge versions.

- `us`
- `us-rev1`
- `eu`
- `eu-x`
- `de`

Each version has a directory under `Versions/`: `Us`, `UsRev1`, `Eu`, `EuX`, `De`. Each holds `splat.yaml`, `symbol_addrs.txt`, `text_sizes.mk`, `aliases.txt` and `linker_fill.toml`.

## Cartridge header

- The header is part of each `roms/baserom.<version>.z64` image.
- A rebuilt image reproduces the header byte for byte.
- Each version is verified by its SHA1. No change alters the SHA1 of any version.
- A hazard fix for native ports does not change matched ROM bytes.

## Segments

- `splat.yaml` of each version splits the base ROM into segments.
- `RageWars.ld` is the linker script that places them.
- `linker_fill.toml` and `text_sizes.mk` of each version carry the fill and the text sizes.
- Each version writes `RageWars.z64` under its layout build directory.
- Companion files are `.bin`, `.map` and `undefined_syms.ld`.

## Inputs

- Base ROMs are named `roms/baserom.<version>.z64`.
- Base ROMs are supplied by the user and are never committed.
- Python dependencies are pinned in `requirements.txt`.
- Build output is never committed.

## Compiler

- The compiler is `gcc_2_8_1_sn64` on MIPS o32.
- The assembler flags are `-march=vr4300 -mabi=32 -EB -mips3`.
- Binutils are the `mips-linux-gnu` set: `as`, `ld`, `objcopy`.
- Python scripts run with `python3 -I`.
- A `local.mk` file overrides tool paths and is never committed.

## Compiler behavior

The original toolchain defines behavior that other compilers do not share.

- Pointers are 32 bits.
- Call arguments evaluate right to left.
- Float to integer casts wrap.
- Native targets that break these assumptions are x86_64, AArch64 and Clang ports.
- Native builds MUST NOT assume an evaluation order for call arguments.
- Native builds MUST NOT assume a pointer fits in 32 bits.
- Each hazard of the code is on its entry in [Data](Data) or [Functions](Functions).

## Make targets

- `make check` extracts, builds all five versions and verifies each SHA1.
- `make extract` and `make extract-<version>` run extraction.
- `make nm` builds with `NON_MATCHING` defined.
