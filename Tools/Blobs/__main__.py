"""Write `build/<version>/blobs-decoded.json` for `cakeunbake report`.

    python3 -m Tools.Blobs [version ...]

Each span is a byte range that a decoder read into fields and wrote back to the same bytes. A dump that is missing or
does not hash to the hash of record stops the run, and so does a bank that does not decode.
"""

from __future__ import annotations

import csv
import hashlib
import json
import sys
import tomllib
from collections import Counter
from pathlib import Path
from tempfile import NamedTemporaryFile
from typing import Any

from .audio import Samples
from .image import decode
from .spans import BlobError, Ledger, need

HEADER = 0x1000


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
    try:
        for name in argv or versions:
            need(name in versions, f"no version {name} in cakeunbake.toml")
            out = root / project["project"]["build"] / name / "blobs-decoded.json"
            out.unlink(missing_ok=True)  # a failed run must not leave the spans of an earlier one
            rom = (root / versions[name]["dump"]).read_bytes()
            need(hashlib.sha1(rom).hexdigest() == versions[name]["hash"], f"{name}: the dump is not the one of record")
            functions = function_ranges(root / "versions" / name / "symbols.tsv", versions[name])
            ledger = decode(rom, owned_ranges(versions[name]), functions, samples)
            write(out, ledger)
            print(summary(name, ledger))
    except (BlobError, OSError) as error:
        print(f"blobs: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
