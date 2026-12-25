"""The records and record tables of the resource tree, each read into the fields of the struct the game reads it through.

A record is a directory child of its own: the struct rounded up to 8 bytes. A table is a stride, a count and that many
records, with zeros up to the next 8 bytes. A layout is a list of `struct` formats, `z<n>` for a name in a buffer of n
bytes and `x<n>` for n bytes that are no field. Bytes that are no field are a gap: zeros there are alignment and count,
anything else is memory that the build tool never set and no code reads, so it stays unread. The same holds for the
bytes of a name buffer after its terminator and for the bytes of a row or child after its struct.

| child                   | struct of the game                                          |
| ----------------------- | ----------------------------------------------------------- |
| model/N/0/0             | CROMObjectInfo: bounds, head track, variation, unit scale   |
| model/N/0/1             | table of the sorted animation kinds (Gobjinst_LoadModel)    |
| level/N/0               | CROMLevel_t: grid, four colors, lighting flags, direction   |
| level/N/12/0            | SceneResourceSixWordRecord: origin, cell size, cell counts  |
| audio.cues.0/0, /1      | tables of the sorted sound ids and their pick weights       |
| audio.cues.0/2/N/0      | the gain range of a sound variant (Channel_InitializeVoiceMix) |
| audio.cues.0/2/N/1      | table of SoundDescriptor, one per voice of a variant        |
| audio.cues.0/3, /5      | tables of SoundEnvelope: volume and pan envelope presets    |
| audio.cues.0/4          | table of VoicePitchAngles: pitch ramp presets               |
| audio.music.ids         | table of the sequence ids                                   |
| audio.music.N (even)    | SongHeader and Resource: tempo or volume, send or duration  |
| cinema/0                | table of TrackResourceEntry: the cinema directory           |
| cinema/N/0/N/0, /2      | table of CVector3: eye and target points of a clip          |
| cinema/N/0/N/1, /3      | table of f32: the spline weights of those points            |
| cinema/N/0/N/4          | the two hold flags of a clip                                |
| cinema/N/3              | table of ScalarPair: value and time (Track_EvaluateTrackScalar) |
"""

from __future__ import annotations

import re
import struct

from .spans import Ledger

Pieces = list[tuple[int, bytes]]  # each read range as its offset and the bytes written back from its fields


class Layout:
    def __init__(self, *parts: str) -> None:
        self.parts = parts
        self.size = sum(int(p[1:]) if p[0] in "xz" else struct.calcsize(">" + p) for p in parts)

    def read(self, data: bytes, at: int) -> Pieces:
        """The fields at `at` written back."""
        out: Pieces = []
        here = 0
        for part in self.parts:
            if part[0] == "x":
                here += int(part[1:])
                continue
            if part[0] == "z":
                size = int(part[1:])
                name, end, _rest = data[at + here : at + here + size].partition(b"\0")
                text = name.decode("latin-1")
                out.append((here, text.encode("latin-1") + end))
            else:
                form = struct.Struct(">" + part)
                size = form.size
                out.append((here, form.pack(*form.unpack_from(data, at + here))))
            here += size
        return out


RECORDS = tuple(
    (re.compile(name), layout)
    for name, layout in (
        (r"model/\d+/0/0", Layout("6f4B2H")),
        (r"level/\d+/0", Layout("f13B3b")),
        (r"level/\d+/12/0", Layout("4f2i")),
        (r"audio\.cues\.0/2/\d+/0", Layout("2B")),
        (r"audio\.music\.\d+", Layout("iH")),
        (r"cinema/\d+/0/\d+/4", Layout("2i")),
    )
)
# The row size of each table, which its own header has to give. A row layout may be shorter than it.
ENVELOPE = Layout("3H2h")  # three packed levels, the frames of the ramp and the delay before it
TABLES = tuple(
    (re.compile(name), stride, layout)
    for name, stride, layout in (
        (r"audio\.cues\.0/[01]", 4, Layout("i")),
        (r"audio\.cues\.0/2/\d+/1", 24, Layout("2h2bH3h2b3h")),
        (r"audio\.cues\.0/[35]", 12, ENVELOPE),
        (r"audio\.cues\.0/4", 12, Layout("3H2h")),  # heading, pitch, target, steps and delay
        (r"audio\.music\.ids", 4, Layout("i")),
        (r"model/\d+/0/1", 4, Layout("i")),
        (r"cinema/0", 76, Layout("4i", "x8", "z32", "2f3I")),
        (r"cinema/\d+/0/\d+/[02]", 12, Layout("3f")),
        (r"cinema/\d+/0/\d+/[13]", 4, Layout("f")),
        (r"cinema/\d+/3", 8, Layout("2f")),
    )
)


def align8(size: int) -> int:
    return size + 7 & ~7


def find(name: str, size: int) -> Layout | None:
    """The layout of the record `name` that fills a child of `size` bytes, or None."""
    name = name.removeprefix("stale.")  # an old resource has the layouts of the live one
    for pattern, layout in RECORDS:
        if align8(layout.size) == size and pattern.fullmatch(name):
            return layout
    return None


def find_row(name: str, stride: int) -> Layout | None:
    """The layout of one row of the table `name` whose header gives `stride`, or None."""
    name = name.removeprefix("stale.")
    for pattern, size, layout in TABLES:
        if size == stride and pattern.fullmatch(name):
            return layout
    return None


def credit(ledger: Ledger, start: int, end: int, name: str, kind: str, pieces: Pieces) -> None:
    """Credit [start, end) as the pieces written back, with the zero gaps between them. A gap that holds anything else
    stays unread."""
    run_at, run = start, bytearray()
    for offset, again in [*pieces, (end - start, b"")]:
        low = run_at + len(run)
        high = start + offset
        if any(ledger.rom[low:high]):
            if run:
                ledger.credit(run_at, bytes(run), name, kind)
            ledger.skip(low, high, f"{name}.unset", "bytes that are no field of the record")
            run_at, run = high, bytearray()
        else:
            run += bytes(high - low)
        run += again
    if run:
        ledger.credit(run_at, bytes(run), name, kind)
