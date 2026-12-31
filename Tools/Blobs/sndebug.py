"""SN debug records left in the image by the linker: a linked stream and the records of object files.

Fields are little endian and unaligned, and a name is a length byte and that many printable characters. A linked
record is a value, a tag and the fields of the tag. An object record is the tag and its fields. The layouts below use
the letters of `struct`, `s` for a name, `d` for a count and its dimensions, `p` for a patch expression and `c` for a
counted run of machine code. A counted run that is nothing but C strings is a string section, and its strings are
read.
"""

from __future__ import annotations

import re
import struct
from typing import Any

from .spans import BlobError, Ledger, need

LINKED = {
    0x01: "s", 0x02: "s", 0x80: "", 0x82: "B", 0x84: "H", 0x86: "I", 0x88: "Is", 0x8A: "", 0x8C: "HIHIiIss",
    0x8E: "I", 0x90: "I", 0x92: "I", 0x94: "HHIs", 0x96: "HHIdss", 0x98: "II", 0x9A: "", 0x9C: "HIHIiIiIss",
}  # fmt: skip
OBJECT = {
    0x02: "c", 0x06: "H", 0x08: "I", 0x0A: "BHp", 0x0C: "HHIs", 0x0E: "Hs", 0x10: "HHBs", 0x12: "HIs", 0x14: "HBs",
    0x1C: "Hs", 0x2E: "B", 0x30: "HI", 0x32: "H", 0x34: "HB", 0x36: "HH", 0x38: "HI", 0x3A: "HIH", 0x3C: "H",
    0x4A: "HIHIHIHIis", 0x4C: "HII", 0x4E: "HII", 0x50: "HII", 0x52: "HIHHIs", 0x54: "HIHHIdss",
}  # fmt: skip
DEFINITIONS = {0x94: 0, 0x96: 0, 0x52: 2, 0x54: 2}  # the field that holds the storage class
CLASSES = frozenset(range(19)) | frozenset(range(100, 108))
LEAVES = {0x00: "<I", 0x02: "<H", 0x04: "<H", 0x0C: "<H", 0x16: "<H"}
SIZE_LIMIT = 1 << 24
MINIMUM = 50
MAGIC = b"LNK\x02"  # opens an object file
END = 0  # the tag that closes an object file
# A string section: each string with its zeros. Zeros that align the first one can lead it.
STRINGS = re.compile(rb"\0{0,3}(?:[\t\n\r\x20-\x7e]{3,}\0+)+")
STRING = re.compile(rb"([^\0]*)(\0+)")
ANCHORS = {True: re.compile(rb"[\x94\x96]"), False: re.compile(rb"[\x52\x54]|(?<=LNK\x02).", re.DOTALL)}


class Cursor:
    def __init__(self, data: bytes, at: int, end: int) -> None:
        self.data, self.at, self.end = data, at, end

    def take(self, size: int) -> bytes:
        need(self.at + size <= self.end, "debug: a record is cut")
        self.at += size
        return self.data[self.at - size : self.at]

    def number(self, layout: str) -> int:
        value: int = struct.unpack(layout, self.take(struct.calcsize(layout)))[0]
        return value

    def name(self) -> str:
        raw = self.take(self.take(1)[0])
        need(all(32 <= c < 127 for c in raw), "debug: a name is not printable")
        return raw.decode("ascii")

    def expression(self, depth: int = 0) -> tuple[Any, ...]:
        """A leaf with its number, or an operator and two operands."""
        op = self.take(1)[0]
        if op in LEAVES:
            return op, self.number(LEAVES[op])
        need(0x20 <= op <= 0x5A and op % 2 == 0 and depth < 16, "debug: an unknown patch operator")
        return op, self.expression(depth + 1), self.expression(depth + 1)

    def field(self, letter: str) -> Any:
        if letter == "s":
            return self.name()
        if letter == "p":
            return self.expression()
        if letter == "d":
            count = self.number("<H")
            need(count <= 8, "debug: too many dimensions")
            sizes = [self.number("<I") for _ in range(count)]
            need(all(x < SIZE_LIMIT for x in sizes), "debug: a dimension is too large")
            return sizes
        if letter == "c":
            return self.take(self.number("<H"))
        return self.number("<" + letter)


def _write_expression(node: tuple[Any, ...]) -> bytes:
    if node[0] in LEAVES:
        return bytes([node[0]]) + struct.pack(LEAVES[node[0]], node[1])
    return bytes([node[0]]) + _write_expression(node[1]) + _write_expression(node[2])


def _write_field(letter: str, value: Any) -> bytes:
    if letter == "s":
        return bytes([len(value)]) + value.encode("ascii")
    if letter == "p":
        return _write_expression(value)
    if letter == "d":
        return struct.pack(f"<H{len(value)}I", len(value), *value)
    if letter == "c":
        return struct.pack("<H", len(value)) + bytes(value)
    return struct.pack("<" + letter, value)


Record = tuple[int, int, list[Any]]  # the value, the tag and the fields


