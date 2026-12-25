"""The single records of the resource tree, each read into the fields of the struct the game reads it through.

A record is a directory child of its own. The child is the struct rounded up to 8 bytes. Zeros after the struct are
that alignment. Any other bytes after it are memory that the build tool never set and no code reads, so they stay
unread.

| child                | struct of the game                                          | layout                       |
| -------------------- | ----------------------------------------------------------- | ---------------------------- |
| model/N/0/0          | CROMObjectInfo: bounds, head track, variation, unit scale   | 6 floats, 4 bytes, 2 halves  |
| level/N/0            | CROMLevel_t: grid, four colors, lighting flags, direction   | float, 13 bytes, 3 signed    |
| level/N/12/0         | SceneResourceSixWordRecord: origin, cell size, cell counts  | 4 floats, 2 words            |
| audio.cues.0/2/N/0   | the gain range of a sound variant (Channel_InitializeVoiceMix) | lowest and highest percent |
| audio.music.N (even) | SongHeader and Resource: tempo or volume, send or duration  | word, half                   |
"""

from __future__ import annotations

import re
import struct

from .spans import Ledger

LAYOUTS = tuple(
    (re.compile(name), struct.Struct(">" + layout))
    for name, layout in (
        (r"model/\d+/0/0", "6f4B2H"),
        (r"level/\d+/0", "f13B3b"),
        (r"level/\d+/12/0", "4f2i"),
        (r"audio\.cues\.0/2/\d+/0", "2B"),
        (r"audio\.music\.\d+", "iH"),
    )
)


def align8(size: int) -> int:
    return size + 7 & ~7


def find(name: str, size: int) -> struct.Struct | None:
    """The layout of the record `name` that fills a child of `size` bytes, or None."""
    for pattern, layout in LAYOUTS:
        if align8(layout.size) == size and pattern.fullmatch(name):
            return layout
    return None


def credit(ledger: Ledger, start: int, end: int, name: str, kind: str, layout: struct.Struct) -> None:
    """Credit the record at [start, end) as its fields written back, with the alignment zeros that follow it."""
    again = layout.pack(*layout.unpack_from(ledger.rom, start))
    tail = ledger.rom[start + len(again) : end]
    if not any(tail):
        ledger.credit(start, again + tail, name, kind)
        return
    ledger.credit(start, again, name, kind)
    ledger.skip(start + len(again), end, f"{name}.unset", "record padding without a reader")
