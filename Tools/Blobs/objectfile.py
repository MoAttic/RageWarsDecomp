"""A linker object file that an earlier build left: its code records, and the section they hold as joined bytes.

A code record is the byte 2, a 16 bit little endian length and that many bytes. A section longer than one record is
cut into records of `CHUNK` bytes, so a head sits in the middle of whatever crosses it. The section is read from the
joined bytes, and what a decoder verified there is credited to the image in the parts that the heads leave.

The file can start before the first head of the run, so up to `CHUNK` bytes before that head belong to it. The last
record can be cut off by what a later build wrote.
"""

from __future__ import annotations

import struct
from bisect import bisect_right
from dataclasses import dataclass

from .spans import Ledger

CHUNK = 0x4000  # the length of a full code record
HEAD = struct.pack("<BH", 2, CHUNK)
STEP = len(HEAD) + CHUNK


@dataclass(frozen=True)
class Section:
    """The joined bytes of the records, and where they sit in the image."""

    heads: tuple[int, ...]
    ranges: tuple[tuple[int, int], ...]
    body: bytes

    @property
    def start(self) -> int:
        return min(self.heads[0], self.ranges[0][0])

    @property
    def end(self) -> int:
        return self.ranges[-1][1]

    def credit(self, ledger: Ledger, offset: int, again: bytes, name: str, kind: str) -> None:
        """Credit `again`, which sits at `offset` of the joined bytes, in the records that hold it."""
        starts = [0]
        for a, b in self.ranges:
            starts.append(starts[-1] + b - a)
        while again:
            index = bisect_right(starts, offset) - 1
            size = starts[index + 1] - offset
            ledger.credit(self.ranges[index][0] + offset - starts[index], again[:size], name, kind)
            offset, again = offset + len(again[:size]), again[size:]

    def credit_heads(self, ledger: Ledger, kind: str) -> None:
        for at in self.heads:
            ledger.credit(at, HEAD, f"stale.object.{at:x}", kind)


def find(rom: bytes, low: int, high: int) -> Section | None:
    """The section whose code records are in [low, high), or None. It takes two heads one record apart to show one."""
    at = rom.find(HEAD, low, high)
    while at >= 0 and (at + STEP + len(HEAD) > high or rom[at + STEP : at + STEP + len(HEAD)] != HEAD):
        at = rom.find(HEAD, at + 1, high)
    if at < 0:
        return None
    heads, ranges = [], [(max(low, at - CHUNK), at)]
    while at + len(HEAD) < high and rom[at : at + len(HEAD)] == HEAD:
        heads.append(at)
        ranges.append((at + len(HEAD), min(at + STEP, high)))
        at += STEP
    return Section(tuple(heads), tuple(r for r in ranges if r[0] < r[1]), b"".join(rom[a:b] for a, b in ranges))
