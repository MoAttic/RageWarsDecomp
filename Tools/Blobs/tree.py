"""The resource tree: directories of relative offsets, record tables and compressed streams.

A directory is a count, `count + 1` offsets and zeros up to the next 8 bytes, where its first child starts. The last
offset is the end of the directory. A table is a stride, a count and that many records, with zeros up to the next 8
bytes. The rows of a table and a single record of a known struct are read by `records`. A leaf of any other shape, and a
table whose rows have no known struct, is recorded as unread and earns nothing.
"""

from __future__ import annotations

import struct
from itertools import pairwise

from . import records, rnc
from .records import align8
from .spans import BlobError, Ledger

STRIDE_LIMIT = 0x1000


def directory(data: bytes) -> list[int] | None:
    """The offsets of the directory that `data` holds from its first byte to its last, or None."""
    if len(data) < 8:
        return None
    count = struct.unpack_from(">I", data)[0]
    head = align8(8 + 4 * count)
    if head > len(data):
        return None
    offsets = list(struct.unpack_from(f">{count + 1}I", data, 4))
    if offsets[0] != head or offsets[-1] != len(data) or any(a > b for a, b in pairwise(offsets)):
        return None
    return offsets if data[8 + 4 * count : head] == bytes(head - 8 - 4 * count) else None


def write_directory(offsets: list[int]) -> bytes:
    return struct.pack(f">{len(offsets) + 1}I", len(offsets) - 1, *offsets).ljust(offsets[0], b"\0")


def table(data: bytes) -> tuple[int, list[bytes]] | None:
    """The stride and the records of the table that fills `data`, or None."""
    if len(data) < 8:
        return None
    stride, count = struct.unpack_from(">II", data)
    end = 8 + stride * count
    if stride >= STRIDE_LIMIT or (count and not stride) or align8(end) != align8(len(data)) or end > len(data):
        return None
    if any(data[end:]):
        return None
    return stride, [data[at : at + stride] for at in range(8, end, stride or 1)]


def walk_table(ledger: Ledger, start: int, end: int, name: str, kind: str, stride: int, rows: list[bytes]) -> None:
    """Credit the table header and each row read into the fields of its struct. A table with rows of no known struct
    earns nothing."""
    layout = records.find_row(name, stride)
    if rows and layout is None:
        ledger.skip(start, end, name, "table without a row reader")
        return
    pieces = [(0, struct.pack(">II", stride, len(rows)))]
    for index in range(len(rows)):
        at = 8 + index * stride
        assert layout is not None
        pieces += [(at + offset, again) for offset, again in layout.read(ledger.rom, start + at)]
        pieces.append((at + stride, b""))  # a gap ends with its row
    records.credit(ledger, start, end, name, kind, pieces)


def text(data: bytes) -> str | None:
    """The one printable string that fills `data`, padded with zeros to 8 bytes, or None."""
    body = data.rstrip(b"\0")
    if not body or align8(len(body) + 1) != len(data) or any(not 32 <= c < 127 for c in body):
        return None
    return body.decode("ascii")


def walk(ledger: Ledger, start: int, end: int, name: str, kind: str) -> None:
    """Credit every part of the resource at [start, end) that decodes, and record every other leaf as unread."""
    if start == end:
        return
    data = ledger.rom[start:end]
    if data[:3] == b"RNC":
        _payload, again = rnc.read(data)
        tail = data[len(again) :]
        if len(tail) < 8 and not any(tail):  # the alignment of the directory child
            again += bytes(len(tail))
        ledger.credit(start, again, name, kind)
        ledger.skip(start + len(again), end, f"{name}.slack", "stale bytes after a stream")
        return
    layout = records.find(name, len(data))
    if layout is not None:
        records.credit(ledger, start, end, name, kind, layout.read(ledger.rom, start))
        return
    offsets = directory(data)
    if offsets is not None:
        ledger.credit(start, write_directory(offsets), name, "directory")
        for index, (low, high) in enumerate(pairwise(offsets)):
            walk(ledger, start + low, start + high, f"{name}/{index}", kind)
        return
    rows = table(data)
    if rows is not None:
        walk_table(ledger, start, end, name, kind, *rows)
        return
    string = text(data)
    if string is not None:
        ledger.credit(start, string.encode("ascii").ljust(len(data), b"\0"), name, "text")
        return
    ledger.skip(start, end, name, "record without a reader")


def children(ledger: Ledger, start: int, end: int, name: str, count: int) -> list[tuple[int, int]]:
    """Credit the directory at [start, end), which must hold `count` children, and give their ranges."""
    offsets = directory(ledger.rom[start:end])
    if offsets is None or len(offsets) != count + 1:
        raise BlobError(f"{name}: no directory of {count} children at {start:#x}")
    ledger.credit(start, write_directory(offsets), name, "directory")
    return [(start + a, start + b) for a, b in pairwise(offsets)]
