"""The verified blob spans of one cartridge image, found through the image's own tables.

The menu archive sits at 0x200000. The bank table follows it: a start and an end for the audio control file, the
sample file, the cues and the resource tree. What the linker and earlier builds left between the code segments
and the archive is searched for debug records, whole compressed streams, the code of an earlier link and the old files
that `stale` reads.
"""

from __future__ import annotations

import struct

from . import archive, audio, relink, rnc, sndebug, stale, tree
from .spans import BlobError, Ledger, check_disjoint, need, skip_gaps, uncovered

ARCHIVE = 0x200000
BANKS = struct.Struct(">8I")
RESOURCES = (
    "model", "intelligence", "object-types", "texture", "particle-effects", "level", "bit-sets", "level-bit-sets",
    "warp-destinations", "binaries", "object-types-b", "particle-swooshes", "dynamic-lights", "curves",
    "rumble-curve-pairs", "rumble-event-keys", "sprite", "graphic-set-types", "cinema", "link-group-types", "unused",
    "bloodlust-level", "resource-names", "bloodlust-weapons",
)  # fmt: skip


def walk_streams(ledger: Ledger, start: int, end: int) -> None:
    """Credit each compressed stream in [start, end) that passes both CRCs and writes back. The rest stay unread."""
    at = ledger.rom.find(b"RNC", start, end)
    while at >= 0:
        size = 3
        try:
            _payload, again = rnc.read(ledger.rom[at:end])
        except BlobError:
            pass  # a cut or overwritten stream earns nothing
        else:
            size = len(again)
            ledger.credit(at, again, f"stream.{at:x}", "stream")
        at = ledger.rom.find(b"RNC", at + size, end)


def walk_leftovers(
    ledger: Ledger,
    owned: list[tuple[int, int]],
    end: int,
    bank: tuple[int, int],
    waves: list[audio.Wave],
    samples: audio.Samples,
    link: relink.Link,
) -> None:
    for low, high in uncovered(owned, 0, end):
        stale.walk_sample_object(ledger, low, high, bank, waves, samples)
        walk_streams(ledger, low, high)
        taken = [(s.start, s.end) for s in ledger.spans]
        for start, stop in uncovered(taken, low, high):
            sndebug.walk_debug(ledger, start, stop)
        taken = [(s.start, s.end) for s in ledger.spans + ledger.unread]
        for start, stop in uncovered(taken, low, high):
            sndebug.walk_fragment(ledger, start, stop)
        relink.walk_link(ledger, low, high, link)
        stale.walk_archives(ledger, low, high)
        stale.walk_models(ledger, low, high)
        stale.walk_directories(ledger, low, high)


def decode(
    rom: bytes, owned: list[tuple[int, int]], functions: list[tuple[int, int]], samples: audio.Samples
) -> Ledger:
    """Every verified span of the image outside the `owned` ranges: the header, the code and the data segments. The
    `functions` are the ranges of the live functions inside the code."""
    ledger = Ledger(rom)
    table = archive.walk_archive(ledger, ARCHIVE)
    need(table + BANKS.size <= len(rom), "banks: no room for the table")
    words = BANKS.unpack_from(rom, table)
    control, waves, cues, resources = zip(words[::2], words[1::2], strict=True)
    need(control[0] == table + BANKS.size and list(words) == sorted(words), "banks: the table is out of order")
    need(resources[1] <= len(rom), "banks: the last bank runs past the image")
    ledger.credit(table, BANKS.pack(*words), "banks", "directory")
    wave_list = audio.walk_audio(ledger, control, waves, cues, samples)
    parts = tree.children(ledger, *resources, "resources", len(RESOURCES))
    for name, (start, end) in zip(RESOURCES, parts, strict=True):
        tree.walk(ledger, start, end, name, name)
    walk_leftovers(ledger, owned, ARCHIVE, waves, wave_list, samples, relink.Link(rom, functions))
    skip_gaps(ledger, owned)
    check_disjoint(ledger.spans, owned)
    return ledger
