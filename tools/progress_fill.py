"""Verify reproduced fill against the ROM partition and the linker map."""

import re
import tomllib

SECTION = re.compile(r"^\.\S+(?:\s+(.*))?$")
LOAD = re.compile(r"\s*(0x[\da-f]+)\s+(0x[\da-f]+)\s+load address (0x[\da-f]+)\s*", re.I)
FILL = re.compile(r"^\s+\*fill\*\s+(0x[\da-f]+)\s+(0x[\da-f]+)(?:\s|$)", re.I)


def ranges(start, mask, byte):
    return [(start + match.start(), start + match.end())
            for match in re.finditer(re.escape(byte) + b"+", mask)]


def mark(mask, start, end):
    if not (0 <= start < end <= len(mask)):
        raise ValueError(f"Range outside ROM: {start:#x}..{end:#x}")
    mask[start:end] = b"\x01" * (end - start)


def linked_layout(lines):
    load = None
    wrapped = False
    sections = []
    fill_ranges = []
    for line in lines:
        if section := SECTION.fullmatch(line.rstrip("\n")):
            load = LOAD.fullmatch(section[1] or "")
            wrapped = section[1] is None
        elif wrapped:
            load = LOAD.fullmatch(line)
            wrapped = False
        elif load and (fill := FILL.match(line)):
            vma, length, rom = (int(value, 16) for value in load.groups())
            address, size = (int(value, 16) for value in fill.groups())
            if size and vma <= address < address + size <= vma + length:
                fill_ranges.append((rom + address - vma, rom + address - vma + size))
            continue
        else:
            continue
        if load:
            _, length, rom = (int(value, 16) for value in load.groups())
            if length:
                sections.append((rom, rom + length))
    return sections, fill_ranges


def section_gaps(sections):
    gaps = set()
    end = 0
    for start, next_end in sorted(sections):
        if end and end < start:
            gaps.add((end, start))
        end = max(end, next_end)
    return gaps


def calculate(root, version, original, image, mapping, partition, catalogue, debt, map_lines):
    if original != image:
        raise ValueError(f"Linked ROM differs for {version}")
    size = len(original)
    occupied = bytearray(size)
    for _, start, length, *_ in mapping["fns"]:
        mark(occupied, start, start + length)
    for kind in ("data", "platform", "fill"):
        for start, end in mapping["spans"][kind]:
            mark(occupied, start, end)
    for row in catalogue.values():
        if row["state"] not in ("decoded", "identified"):
            continue
        for start, end in row.get("rom", {}).get(version, []):
            mark(occupied, start, end)

    path = root / f"versions/{version}/linker_fill.toml"
    fill = []
    explicit = set()
    for record in sorted(tomllib.loads(path.read_text())["fill"], key=lambda row: row["rom"]):
        start = record["rom"]
        payload = bytes.fromhex(record["bytes"])
        end = start + record["size"]
        if payload != original[start:end] or payload != image[start:end]:
            raise ValueError(f"Linker fill differs for {version} at {start:#x}")
        explicit.add((start, end))
        fill.extend(ranges(start, occupied[start:end], b"\x00"))
        mark(occupied, start, end)
    if sum(end - start for start, end in fill) != partition["linker_fill"]["bytes"]:
        raise ValueError(f"Disjoint linker fill differs for {version}: {fill}")

    data = bytearray(size)
    for start, end in mapping["spans"]["data"]:
        mark(data, start, end)
    unmatched = bytearray(size)
    for start, end in debt:
        if data[start:end].count(1) != end - start or any(unmatched[start:end]):
            raise ValueError(f"Invalid data debt range for {version} at {start:#x}")
        mark(unmatched, start, end)
    raw = partition["data"]
    if unmatched.count(1) != raw["bytes"] - raw["matched"]:
        raise ValueError(f"Data debt does not reconcile for {version}")

    zeros = bytearray(size)
    sections, fill_ranges = linked_layout(map_lines)
    for start, end in fill_ranges:
        if not 0 <= start < end <= size:
            raise ValueError(f"Map fill outside ROM for {version} at {start:#x}")
        for low, high in ranges(start, original[start:end], b"\x00"):
            for a, b in ranges(low, data[low:high], b"\x01"):
                mark(zeros, a, b)
    data_fill = [(a, b) for start, end in debt for a, b in ranges(start, zeros[start:end], b"\x01")]
    gaps = section_gaps(sections)
    residual = [
        (a, b) for a, b in map(tuple, debt)
        if not any(zeros[a:b]) and ((a, b) in explicit or ((a, b) in gaps and not any(original[a:b])))
    ]
    return {"linker": fill, "data_uncredited": data_fill, "data_layout": residual}
