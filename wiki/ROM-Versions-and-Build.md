# ROM Versions and Build

## Versions

The project builds five cartridge versions.

- `us`
- `us-rev1`
- `eu`
- `eu-x`
- `de`

Each version has a directory under `Versions/`: `Us`, `UsRev1`, `Eu`, `EuX`, `De`. Each holds `splat.yaml`, `symbol_addrs.txt`, `text_sizes.mk`, `aliases.txt`, and `linker_fill.toml`.

## Inputs

- Base ROMs MUST be named `roms/baserom.<version>.z64`.
- Base ROMs MUST NOT be committed.
- The user MUST supply the base ROMs.
- Python dependencies are pinned in `requirements.txt`.

## Toolchain

- The compiler MUST be `gcc_2_8_1_sn64`.
- The assembler flags are `-march=vr4300 -mabi=32 -EB -mips3`.
- Binutils MUST be the `mips-linux-gnu` set: `as`, `ld`, `objcopy`.
- Python scripts MUST run with `python3 -I`.
- A `local.mk` file MAY override tool paths. It MUST NOT be committed.

## Targets

- `make check` MUST extract, build all five versions, and verify each SHA1.
- `make extract` and `make extract-<version>` run extraction.
- `make nm` builds with `NON_MATCHING` defined.

## Outputs

- Each version writes `RageWars.z64` under its layout build directory.
- Companion files are `.bin`, `.map`, and `undefined_syms.ld`.
- The linker script is `RageWars.ld`.
- Build output MUST NOT be committed.

## Matching

- A change MUST NOT alter the SHA1 of any version.
- A hazard fix for native ports MUST NOT change matched ROM bytes. See [64 Bit Portability and Pointer Hazards](64-Bit-Portability-and-Pointer-Hazards).

## Wiki publishing

- Edits MUST be made under `wiki/` on main.
- The `Wiki Sync` workflow mirrors `wiki/` to the GitHub Wiki on push.
- Edits made in the GitHub Wiki web editor MUST NOT be expected to survive. The next sync replaces them.
