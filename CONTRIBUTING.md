# Contributing to Turok: Rage Wars

## Layout

The game sources are under `Source/`, with headers under `Include/` and SDK code under `Sdk/`.

## Decompilation stages

Unbake work in this repository follows four ordered stages:

1. **Stage 1 Map**: Function map to near 100% while decompiling as we go.
2. **Stage 2 Data**: Data alongside code until data hits 100%.
3. **Stage 3 Blobs**: Blobs alongside code until blobs hit 100%.
4. **Stage 4 Code**: Remaining code to 100%.

See `docs/UnbakeRules.md` for stage transitions and rules.

## Build

You need GNU Make, curl, tar, sha256sum, Python 3, cpp, a host C compiler and the MIPS binutils
(`mips-linux-gnu-as`, `-ld`, `-objcopy`). Install the pinned extraction dependencies locally:

```sh
python3 -m pip install -r requirements.txt
```

Put your own big-endian cartridge dumps at these paths:

- `roms/baserom.de.z64`
- `roms/baserom.eu.z64`
- `roms/baserom.eu-x.z64`
- `roms/baserom.us.z64`
- `roms/baserom.us-rev1.z64`

```sh
make check
```

`make check` extracts the dumps into `asm/<version>/`, builds all five versions, and checks each
output against its configured SHA-1.

## Gate

```sh
sh ci/gate.sh
```

The full gate before a send. It runs the lint, the generated page check and the wiki rules first, then
`make check` and the unit tests, so a change the cheap checks refuse ends before a ROM build.

## Report

```sh
make report
python3 -m unittest Tools.test_blobs
```

`make report` runs the check, then the decoders in `Tools/Blobs/`, then `cakeunbake report`.
A blob byte counts only when a decoder reads it into fields and writes the same byte back.
Bytes that no decoder reads stay out of the count. The decoders do not read `Config/blobs.toml`.
