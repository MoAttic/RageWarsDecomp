"""What earlier builds left between the segments: menu archives, model resources and an object file of samples.

A later build wrote over an earlier one without clearing the cartridge, so parts of the old files survive between the
new segments. They are read here with the layouts of the files they were, and only the whole records that survive count.

A menu archive left at a page boundary is cut off by the next one. Its directory and whole image descriptors survive.

A model resource is a directory of four children whose first is a directory of the object info and the animation
kinds. Its children are read as the live ones are. A child that was written over stays unread.

The head of any other old directory counts when its first child is a stream that reads, or such a directory.

A linker object file holds a section in code records: the byte 2, a 16 bit little endian length and that many bytes.
Where the bytes of the records, joined, are one run of the sample file, the frames of each wave are decoded with the
book of the live wave.
"""

from __future__ import annotations

import struct
from collections.abc import Iterable
from itertools import pairwise

from . import archive, audio, tree
from .spans import BlobError, Ledger, Span, need, uncovered

CHILD_LIMIT = 0x1000  # more children than any directory of the game has
CHUNK = 0x4000  # the length of a full code record of the object file
CHUNK_HEAD = struct.pack("<BH", 2, CHUNK)


def free(ledger: Ledger, start: int, end: int) -> list[tuple[int, int]]:
    """The parts of [start, end) that nothing has read or refused yet."""
    return uncovered([(s.start, s.end) for s in ledger.spans + ledger.unread], start, end)


def adopt(ledger: Ledger, scratch: Ledger) -> None:
    """Take the spans a trial decode verified, less the bytes that were read before."""
    need(ledger.rom is scratch.rom, "cannot transfer verified spans to a different image")
    for span in scratch.spans:
        for start, end in uncovered([(s.start, s.end) for s in ledger.spans], span.start, span.end):
            ledger.spans.append(Span(start, end, span.name, span.kind))


def archive_head(rom: bytes, at: int) -> dict[str, tuple[int, int]] | None:
    """The sections of the menu archive whose directory is at `at`, as ranges from its start, or None."""
    if at + archive.HEAD.size > len(rom):
        return None
    words = archive.HEAD.unpack_from(rom, at)
    if words[0] != archive.HEAD.size or words[20] != 0xFFFFFFFF:
        return None
    sections = {}
    offset = archive.HEAD.size
    for name, first, size in zip(archive.SECTIONS, words[::2], words[1::2], strict=False):
        if first != offset:
            return None
        sections[name] = (offset, offset + size)
        offset += size
    return sections


def walk_archives(ledger: Ledger, low: int, high: int) -> None:
    """Credit the directory and the whole image descriptors of each old menu archive in [low, high)."""
    rom = ledger.rom
    heads = []
    at = rom.find(struct.pack(">I", archive.HEAD.size), low, high)
    while at >= 0:
        sections = archive_head(rom, at)
        if sections is not None and free(ledger, at, at + archive.HEAD.size) == [(at, at + archive.HEAD.size)]:
            heads.append((at, sections))
        at = rom.find(struct.pack(">I", archive.HEAD.size), at + 1, high)
    for index, (at, sections) in enumerate(heads):
        stop = heads[index + 1][0] if index + 1 < len(heads) else high
        name = f"stale.menu.{at:x}"
        words = [word for first, last in sections.values() for word in (first, last - first)]
        ledger.credit(at, archive.HEAD.pack(*words, 0xFFFFFFFF), f"{name}.directory", "stale-menu")
        first, last = sections["image"]
        pixels = sections["pixel"][1] - sections["pixel"][0]
        for record in range(at + first, min(at + last, stop) - archive.IMAGE.size + 1, archive.IMAGE.size):
            row = archive.IMAGE.unpack_from(rom, record)
            z0, z1, depth, width, height, _colors, z2, z3, data, shades = row
            if z0 or z1 or z2 or z3 or depth not in archive.ROW_PIXELS or not (width and height):
                break
            if data >= pixels or shades >= pixels:
                break
            ledger.credit(record, archive.IMAGE.pack(*row), f"{name}.image", "stale-menu")


def model_offsets(rom: bytes, at: int, high: int) -> list[int] | None:
    """The offsets of the four children of the model resource at `at`, or None when its object info is not there."""
    head = 24
    if at + head > high or rom[at : at + 8] != struct.pack(">2I", 4, head):
        return None
    offsets = list(struct.unpack_from(">5I", rom, at + 4))
    if any(a > b for a, b in pairwise(offsets)) or at + offsets[1] > high:
        return None
    info = tree.directory(rom[at + offsets[0] : at + offsets[1]])
    return offsets if info is not None and len(info) == 3 else None


