"""Check that Splat symbol addresses start outside other declared objects."""

import re
import tomllib
from collections import defaultdict
from dataclasses import dataclass
from itertools import groupby
from operator import attrgetter
from pathlib import Path

DEFINITION = re.compile(r"\s*(\S+)\s*=\s*(0x[\da-fA-F]+)\s*;\s*")
ATTRIBUTE = re.compile(r"(\w+):([^\s]+)")


@dataclass(frozen=True)
class Symbol:
    path: Path
    line: int
    name: str
    address: int
    size: int


def find_interiors(files):
    groups = defaultdict(list)
    for path in files:
        for line, text in enumerate(path.read_text().splitlines(), 1):
            definition, _, comment = text.partition("//")
            if not definition.strip():
                continue
            match = DEFINITION.fullmatch(definition)
            if match is None:
                raise ValueError(f"{path}:{line}: invalid symbol definition")
            name, value = match.groups()
            attrs = dict(ATTRIBUTE.findall(comment))
            if attrs.get("ignore") == "true" or attrs.get("absolute") == "true":
                continue
            address = int(value, 16)
            # A different ROM-to-VRAM mapping can reuse the same virtual addresses.
            mapping = address - int(attrs["rom"], 0) if "rom" in attrs else None
            groups[attrs.get("segment"), mapping].append(
                Symbol(path, line, name, address, int(attrs.get("size", "0"), 0))
            )

    for symbols in groups.values():
        owner = None
        owner_end = 0
        by_address = attrgetter("address")
        for address, entries in groupby(sorted(symbols, key=by_address), key=by_address):
            # Check the entire group before allowing a same-start symbol to own a range.
            at_address = list(entries)
            if address < owner_end:
                for symbol in at_address:
                    yield symbol, owner
            largest = max(at_address, key=attrgetter("size"))
            if largest.size and address + largest.size > owner_end:
                owner = largest
                owner_end = address + largest.size


def check(tree):
    versions = tomllib.loads((tree / "config.toml").read_text())["version"]
    for version in sorted(versions):
        folder = tree / "Versions" / "".join(part.capitalize() for part in version.split("-"))
        files = [folder / "symbol_addrs.txt"]
        earlier = folder / "earlier_build_symbols.txt"
        if earlier.exists():
            files.append(earlier)
        yield from find_interiors(files)


def main():
    count = 0
    for symbol, owner in check(Path(__file__).resolve().parents[1]):
        print(f"{symbol.path}:{symbol.line}: {symbol.name} at {symbol.address:#x} "
              f"is inside {owner.name} at {owner.address:#x} in {owner.path}:{owner.line}")
        count += 1
    return int(bool(count))


if __name__ == "__main__":
    raise SystemExit(main())