def read_record(data: bytes, at: int, end: int, linked: bool) -> tuple[Record, int]:
    """The record at `at` and where it ends. BlobError when no whole record is there."""
    cursor = Cursor(data, at, end)
    value = cursor.number("<I") if linked else 0
    tag = cursor.take(1)[0]
    layout = (LINKED if linked else OBJECT).get(tag)
    if layout is None:
        raise BlobError(f"debug: unknown tag {tag:#x}")
    fields = [cursor.field(letter) for letter in layout]
    if tag in DEFINITIONS:
        first = DEFINITIONS[tag]
        need(fields[first] in CLASSES and fields[first + 2] < SIZE_LIMIT, "debug: no such definition")
    return (value, tag, fields), cursor.at


def write_record(record: Record, linked: bool) -> bytes:
    value, tag, fields = record
    layout = (LINKED if linked else OBJECT)[tag]
    head = struct.pack("<IB", value, tag) if linked else bytes([tag])
    return head + b"".join(_write_field(letter, x) for letter, x in zip(layout, fields, strict=True))


def named(record: Record, linked: bool) -> bool:
    layout = (LINKED if linked else OBJECT)[record[1]]
    return any(letter == "s" and field for letter, field in zip(layout, record[2], strict=True))


def read_run(data: bytes, start: int, end: int, linked: bool) -> list[tuple[int, Record]]:
    """The records from `start` on. A run ends at its last record with a name that is not empty, because a record of
    numbers alone can also be read from the bytes that follow a stream."""
    out: list[tuple[int, Record]] = []
    at = start
    while at < end:
        try:
            record, stop = read_record(data, at, end, linked)
        except BlobError:
            break
        out.append((at, record))
        at = stop
    while out and not named(out[-1][1], linked):
        out.pop()
    return out


def write_strings(body: bytes) -> bytes | None:
    """The string section `body` written back from its strings, or None when it is something else."""
    if not STRINGS.fullmatch(body):
        return None
    strings = [(text.decode("ascii"), len(zeros)) for text, zeros in STRING.findall(body)]
    return b"".join(text.encode("ascii") + bytes(zeros) for text, zeros in strings)


def closing_records(data: bytes, at: int, end: int) -> list[tuple[int, Record]]:
    """The object records from `at` up to the tag that closes their file, or none when the tag does not follow them.
    They may carry no name."""
    out: list[tuple[int, Record]] = []
    while at < end and data[at] != END:
        try:
            record, stop = read_record(data, at, end, False)
        except BlobError:
            return []
        out.append((at, record))
        at = stop
    return out if at < end else []


def credit_run(ledger: Ledger, run: list[tuple[int, Record]], linked: bool) -> int:
    """Credit a run, less the machine code its object records carry, and give its end."""
    start = at = run[0][0]
    name = f"debug.{start:x}"
    pending = bytearray()
    for where, record in run:
        again = write_record(record, linked)
        need(ledger.rom[where : where + len(again)] == again, f"{name}: a record does not write back at {where:#x}")
        if not linked and record[1] == 0x02:
            ledger.credit(at, bytes(pending) + again[:3], name, "debug")
            strings = write_strings(record[2][0])
            if strings is None:
                ledger.skip(where + 3, where + len(again), f"{name}.code", "object code")
            else:
                ledger.credit(where + 3, strings, f"{name}.strings", "debug-text")
            at, pending = where + len(again), bytearray()
        else:
            pending += again
    if pending:
        ledger.credit(at, bytes(pending), name, "debug")
    return at + len(pending)


def walk_fragment(ledger: Ledger, start: int, end: int) -> None:
    """Credit a run of at least 50 records that fills [start, end) to the last byte. It needs no anchor: the rest of an
    object file that another segment cut off starts at any record."""
    for linked in ANCHORS:
        run = read_run(ledger.rom, start, end, linked)
        if len(run) >= MINIMUM and run[-1][0] + len(write_record(run[-1][1], linked)) == end:
            credit_run(ledger, run, linked)
            return


def walk_debug(ledger: Ledger, start: int, end: int) -> None:
    """Credit every run of at least 50 records in [start, end). A run starts at a definition record or right after the
    magic of an object file."""
    rom = ledger.rom
    at = start
    while at < end:
        found = []
        for linked, anchor in ANCHORS.items():
            lead = 4 if linked else 0
            hit = anchor.search(rom, at + lead, end)
            while hit:
                run = read_run(rom, hit.start() - lead, end, linked)
                if len(run) >= MINIMUM:
                    found.append((run[0][0], run, linked))
                    break
                hit = anchor.search(rom, hit.start() + 1, end)
        if not found:
            return
        first, run, linked = min(found, key=lambda x: x[0])
        if not linked and first - len(MAGIC) >= at and rom[first - len(MAGIC) : first] == MAGIC:
            ledger.credit(first - len(MAGIC), MAGIC, f"debug.{first - len(MAGIC):x}", "debug")
        closing = [] if linked else closing_records(rom, run[-1][0] + len(write_record(run[-1][1], linked)), end)
        at = credit_run(ledger, run + closing, linked)
        if closing:
            ledger.credit(at, bytes([END]), f"debug.{at:x}", "debug")
            at += 1
