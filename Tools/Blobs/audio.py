"""The libultra audio banks: the control file, the ADPCM samples and the compressed sequences.

The control file opens with a count and a pair for each bank file: its pointer and its first sample offset. Pointers
count from 0x800000 at the file start. Every record is read into fields and written back, no record overlaps another
of a different layout, and the bytes between records are zero alignment.

A sample frame is 9 bytes: a scale and predictor byte and 16 signed nibbles. The decoder makes 16 PCM samples from
it and the encoder makes the frame again from the PCM. A looped wave also stores 16 samples of decoder state, which
the decoded PCM has to hold at the loop.
"""

from __future__ import annotations

import hashlib
import struct
from dataclasses import dataclass
from itertools import pairwise

from . import tree
from .spans import Ledger, aligned, need

POINTER_BASE = 0x800000
FRAME = 9
SEQUENCE_HEAD = struct.Struct(">17I")  # 16 track offsets and the division


@dataclass(frozen=True)
class Wave:
    start: int
    size: int
    book: tuple[tuple[int, ...], ...]  # for each predictor, 8 weights of the older sample and 8 of the newer
    loop: tuple[int, tuple[int, ...]] | None  # the first sample of the loop and the state there


class Control:
    """The control file read through its pointers, with each record written back where it was read."""

    def __init__(self, data: bytes) -> None:
        self.data = data
        self.records: dict[int, bytes] = {}
        self.waves: dict[int, Wave] = {}

    def read(self, at: int, layout: str, zeros: tuple[int, ...] = ()) -> tuple[int, ...]:
        form = struct.Struct(">" + layout)
        need(0 <= at <= len(self.data) - form.size, f"control: a record at {at:#x} is outside the file")
        fields = form.unpack_from(self.data, at)
        need(not any(fields[i] for i in zeros), f"control: a reserved field of the record at {at:#x} is set")
        again = form.pack(*fields)
        need(self.records.setdefault(at, again) == again, f"control: two layouts claim the record at {at:#x}")
        return fields

    def pointers(self, at: int, count: int) -> list[int]:
        return [p - POINTER_BASE for p in self.read(at, f"{count}I")] if count else []

    def wave(self, at: int) -> None:
        base, size, kind, _flags, _pad, loop, book = self.read(at, "2i2BH2I", zeros=(4,))
        need(kind == 0 and base >= 0 and size > 0 and size % FRAME == 0, f"control: wave {at:#x} is not whole ADPCM")
        book -= POINTER_BASE
        order, count = self.read(book, "2i")
        need(order == 2 and 1 <= count <= 16, f"control: wave {at:#x} has a book of order {order}")
        weights = self.read(book + 8, f"{16 * count}h")
        state = None
        if loop:
            first, last, _repeats, *pcm = self.read(loop - POINTER_BASE, "3I16h")
            need(first < last <= size // FRAME * 16, f"control: wave {at:#x} loops outside its samples")
            state = (first, tuple(pcm))
        self.waves[at] = Wave(base, size, tuple(weights[i : i + 16] for i in range(0, len(weights), 16)), state)

    def bank(self, at: int) -> None:
        count, _flags, _pad, _rate, percussion = self.read(at, "H2B2I", zeros=(2,))
        instruments = self.pointers(at + 12, count) + ([percussion - POINTER_BASE] if percussion else [])
        for instrument in instruments:
            sounds = self.read(instrument, "12B2h")[13]
            need(sounds >= 0, f"control: instrument {instrument:#x} has {sounds} sounds")
            for sound in self.pointers(instrument + 16, sounds):
                envelope, keys, wave, *_mix = self.read(sound, "3I4B", zeros=(6,))
                self.read(envelope - POINTER_BASE, "3i2BH", zeros=(5,))
                self.read(keys - POINTER_BASE, "6BH", zeros=(6,))
                self.wave(wave - POINTER_BASE)

    def write(self) -> bytes:
        """Every record in its place, with the zeros that align them to 16 bytes."""
        out, at = bytearray(), 0
        for start, record in sorted(self.records.items()):
            need(start >= at and start - at < 16,f"control: records leave a gap or overlap at {start:#x}")
            out += bytes(start - at) + record
            at = start + len(record)
        need(0 <= len(self.data) - at < 16, "control: bytes follow the last record")
        return bytes(out).ljust(len(self.data), b"\0")


def read_control(data: bytes) -> Control:
    control = Control(data)
    (count,) = control.read(0, "I")
    need(1 <= count <= 16, f"control: {count} bank files")
    files = control.read(4, f"{2 * count}I")
    for pointer in files[::2]:
        magic, banks = control.read(pointer - POINTER_BASE, "2H")
        need(magic == 0x4231, f"control: no bank file at {pointer:#x}")
        for bank in control.pointers(pointer - POINTER_BASE + 4, banks):
            control.bank(bank)
    return control


Frame = tuple[int, int, list[int], dict[int, int]]


def _predict(weights: tuple[int, ...], older: int, newer: int, step: int, steps: list[int]) -> int:
    total = weights[step] * older + weights[8 + step] * newer
    for back in range(step):
        total += weights[8 + step - 1 - back] * steps[back]
    return total >> 11


def decode_samples(data: bytes, book: tuple[tuple[int, ...], ...]) -> list[Frame]:
    """Each frame as its shift, its predictor, 16 PCM samples and how far each clipped sample passed the 16 bit
    range."""
    frames: list[Frame] = []
    older = newer = 0
    for at in range(0, len(data), FRAME):
        shift, predictor = data[at] >> 4, data[at] & 15
        need(predictor < len(book) and shift <= 12, f"sample: frame {at // FRAME} has head {data[at]:#x}")
        weights = book[predictor]
        pcm: list[int] = []
        clipped = {}
        for half in (1, 5):
            steps: list[int] = []
            for byte in data[at + half : at + half + 4]:
                for nibble in (byte >> 4, byte & 15):
                    step = len(steps)
                    value = _predict(weights, older, newer, step, steps)
                    steps.append((nibble - (nibble >> 3 << 4)) << shift)
                    value += steps[step]
                    kept = max(-32768, min(32767, value))
                    if kept != value:
                        clipped[len(pcm)] = value - kept
                    pcm.append(kept)
            older, newer = pcm[-2:]
        frames.append((shift, predictor, pcm, clipped))
    return frames


def encode_samples(frames: list[Frame], book: tuple[tuple[int, ...], ...]) -> bytes:
    """The frames from PCM: each nibble is the difference of a sample and its prediction, over the scale."""
    out = bytearray()
    older = newer = 0
    for shift, predictor, pcm, clipped in frames:
        out.append(shift << 4 | predictor)
        for half in (0, 8):
            steps: list[int] = []
            for step in range(8):
                value = pcm[half + step] + clipped.get(half + step, 0)
                steps.append(value - _predict(book[predictor], older, newer, step, steps))
            for high, low in zip(steps[::2], steps[1::2], strict=True):
                out.append((high >> shift & 15) << 4 | low >> shift & 15)
            older, newer = pcm[half + 6 : half + 8]
    return bytes(out)


def holds_state(frames: list[Frame], first: int, state: tuple[int, ...]) -> bool:
    """Whether the frame that holds the loop start decodes to the stored state. The console and this decoder may round
    a step apart, so each sample may differ by 1."""
    return all(abs(a - b) <= 1 for a, b in zip(frames[first // 16][2], state, strict=True))


class Samples:
    """The sample reader. A wave that another version already proved, with the same bytes and book, is not run again."""

    def __init__(self) -> None:
        self.proved: dict[tuple[bytes, Wave], bytes] = {}

    def read(self, data: bytes, wave: Wave, name: str) -> bytes:
        key = (hashlib.sha256(data).digest(), wave)
        if key not in self.proved:
            frames = decode_samples(data, wave.book)
            if wave.loop is not None:
                need(holds_state(frames, *wave.loop), f"{name}: the PCM does not hold the stored loop state")
            self.proved[key] = encode_samples(frames, wave.book)
        return self.proved[key]


def read_varlen(data: bytes, at: int) -> tuple[int, int]:
    value = 0
    for count in range(4):
        need(at + count < len(data), "sequence: a length runs past the track")
        value = value << 7 | data[at + count] & 0x7F
        if data[at + count] < 0x80:
            return value, at + count + 1
    need(False, "sequence: a length is longer than 4 bytes")
    return 0, 0


def write_varlen(value: int) -> bytes:
    out = [value & 0x7F]
    while value := value >> 7:
        out.append(value & 0x7F | 0x80)
    return bytes(reversed(out))


def unpack_track(data: bytes, start: int, end: int) -> tuple[list[tuple[int, ...]], bytes]:
    """The stored bytes of a track as tokens, and the bytes they expand to. 0xFE opens a copy: a 16 bit distance back
    from the 0xFE in the stored bytes and a length, and may read an earlier track. 0xFE twice is the byte itself."""
    tokens: list[tuple[int, ...]] = []
    out, at = bytearray(), start
    while at < end:
        if data[at] != 0xFE:
            tokens.append((data[at],))
            out.append(data[at])
            at += 1
        elif data[at + 1 : at + 2] == b"\xfe":
            tokens.append((0xFE,))
            out.append(0xFE)
            at += 2
        else:
            need(at + 4 <= end, "sequence: a copy runs past the track")
            distance, length = struct.unpack_from(">HB", data, at + 1)
            need(length and SEQUENCE_HEAD.size <= at - distance, "sequence: a copy reaches before the first track")
            need(distance >= length, "sequence: a copy reads its own bytes")
            tokens.append((distance, length))
            out += data[at - distance : at - distance + length]
            at += 4
    return tokens, bytes(out)


def pack_track(tokens: list[tuple[int, ...]]) -> bytes:
    out = bytearray()
    for token in tokens:
        if len(token) == 2:
            out += b"\xfe" + struct.pack(">HB", *token)
        else:
            out += b"\xfe\xfe" if token[0] == 0xFE else bytes(token)
    return bytes(out)


META = {0x51: 3, 0x2E: 2, 0x2D: 6, 0x2F: 0}  # tempo, loop start, loop end and end of track, with their data sizes
DATA = {8: 2, 0xA: 2, 0xB: 2, 0xC: 1, 0xD: 1, 0xE: 2, 9: 2}
Event = tuple[int, bool, int, bytes, int]


def read_events(data: bytes) -> tuple[list[Event], int]:
    """The events of an expanded track up to its end event, and where that event ends. An event is its delta, whether
    its status byte is stored, the status, the data and, for a note, the duration."""
    events: list[Event] = []
    at = status = 0
    while True:
        delta, at = read_varlen(data, at)
        need(at < len(data), "sequence: the track ends inside an event")
        stored = data[at] >= 0x80
        if stored:
            status, at = data[at], at + 1
        need(status, "sequence: the first event has no status")
        if status == 0xFF:
            need(stored and at < len(data) and data[at] in META, "sequence: an unknown meta event")
            size = 1 + META[data[at]]
        else:
            need(status >> 4 in DATA, f"sequence: status {status:#x}")
            size = DATA[status >> 4]
        fields = data[at : at + size]
        need(len(fields) == size, "sequence: the track ends inside an event")
        need(status == 0xFF or max(fields) < 0x80, "sequence: a data byte has its high bit set")
        at += size
        duration = -1
        if status >> 4 == 9:
            duration, at = read_varlen(data, at)
        events.append((delta, stored, status, fields, duration))
        if status == 0xFF:
            if fields[0] == 0x2F:
                return events, at
            status = 0


def write_events(events: list[Event]) -> bytes:
    out = bytearray()
    for delta, stored, status, fields, duration in events:
        out += write_varlen(delta) + (bytes([status]) if stored else b"") + fields
        if duration >= 0:
            out += write_varlen(duration)
    return bytes(out)


def read_sequence(data: bytes) -> bytes:
    """A compressed sequence written back: 16 track offsets, a division, then the tracks end to end."""
    head = SEQUENCE_HEAD
    need(len(data) > head.size, "sequence: no room for the track table")
    *offsets, division = head.unpack_from(data)
    starts = [x for x in offsets if x]
    need(division and starts and starts[0] == head.size, "sequence: the first track does not follow the table")
    need(starts == sorted(starts) and starts[-1] < len(data), "sequence: the tracks are out of order")
    out = bytearray(head.pack(*offsets, division))
    for start, end in pairwise(starts + [len(data)]):
        tokens, expanded = unpack_track(data, start, end)
        events, stop = read_events(expanded)
        need(write_events(events) == expanded[:stop], "sequence: the events do not write back to the track")
        need(not any(expanded[stop:]) and len(expanded) - stop < 8, "sequence: bytes follow the end of a track")
        out += pack_track(tokens)
    return bytes(out)


def walk_audio(
    ledger: Ledger, control: tuple[int, int], samples: tuple[int, int], cues: tuple[int, int], reader: Samples
) -> list[Wave]:
    """Credit the three audio banks and give the waves of the control file."""
    rom = ledger.rom
    bank = read_control(rom[slice(*control)])
    ledger.credit(control[0], bank.write(), "audio.control", "audio")
    waves = {(w.start, w.size): w for w in bank.waves.values()}
    for (at, size), wave in sorted(waves.items()):
        start = samples[0] + at
        need(start + size <= samples[1], f"sample {at:#x} is outside the sample file")
        name = f"audio.sample.{start:x}"
        again = reader.read(rom[start : start + size], wave, name)
        ledger.credit(start, aligned(rom, samples[0], start, again), name, "audio")
    groups, music = tree.children(ledger, *cues, "audio.cues", 2)
    tree.walk(ledger, *groups, "audio.cues.0", "audio")
    ids, files = tree.children(ledger, *music, "audio.music", 2)
    tree.walk(ledger, *ids, "audio.music.ids", "audio")
    offsets = tree.directory(rom[slice(*files)])
    need(offsets is not None, "audio.music: no sequence directory")
    assert offsets is not None
    ledger.credit(files[0], tree.write_directory(offsets), "audio.music.files", "directory")
    for index, (low, high) in enumerate(pairwise(offsets)):
        start, end, name = files[0] + low, files[0] + high, f"audio.music.{index}"
        if index % 2:
            ledger.credit(start, read_sequence(rom[start:end]), name, "audio")
        else:
            tree.walk(ledger, start, end, name, "audio")
    return list(bank.waves.values())
