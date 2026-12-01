# Contributing to Turok: Rage Wars

## Layout

The game sources are under `Source/`, with headers under `Include/` and SDK code under `sdk/`.
[docs/progress.md](docs/progress.md) says what each figure in the README's progress block counts.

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