def walk_models(ledger: Ledger, low: int, high: int) -> None:
    """Credit what survives of each old model resource in [low, high)."""
    rom = ledger.rom
    marker = struct.pack(">2I", 4, 24)
    at = rom.find(marker, low, high)
    while at >= 0:
        offsets = model_offsets(rom, at, high)
        if offsets is not None:
            scratch = Ledger(rom)
            name = f"stale.model/{at}"
            scratch.credit(at, tree.write_directory(offsets), name, "stale-model")
            for index, (first, last) in enumerate(pairwise(offsets)):
                if at + last > high:
                    continue  # written over
                child = Ledger(rom)
                try:
                    tree.walk(child, at + first, at + last, f"{name}/{index}", "stale-model")
                except BlobError:
                    continue  # a stream that was written over in part
                scratch.spans += child.spans
            adopt(ledger, scratch)
        at = rom.find(marker, at + 1, high)


def directory_head(rom: bytes, at: int, high: int) -> list[int] | None:
    """The offsets of the directory whose head is at `at`, when the head is whole inside [at, high), or None. The
    children may run past `high`, where a later build wrote over them."""
    if at + 8 > high:
        return None
    count, first = struct.unpack_from(">2I", rom, at)
    head = tree.align8(8 + 4 * count)
    if not 0 < count < CHILD_LIMIT or first != head or at + head > high:
        return None
    offsets = list(struct.unpack_from(f">{count + 1}I", rom, at + 4))
    if any(a > b for a, b in pairwise(offsets)) or any(rom[at + 8 + 4 * count : at + head]):
        return None
    return offsets


def walk_directories(ledger: Ledger, low: int, high: int) -> None:
    """Credit the head of each old directory in [low, high) whose first child is a stream or another such directory."""
    rom = ledger.rom
    known = {s.start for s in ledger.spans if s.kind in ("stream", "stale-model", "directory")}
    for start, end in reversed(free(ledger, low, high)):
        for at in range(end - 16, start - 1, -1):
            offsets = directory_head(rom, at, end)
            if offsets is None or at + offsets[0] not in known:
                continue
            again = tree.write_directory(offsets)
            if free(ledger, at, at + len(again)) != [(at, at + len(again))]:
                continue
            ledger.credit(at, again, f"stale.directory.{at:x}", "stale-directory")
            known.add(at)


def chunks(rom: bytes, low: int, high: int) -> tuple[list[int], list[tuple[int, int]]] | None:
    """The heads of the code records in [low, high) and the ranges of the bytes they hold, or None. The first range is
    the rest of a record whose head is gone, and the last record may be cut off."""
    at = rom.find(CHUNK_HEAD, low, high)
    step = len(CHUNK_HEAD) + CHUNK
    while at >= 0 and rom[at + step : at + step + len(CHUNK_HEAD)] != CHUNK_HEAD:
        at = rom.find(CHUNK_HEAD, at + 1, high)
    if at < 0 or at - low > CHUNK:
        return None
    heads, ranges = [], [(low, at)]
    while at + len(CHUNK_HEAD) <= high and rom[at : at + len(CHUNK_HEAD)] == CHUNK_HEAD:
        heads.append(at)
        ranges.append((at + len(CHUNK_HEAD), min(at + step, high)))
        at += step
    return heads, ranges


def walk_sample_object(
    ledger: Ledger, low: int, high: int, bank: tuple[int, int], waves: Iterable[audio.Wave], reader: audio.Samples
) -> None:
    """Credit the object file in [low, high) whose code records hold one run of the sample file at `bank`."""
    rom = ledger.rom
    found = chunks(rom, low, high)
    if found is None:
        return
    heads, ranges = found
    stop = ranges[-1][1]
    if free(ledger, low, stop) != [(low, stop)]:
        return
    body = b"".join(rom[a:b] for a, b in ranges)
    first = rom.find(body, *bank) - bank[0]
    if first < 0:
        return

    def credit(offset: int, again: bytes, name: str) -> None:
        """Credit `again`, which sits at `offset` of the joined bytes, in the records that hold it."""
        for a, b in ranges:
            size = b - a
            if offset < size and again:
                part, again = again[: size - offset], again[size - offset :]
                ledger.credit(a + offset, part, name, "stale-samples")
                offset = size
            offset -= size

    for at in heads:
        ledger.credit(at, CHUNK_HEAD, f"stale.object.{at:x}", "stale-samples")
    for wave in sorted(set(waves), key=lambda w: w.start):
        skip = max(0, -((wave.start - first) // audio.FRAME))  # frames before the run starts
        start = wave.start + skip * audio.FRAME - first
        end = min(wave.start + wave.size - first, len(body))
        end -= (end - start) % audio.FRAME
        if start >= end:
            continue
        name = f"stale.sample.{bank[0] + wave.start:x}"
        data = body[start:end]
        if (start, end) == (wave.start - first, wave.start - first + wave.size):
            again = reader.read(data, wave, name)
        else:
            again = audio.encode_samples(audio.decode_samples(data, wave.book), wave.book)
        credit(start, again, name)
        pad = -(wave.start + wave.size) % 8
        padding = bytes(min(pad, len(body) - end))
        if end == wave.start + wave.size - first and body[end : end + pad] == padding:
            credit(end, padding, name)
