"""Write `build/<version>/blobs-decoded.json` for `cakeunbake report`.

    python3 -m Tools.Blobs [version ...]

Each span is a byte range that a decoder read into fields and wrote back to the same bytes. The code
and data of earlier links are read with the live ones of every version, so each run needs all dumps. A dump that is missing or
does not hash to the hash of record stops the run, and so does a bank that does not decode.
"""

from __future__ import annotations

import csv
import hashlib
import json
import struct
import sys
import tomllib
from collections import Counter
from pathlib import Path
from tempfile import NamedTemporaryFile
from typing import Any

from .audio import Samples
from .image import LiveTail, decode
from .moved import Segments
from .relink import Link
from .spans import BlobError, Ledger, need, uncovered

HEADER = 0x1000
# Where the live data of the main data segment ends in each image. The recorded segment runs on into what earlier builds
# left, or in us-rev1 stops before the RSP programs. A match with a leftover shows nothing, because both are leftovers.
# The last live words are the `NAMES` addresses of the strings before them, and `live_end` checks them.
MAIN_DATA = "game_data"
LIVE_END = {"us": 0xE1A20, "us-rev1": 0xE7090, "eu": 0xF3760, "eu-x": 0xEE940, "de": 0xE2D70}
NAMES = 4
NAMES_REACH = 0x100  # the strings lie at most this far before the end
# A code segment holds tables between its functions. A shorter range can be fill that an earlier build left there.
TABLE = 0x100
TABLE_ALIGNMENT = 16  # the bytes before a table, up to this, are such fill too


def owned_ranges(version: dict[str, Any]) -> list[tuple[int, int]]:
    """The cartridge header and the code and data segments, which the report counts elsewhere."""
    return [(0, HEADER)] + [(s["rom"], s["end"]) for s in version["segment"]]


def function_ranges(path: Path, version: dict[str, Any]) -> list[tuple[int, int]]:
    """The image ranges of the functions that the symbol table at `path` names. Each lies in one segment."""
    out = []
    with path.open(encoding="utf-8", newline="") as table:
        for row in csv.DictReader(table, delimiter="\t"):
            if row["kind"] != "func":
                continue
            address, size = int(row["address"], 16), int(row["size"])
            homes = [
                s["rom"] + address - s["vram"]
                for s in version["segment"]
                if 0 <= address - s["vram"] <= s["end"] - s["rom"] - size
            ]
            need(len(homes) == 1, f"{path}: {row['name']} lies in {len(homes)} segments")
            out.append((homes[0], homes[0] + size))
    return out


def live_end(rom: bytes, version: dict[str, Any], segment: dict[str, Any]) -> int:
    """Where the live data of the main data segment ends. The words before it must name strings just before them."""
    end = LIVE_END[version["name"]]
    address = segment["vram"] + end - segment["rom"]
    names = struct.unpack_from(f">{NAMES}I", rom, end - 4 * NAMES)
    good = all(address - NAMES_REACH <= x < address - 4 * NAMES for x in names)
    need(good, f"{version['name']}: the live data does not end at {end:#x}")
    return end


def data_segments(rom: bytes, version: dict[str, Any], functions: list[tuple[int, int]]) -> list[tuple[str, bytes]]:
    """The live data of a version, with its name: each data segment, and the tables between the `functions`."""
    ranges = []
    for segment in version["segment"]:
        start, end = segment["rom"], segment["end"]
        if segment["name"] == MAIN_DATA:
            ranges.append((start, live_end(rom, version, segment)))
        elif not segment.get("code", True):
            ranges.append((start, end))
        else:
            tables = [(low + -low % TABLE_ALIGNMENT, high) for low, high in uncovered(functions, start, end)]
            ranges += [(low, high) for low, high in tables if high - low >= TABLE]
    return [(version["name"], rom[low:high]) for low, high in ranges]


def live_tail(rom: bytes, version: dict[str, Any], data: list[tuple[str, bytes]]) -> LiveTail | None:
    """The live data past the end of the recorded main data segment, or None. Only the other versions can show it."""
    for segment in version["segment"]:
        if segment["name"] == MAIN_DATA and live_end(rom, version, segment) > segment["end"]:
            others = Segments([x for x in data if x[0] != version["name"]])
            return LiveTail(segment["end"], live_end(rom, version, segment), others)
    return None


def read_dump(root: Path, version: dict[str, Any]) -> bytes:
    rom = (root / version["dump"]).read_bytes()
    need(hashlib.sha1(rom).hexdigest() == version["hash"], f"{version['name']}: the dump is not the one of record")
    return rom


def write(path: Path, ledger: Ledger) -> None:
    rows = [{"start": s.start, "end": s.end, "name": s.name, "kind": s.kind, "exact": True} for s in sorted(ledger.spans)]
    path.parent.mkdir(parents=True, exist_ok=True)
    with NamedTemporaryFile(mode="w", encoding="utf-8", dir=path.parent, delete=False) as output:
        pending = Path(output.name)
        try:
            with output:
                json.dump(rows, output, indent=0)
                output.write("\n")
            pending.replace(path)
        finally:
            pending.unlink(missing_ok=True)


def summary(name: str, ledger: Ledger) -> str:
    kinds: Counter[str] = Counter()
    for span in ledger.spans:
        kinds[span.kind] += span.end - span.start
    unread = sum(s.end - s.start for s in ledger.unread)
    done = sum(kinds.values())
    lines = [f"{name}: {done} of {done + unread} blob bytes verified in {len(ledger.spans)} spans, {unread} unread"]
    return "\n".join(lines + [f"  {kind} {size}" for kind, size in kinds.most_common()])


def main(argv: list[str]) -> int:
    root = Path.cwd()
    project = tomllib.loads((root / "cakeunbake.toml").read_text(encoding="utf-8"))
    versions = {v["name"]: v for v in project["version"]}
    samples = Samples()
    names = argv or list(versions)
    try:
        for name in names:
            need(name in versions, f"no version {name} in cakeunbake.toml")
        outs = {name: root / project["project"]["build"] / name / "blobs-decoded.json" for name in names}
        for out in outs.values():
            out.unlink(missing_ok=True)  # a failed run must not leave the spans of an earlier one
        roms = {name: read_dump(root, version) for name, version in versions.items()}
        functions = {
            name: function_ranges(root / "versions" / name / "symbols.tsv", version) for name, version in versions.items()
        }
        links = [Link(roms[name], functions[name]) for name in versions]
        live = [x for name, version in versions.items() for x in data_segments(roms[name], version, functions[name])]
        data = Segments(live)
        for name, out in outs.items():
            tail = live_tail(roms[name], versions[name], live)
            ledger = decode(roms[name], owned_ranges(versions[name]), links, data, samples, tail)
            write(out, ledger)
            print(summary(name, ledger))
    except (BlobError, OSError) as error:
        print(f"blobs: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
