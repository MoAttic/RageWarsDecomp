"""Write `build/<version>/blobs-decoded.json` for `cakeunbake report`.

    python3 -m Tools.Blobs [version ...]

Each span is a byte range that a decoder read into fields and wrote back to the same bytes. A dump that is missing or
does not hash to the hash of record stops the run, and so does a bank that does not decode.
"""

from __future__ import annotations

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
            ledger = decode(rom, owned_ranges(versions[name]), samples)
            write(out, ledger)
            print(summary(name, ledger))
    except (BlobError, OSError) as error:
        print(f"blobs: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
