"""Unit tests for Tools/Blobs. Every input is made here, so no game byte is involved.

Run from the root of the checkout: python3 -m unittest Tools.test_blobs
"""

import contextlib
import hashlib
import io
import json
import os
import struct
import tempfile
import unittest
import unittest.mock
from pathlib import Path

from Tools.Blobs import __main__ as command
from Tools.Blobs import archive, audio, image, moved, objectfile, pool, records, relink, rnc, sndebug, stale, tree
from Tools.Blobs.spans import BlobError, Ledger, Span, aligned, check_disjoint, skip_gaps, uncovered

FLAT = [4] * 16
BOOK = ((0,) * 8 + (2048,) + (0,) * 7, (0,) * 8 + (1024,) * 8)


def pack_stream(method, payload, stream, chunks=1):
    head = struct.pack(">II2H", len(payload), len(stream), rnc.crc16(payload), rnc.crc16(stream))
    return b"RNC" + bytes([method]) + head + bytes([0, chunks]) + stream


def stream1(text=b"abcabcabcabcX"):
    pairs = [(text[:3], 3, 9), (text[-1:], 0, 0)]
    return pack_stream(1, text, rnc.encode1(0, [([FLAT] * 3, pairs)]))


def stream2():
    tokens = [("literal", b"a"), ("literal", b"b"), ("match", 2, 2), ("match", 3, 2), ("match", 7, 4)]
    tokens += [("run", bytes(range(16))), ("match", 20, 5), ("literal", b"z"), ("end", 0)]
    stream = rnc.encode2(0, tokens)
    payload = bytearray(b"ab")
    for length, distance in ((2, 2), (3, 2), (7, 4)):
        rnc.extend(payload, distance, length)
    payload += bytes(range(16))
    rnc.extend(payload, 5, 20)
    return pack_stream(2, bytes(payload + b"z"), stream), bytes(payload + b"z")


def long_stream():
    """A method 2 stream of runs, matches and a literal, long enough to be cut."""
    tokens = []
    for n in range(8):
        tokens += [("run", bytes(range(n, n + 16))), ("match", 5, 7), ("literal", b"q"), ("match", 12, 300 if n else 9)]
    tokens.append(("end", 0))
    payload = bytearray()
    for kind, *fields in tokens:
        if kind == "match":
            fields[1] = min(fields[1], len(payload))
            rnc.extend(payload, fields[1], fields[0])
        elif kind != "end":
            payload += fields[0]
    at = 0
    for index, (kind, *fields) in enumerate(tokens):
        at += fields[0] if kind == "match" else len(fields[0]) if kind != "end" else 0
        if kind == "match" and fields[1] > at - fields[0]:
            tokens[index] = (kind, fields[0], at - fields[0])
    return pack_stream(2, bytes(payload), rnc.encode2(0, tokens))


def flip(data, at, mask=1):
    out = bytearray(data)
    out[at] ^= mask
    return bytes(out)


def make_directory(parts):
    head = tree.align8(8 + 4 * len(parts))
    offsets = [head]
    for part in parts:
        offsets.append(offsets[-1] + len(part))
    return tree.write_directory(offsets) + b"".join(parts)


def total(spans):
    return sum(s.end - s.start for s in spans)


class LedgerTest(unittest.TestCase):
    def test_credit_needs_the_same_bytes(self):
        ledger = Ledger(b"\1\2\3\4")
        ledger.credit(1, b"\2\3", "a", "k")
        self.assertEqual(ledger.spans, [Span(1, 3, "a", "k")])
        for start, again in ((1, b"\2\4"), (3, b"\4\0"), (0, b""), (-1, b"\4")):
            with self.assertRaises(BlobError):
                ledger.credit(start, again, "a", "k")
        self.assertEqual(len(ledger.spans), 1)

    def test_uncovered(self):
        self.assertEqual(uncovered([(2, 4), (3, 6), (9, 20)], 1, 12), [(1, 2), (6, 9)])
        self.assertEqual(uncovered([], 1, 3), [(1, 3)])

    def test_overlap_is_refused(self):
        check_disjoint([Span(0, 4, "a", "k"), Span(4, 6, "b", "k")], [(6, 8)])
        with self.assertRaises(BlobError):
            check_disjoint([Span(0, 4, "a", "k"), Span(3, 6, "b", "k")], [])
        with self.assertRaises(BlobError):
            check_disjoint([Span(0, 4, "a", "k")], [(3, 8)])

    def test_fill_that_no_decoder_reads_is_unread(self):
        ledger = Ledger(b"A" + bytes(3) + b"B" + b"\0\1\0" + b"C" + bytes(2) + b"\xff" * 2)
        skip_gaps(ledger, [(0, 1), (4, 5), (8, 9)])
        self.assertEqual(ledger.spans, [])
        self.assertEqual(
            [(s.start, s.end, s.kind) for s in ledger.unread],
            [(1, 4, "zero fill"), (5, 8, "no reader"), (9, 13, "zero and unwritten cartridge fill")],
        )

    def test_alignment_is_zeros_up_to_a_multiple_of_8_from_the_base(self):
        rom = b"ab" + b"XYZ" + bytes(5) + b"N"
        self.assertEqual(aligned(rom, 2, 2, b"XYZ"), b"XYZ" + bytes(5))
        self.assertEqual(aligned(flip(rom, 6), 2, 2, b"XYZ"), b"XYZ")


class RncTest(unittest.TestCase):
    def test_method_1(self):
        block = stream1()
        self.assertEqual(rnc.read(block + b"tail"), (b"abcabcabcabcX", block))

    def test_method_2(self):
        block, payload = stream2()
        self.assertEqual(rnc.read(b"??" + block, 2), (payload, block))

    def test_every_changed_byte_is_refused(self):
        for block in (stream1(), stream2()[0]):
            for at in range(len(block)):
                if at == 16:
                    continue  # the leeway byte is a free field: it is carried, not checked
                with self.subTest(method=block[3], at=at), self.assertRaises(BlobError):
                    self.assertNotEqual(rnc.read(flip(block, at))[1], block)

    def test_a_stream_with_spare_bits_set_does_not_write_back(self):
        block = stream1()
        stream = flip(block[18:], len(block) - 20, 0x80)  # the last word sits before the last run, the byte `X`
        with self.assertRaisesRegex(BlobError, "write back"):
            rnc.read(pack_stream(1, b"abcabcabcabcX", stream))

    def test_a_cut_stream_is_refused(self):
        with self.assertRaises(BlobError):
            rnc.read(stream1()[:-1])

    def test_a_cut_stream_writes_back_what_survives(self):
        block = long_stream()
        self.assertEqual(rnc.read(block)[1], block)
        for end in range(18 + rnc.CUT_MINIMUM, len(block)):
            with self.subTest(end=end):
                self.assertEqual(rnc.read_cut(block[:end]), block[:end])

    def test_what_is_no_cut_stream_is_refused(self):
        block = long_stream()
        short = block[: 18 + rnc.CUT_MINIMUM - 1]
        other = block[:3] + bytes([1]) + block[4:-1]
        reach = stream2()[0][:18] + bytes([0b00111101, 0, 0xFF]) + bytes(80)  # a match before anything was unpacked
        for data in (block, short, other, reach, b"XNC" + block[3:-1]):
            with self.assertRaises(BlobError):
                rnc.read_cut(data)


class TreeTest(unittest.TestCase):
    def test_walk_credits_what_it_reads(self):
        rows = struct.pack(">2I", 4, 3) + b"AAAABBBBCCCC" + bytes(4)
        odd = b"\xff\xfe\xfd\xfc" * 2
        slack = stream1() + b"\1"
        root = make_directory([rows, odd, b"TWO WORDS".ljust(16, b"\0"), slack, struct.pack(">2I", 0, 0)])
        ledger = Ledger(b"head" + root)
        tree.walk(ledger, 4, 4 + len(root), "r", "k")
        kinds = {s.name: s.kind for s in ledger.spans}
        self.assertEqual(kinds, {"r": "directory", "r/2": "text", "r/3": "k", "r/4": "k"})
        self.assertEqual({s.name: s.end - s.start for s in ledger.unread}, {"r/0": len(rows), "r/1": 8, "r/3.slack": 1})
        self.assertEqual(total(ledger.spans + ledger.unread), len(root))

    def test_a_stream_counts_with_its_alignment_zeros(self):
        block = stream1()
        data = block.ljust(tree.align8(len(block)), b"\0")
        for extra in (bytes(8), b""):
            ledger = Ledger(data + extra)
            tree.walk(ledger, 0, len(data + extra), "r", "k")
            self.assertEqual(total(ledger.spans), len(block) if extra else len(data))
            self.assertEqual(total(ledger.unread), len(data + extra) - total(ledger.spans))

    def test_a_broken_stream_stops_the_walk(self):
        block = flip(stream1(), 20)
        with self.assertRaises(BlobError):
            tree.walk(Ledger(block), 0, len(block), "r", "k")

    def test_no_directory(self):
        good = make_directory([b"12345678", b"12345678"])
        self.assertEqual(tree.directory(good), [16, 24, 32])
        for bad in (good[:-1], flip(good, 7), flip(good, 11, 0x20), good[:4], struct.pack(">I", 1 << 30) + good[4:]):
            self.assertIsNone(tree.directory(bad))

    def test_no_table(self):
        for stride, count, rest in ((4, 1, b"AAAA\0\0\0\1"), (0, 3, b""), (1 << 20, 0, b"")):
            self.assertIsNone(tree.table(struct.pack(">2I", stride, count) + rest))


def make_table(stride, rows):
    data = struct.pack(">2I", stride, len(rows)) + b"".join(rows)
    return data.ljust(tree.align8(len(data)), b"\0")


class TableTest(unittest.TestCase):
    ENTRY = struct.pack(">4i8x32s2f3I", 0, 1, 601, 8, b"Map01".ljust(32, b"\0"), 1.0, 2.2, 0, 0, 0xFF00)
    CASES = (
        ("audio.cues.0/0", 4, struct.pack(">i", 256)),
        ("audio.cues.0/2/3/1", 24, struct.pack(">2h2bH3h2b3h2x", 3, 0, 80, 100, 4, 0, -1, 0, 2, -2, -386, 0, 0)),
        ("audio.cues.0/3", 12, struct.pack(">3H2h2x", 0xC000, 0x3E99, 0x3F73, 2, 0)),
        ("audio.cues.0/4", 12, struct.pack(">3H2h2x", 0xC3C1, 0xC461, 0xC4E1, 60, 0)),
        ("audio.cues.0/5", 12, struct.pack(">3H2h2x", 0x4280, 0x4294, 0x4294, 256, 0)),
        ("audio.music.ids", 4, struct.pack(">i", 50)),
        ("model/7/0/1", 4, struct.pack(">i", 2000)),
        ("cinema/0", 76, ENTRY),
        ("cinema/1/0/0/0", 12, struct.pack(">3f", 1.5, -2.0, 3.0)),
        ("cinema/1/0/0/1", 4, struct.pack(">f", 0.5)),
        ("cinema/1/3", 8, struct.pack(">2f", 75.0, 0.25)),
    )

    def walk(self, name, data):
        ledger = Ledger(data)
        tree.walk(ledger, 0, len(data), name, "k")
        return [(s.start, s.end) for s in ledger.spans], [(s.start, s.end) for s in ledger.unread]

    def test_rows_count_with_their_zero_gaps(self):
        for name, stride, row in self.CASES:
            data = make_table(stride, [row, row])
            with self.subTest(name):
                self.assertEqual(len(row), stride)
                self.assertEqual(self.walk(name, data), ([(0, len(data))], []))

    def test_bytes_that_are_no_field_stay_unread(self):
        voice = self.CASES[1][2]
        for name, stride, row, unread in (
            ("audio.cues.0/2/0/1", 24, voice[:22] + b"B\0", (30, 32)),
            ("audio.cues.0/3", 12, self.CASES[2][2][:10] + b"\2\0", (18, 20)),
            ("cinema/0", 76, self.ENTRY[:16] + b"\1" + self.ENTRY[17:], (24, 32)),
            ("cinema/0", 76, self.ENTRY[:40] + b"junk" + self.ENTRY[44:], (38, 64)),
        ):
            data = make_table(stride, [row])
            with self.subTest(name, unread=unread):
                spans, left = self.walk(name, data)
                self.assertEqual(left, [unread])
                self.assertEqual(spans, [x for x in ((0, unread[0]), (unread[1], len(data))) if x[0] < x[1]])

    def test_a_table_needs_its_name_and_its_stride(self):
        for name, stride, row in (("other", 4, bytes(4)), ("audio.cues.0/0", 8, bytes(8)), ("cinema/0", 4, bytes(4))):
            data = make_table(stride, [b"\1" + row[1:]])
            with self.subTest(name, stride=stride):
                self.assertEqual(self.walk(name, data), ([], [(0, len(data))]))

    def test_the_hold_flags_of_a_clip_are_a_record(self):
        data = struct.pack(">2i", 0, 1)
        self.assertEqual(self.walk("cinema/1/0/0/4", data), ([(0, 8)], []))


class RecordTest(unittest.TestCase):
    CASES = (
        ("model/3/0/0", struct.pack(">6f4B2H", -1.5, 0, 2, 3, 4, 5.25, 255, 255, 1, 0, 54, 0x3F00)),
        ("level/0/0", struct.pack(">f13B3b", 25.6, *range(13), -80, 57, -68)),
        ("level/36/12/0", struct.pack(">4f2i", 1, 2, 3, 4, 5, 6)),
        ("audio.cues.0/2/244/0", bytes([89, 100])),
        ("audio.music.16", struct.pack(">iH", 60, 0x4020)),
    )

    def walk(self, name, data):
        ledger = Ledger(data)
        tree.walk(ledger, 0, len(data), name, "k")
        return [(s.start, s.end) for s in ledger.spans], [(s.start, s.end) for s in ledger.unread]

    def test_a_record_counts_with_its_alignment_zeros(self):
        for name, body in self.CASES:
            data = body.ljust(tree.align8(len(body)), b"\0")
            with self.subTest(name):
                self.assertEqual(self.walk(name, data), ([(0, len(data))], []))

    def test_unset_bytes_after_a_record_stay_unread(self):
        for name, body in (("audio.cues.0/2/0/0", bytes([89, 100])), ("audio.music.0", struct.pack(">iH", 60, 1))):
            data = body + bytes([0x42]) + bytes(7 - len(body))
            with self.subTest(name):
                self.assertEqual(self.walk(name, data), ([(0, len(body))], [(len(body), 8)]))

    def test_a_record_needs_its_name_and_its_size(self):
        body = self.CASES[2][1]
        self.assertIsNone(records.find("level/36/13/0", len(body)))
        self.assertIsNone(records.find("level/36/12/0", len(body) + 8))
        self.assertEqual(self.walk("other", body), ([], [(0, len(body))]))


def make_control():
    """One bank file with one instrument, one sound and one looped wave of two frames."""
    p = audio.POINTER_BASE
    pcm = audio.decode_samples(SAMPLE, BOOK)[0][2]
    out = struct.pack(">3I", 1, p + 16, 0).ljust(16, b"\0")
    out += struct.pack(">2HI", 0x4231, 1, p + 32).ljust(16, b"\0")
    out += struct.pack(">H2B3I", 1, 0, 0, 22050, 0, p + 48)  # 32: the bank
    out += struct.pack(">12B2hI", *range(12), 0, 1, p + 72).ljust(24, b"\0")  # 48: the instrument
    out += struct.pack(">3I4B", p + 88, p + 104, p + 112, 64, 127, 0, 0)  # 72: the sound
    out += struct.pack(">3i2BH", 0, 1, 2, 127, 127, 0) + struct.pack(">6BH", 0, 127, 0, 127, 60, 0, 0)
    out += struct.pack(">2i2BH2I", 0, len(SAMPLE), 0, 1, 0, p + 136, p + 184).ljust(24, b"\0")  # 112: the wave
    out += struct.pack(">3I16h", 1, 32, 0, *pcm).ljust(48, b"\0")  # 136: the loop
    return out + struct.pack(">2i32h", 2, 2, *BOOK[0], *BOOK[1])


SAMPLE = bytes([0xC1, 0x7F, 0x7F, 0x12, 0x34, 0x89, 0xAB, 0xCD, 0xEF, 0x20, 1, 2, 3, 4, 5, 6, 7, 8])


class AudioTest(unittest.TestCase):
    def test_samples_round_trip_through_pcm(self):
        frames = audio.decode_samples(SAMPLE, BOOK)
        self.assertTrue(frames[0][3], "the first frame should clip")
        self.assertEqual(audio.encode_samples(frames, BOOK), SAMPLE)
        frames[1][2][3] += 4
        self.assertNotEqual(audio.encode_samples(frames, BOOK), SAMPLE)

    def test_a_frame_outside_the_book_is_refused(self):
        for head in (0x02, 0xD0):
            with self.assertRaises(BlobError):
                audio.decode_samples(bytes([head]) + bytes(8), BOOK)

    def test_control_writes_back(self):
        data = make_control()
        control = audio.read_control(data)
        self.assertEqual(control.write(), data)
        (wave,) = control.waves.values()
        self.assertEqual((wave.start, wave.size, wave.book), (0, 18, BOOK))
        self.assertEqual(audio.Samples().read(SAMPLE, wave, "s"), SAMPLE)

    def test_a_wrong_loop_state_is_refused(self):
        data = make_control()
        (wave,) = audio.read_control(flip(data, 136 + 12)).waves.values()
        with self.assertRaisesRegex(BlobError, "loop state"):
            audio.Samples().read(SAMPLE, wave, "s")

    def test_control_refuses_stray_bytes_and_pointers(self):
        data = make_control()
        self.assertNotEqual(audio.read_control(flip(data, 71)).write(), flip(data, 71))
        for at in (16, 32 + 3, 32 + 13, 112 + 8):
            with self.subTest(at=at), self.assertRaises(BlobError):
                audio.read_control(flip(data, at))

    def test_sequence_writes_back(self):
        first = bytes([0, 0x90, 60, 100, 0x81, 0x00, 5, 62, 100, 7, 0, 0xFF, 0x2F])
        second = bytes([0, 0xB0, 7, 0x7F, 0xFE, 0, 10, 3, 1, 0xFF, 0x51, 1, 0xFE, 0xFE, 3, 0, 0xFF, 0x2F])
        # The copy reads `62, 100, 7` of the first track, which is a delta and two data bytes here.
        starts = [68, 68 + len(first)] + [0] * 14
        data = struct.pack(">17I", *starts, 480) + first + second + b"\0"
        self.assertEqual(audio.read_sequence(data), data)
        cases = {
            "first start": (3, 1), "second start": (7, 1), "status": (69, 0x80), "copy distance": (87, 0x40),
            "end event": (len(data) - 2, 1), "alignment": (len(data) - 1, 1),
        }  # fmt: skip
        for name, (at, mask) in cases.items():
            with self.subTest(name), self.assertRaises(BlobError):
                audio.read_sequence(flip(data, at, mask))


def make_archive():
    """One 4 bit image, one font of one style, two languages and one page of two nodes."""
    pixel = bytes([0x01] * 16) + struct.pack(">2H", 0xF801, 0x07C1) + bytes(4)
    glyphs = [(0, 0, 8, 1, 5)] + [(0, 8, 0, 0, 0)] * 95
    root = archive.NODES[2].pack(0, 0, 76, 1, 2, 255, 8, *range(6), 1.0, 1.0, 0, *range(11))
    child = archive.NODES[1].pack(0, 0, 0, 2, 1, 128, 8, *range(6), 2.0, 0.5, 1)
    parts = [
        struct.pack(">2I6H2I", 0, 0, 4, 9, 2, 2, 0, 0, 0, 16),
        struct.pack(">2I6H3I", 0, 0, 2, 8, 8, 1, 0, 0, 0, 0, 8),
        struct.pack(">I", 8),
        b"".join(archive.GLYPH.pack(*g) for g in glyphs),
        struct.pack(">4I", 0, 1, 3, 2),
        b"ab\0c\0\0",
        struct.pack(">3I", 0, 120, 0),
        root + child,
        pixel,
        b"\x01" * 8 + struct.pack(">2H", 1, 0xFFFF),
    ]
    words, at = [], 84
    for part in parts:
        words += [at, len(part)]
        at += len(part)
    return struct.pack(">21I", *words, 0xFFFFFFFF) + b"".join(parts), words


class ArchiveTest(unittest.TestCase):
    def test_every_byte_is_read(self):
        data, _words = make_archive()
        ledger = Ledger(b"##" + data)
        self.assertEqual(archive.walk_archive(ledger, 2), len(data) + 2)
        check_disjoint(ledger.spans, [])
        self.assertEqual(total(ledger.spans), len(data))

    def test_bad_records_are_refused(self):
        data, words = make_archive()
        starts = [words[2 * i] for i in (0, 1, 3, 4, 6, 7, 8)]
        image_at, font_at, glyph_at, language_at, page_at, node_at, pixel_at = starts
        cases = {
            "node padding": node_at + 17,
            "section": 4, "image depth": image_at + 9, "font style": font_at + 15, "glyph": glyph_at + 5,
            "language": language_at + 11, "count": language_at + 15, "page": page_at + 7, "node type": node_at + 15,
            "node link": node_at + 11, "pixel": pixel_at,
        }  # fmt: skip
        for name, at in cases.items():
            with self.subTest(name), self.assertRaises(BlobError):
                archive.walk_archive(Ledger(flip(data, at, 0x02)), 0)


def linked(value, tag, layout, *fields):
    return sndebug.write_record((value, tag, list(fields)), True)


class DebugTest(unittest.TestCase):
    def setUp(self):
        self.linked = [linked(i, 0x94, "HHIs", 8, 4, 4, f"m{i}") for i in range(48)]
        self.linked += [linked(9, 0x86, "I", 7), linked(0, 0x96, "HHIdss", 9, 0x38, 8, [2, 4], "Tag", "field")]
        self.linked += [linked(4, 0x8C, "HIHIiIss", 29, 32, 31, 0, -4, 12, "a.c", "main")]
        self.objects = [sndebug.write_record((0, 0x52, [1, i, 16, 11, 0, f"E{i}"]), False) for i in range(50)]

    def spans(self, data):
        ledger = Ledger(data)
        sndebug.walk_debug(ledger, 0, len(data))
        return [(s.start, s.end) for s in ledger.spans], ledger

    def test_both_dialects(self):
        first, second = b"".join(self.linked), b"".join(self.objects)
        data = b"\xee" * 7 + first + b"\xee" * 3 + second + b"\xee"
        middle = 7 + len(first) + 3
        self.assertEqual(self.spans(data)[0], [(7, 7 + len(first)), (middle, middle + len(second))])

    def test_an_object_file_starts_at_its_magic(self):
        body = sndebug.write_record((0, 0x2E, [7]), False) + b"".join(self.objects)
        self.assertEqual(self.spans(b"\xee" * 5 + b"LNK\2" + body)[0], [(5, 9), (9, 9 + len(body))])

    def test_a_run_that_fills_the_range_needs_no_anchor(self):
        patch = sndebug.write_record((0, 0x0A, [1, 4, (0x02, 6)]), False)
        data = patch * 60 + sndebug.write_record((0, 0x0E, [3, "name"]), False)
        self.assertEqual(self.spans(data)[0], [])
        for image_bytes, spans in ((data, [(0, len(data))]), (data + b"\xee", []), (b"\xee" + data, [])):
            ledger = Ledger(image_bytes)
            sndebug.walk_fragment(ledger, 0, len(image_bytes))
            self.assertEqual([(s.start, s.end) for s in ledger.spans], spans)

    def test_a_short_run_earns_nothing(self):
        self.assertEqual(self.spans(b"".join(self.linked[:40]))[0], [])

    def test_a_run_ends_at_its_last_named_record(self):
        data = b"".join(self.linked)
        for after in (linked(1, 0x80, ""), linked(1, 0x01, "s", "")):
            self.assertEqual(self.spans(data + after + b"\xee" * 9)[0], [(0, len(data))])

    def test_object_code_is_not_credited(self):
        code = sndebug.write_record((0, 0x02, [b"\x03\xe0\x00\x08"]), False)
        patch = sndebug.write_record((0, 0x0A, [1, 4, (0x2C, (0x00, 5), (0x02, 6))]), False)
        data = b"".join(self.objects[:30]) + patch + code + b"".join(self.objects[30:])
        spans, ledger = self.spans(data)
        at = data.index(b"\x03\xe0\x00\x08")
        self.assertEqual(spans, [(0, at), (at + 4, len(data))])
        self.assertEqual([(s.start, s.end) for s in ledger.unread], [(at, at + 4)])

    def test_a_string_section_is_read(self):
        text = b"\0\0C:/a.c\0\0Screen != NULL\0"
        section = sndebug.write_record((0, 0x02, [text]), False)
        data = b"".join(self.objects[:30]) + section + b"".join(self.objects[30:])
        spans, ledger = self.spans(data)
        self.assertEqual(total(ledger.spans), len(data))
        self.assertEqual([s.end - s.start for s in ledger.spans if s.kind == "debug-text"], [len(text)])
        for other in (b"\x27\xbd\xff\xe0", b"abc", b"a\0"):
            self.assertIsNone(sndebug.write_strings(other))

    def test_nameless_records_count_when_the_end_of_the_file_follows(self):
        run = b"".join(self.objects)
        nameless = sndebug.write_record((0, 0x50, [2, 7, 9]), False) * 2
        self.assertEqual(self.spans(run + nameless + b"\0" + b"\xee")[1].spans[-1].end, len(run + nameless) + 1)
        self.assertEqual(total(self.spans(run + nameless + b"\xee")[1].spans), len(run))

    def test_bad_records_are_refused(self):
        good = linked(1, 0x94, "HHIs", 8, 4, 4, "ok")
        sndebug.read_record(good, 0, len(good), True)
        for bad in (good[:-1], flip(good, 4, 8), flip(good, 5, 0x40), flip(good, 12), flip(good, len(good) - 1, 0x80)):
            with self.assertRaises(BlobError):
                sndebug.read_record(bad, 0, len(bad), True)


def spans_of(ledger):
    return sorted((s.start, s.end) for s in ledger.spans)


class StaleTest(unittest.TestCase):
    def test_an_old_menu_archive_counts_its_directory_and_whole_image_records(self):
        menu, words = make_archive()
        image_at = words[0]
        cut = menu[: image_at + archive.IMAGE.size + 5]
        ledger = Ledger(bytes(8) + cut + menu[:90])
        stale.walk_archives(ledger, 0, len(ledger.rom))
        second = 8 + len(cut)
        self.assertEqual(spans_of(ledger), [(8, 92), (92, 120), (second, second + 84)])
        for bad in (flip(menu[:120], 0), flip(menu[:120], 83, 2), flip(menu[:120], 7)):
            ledger = Ledger(bad)
            stale.walk_archives(ledger, 0, len(bad))
            self.assertEqual(ledger.spans, [])

    def test_an_old_model_resource_reads_as_a_live_one(self):
        info = struct.pack(">6f4B2H", 1, 2, 3, 4, 5, 6, 1, 2, 3, 0, 4, 5)
        kinds = struct.pack(">3I", 4, 1, 50) + bytes(4)
        stream = stream1().ljust(tree.align8(len(stream1())), b"\0")
        model = make_directory([make_directory([info, kinds]), stream, bytes(8), bytes(8)])
        ledger = Ledger(b"\xee" * 3 + model + b"\xee")
        stale.walk_models(ledger, 0, len(ledger.rom))
        self.assertEqual(total(ledger.spans), len(model))
        check_disjoint(ledger.spans, [])
        short = Ledger(model[:-4])  # the last child was written over
        stale.walk_models(short, 0, len(short.rom))
        self.assertEqual(total(short.spans), len(model) - 8)

    def test_an_old_directory_head_needs_a_child_that_reads(self):
        stream = stream1()
        root = make_directory([make_directory([stream]), b"12345678"])
        rom = root[:-8]
        ledger = Ledger(rom)
        at = rom.index(stream)
        ledger.credit(at, stream, "s", "stream")
        stale.walk_directories(ledger, 0, len(rom))
        self.assertEqual(total(ledger.spans), len(stream) + 16 + 16)
        alone = Ledger(rom)
        stale.walk_directories(alone, 0, len(rom))
        self.assertEqual(alone.spans, [])

    def make_object(self, first, size):
        """A sample file of two waves and an object file whose code records hold it from `first` for `size` bytes."""
        pcm = audio.decode_samples(SAMPLE, BOOK)
        frames = audio.encode_samples(pcm * 1500, BOOK)
        one, two = frames[:9000], frames[9000:27000]
        bank = one + two
        waves = [audio.Wave(0, len(one), BOOK, None), audio.Wave(len(one), len(two), BOOK, None)]
        body = bank[first : first + size]
        lead = 100
        out = body[:lead]
        for at in range(lead, len(body), objectfile.CHUNK):
            out += objectfile.HEAD + body[at : at + objectfile.CHUNK]
        return bank, out, waves

    def test_an_object_file_of_samples_counts_its_heads_and_whole_frames(self):
        bank, body, waves = self.make_object(4, 20000)
        rom = bank + body
        ledger = Ledger(rom)
        stale.walk_sample_object(ledger, len(bank), len(rom), (0, len(bank)), waves, audio.Samples())
        check_disjoint(ledger.spans, [])
        # 5 bytes of the first frame and 6 of the last are cut off.
        self.assertEqual(total(ledger.spans), len(body) - 11)

    def test_an_object_file_of_other_bytes_counts_nothing(self):
        bank, body, waves = self.make_object(0, 20000)
        rom = bank + flip(body, 50)
        ledger = Ledger(rom)
        stale.walk_sample_object(ledger, len(bank), len(rom), (0, len(bank)), waves, audio.Samples())
        self.assertEqual(ledger.spans, [])


def make_function(call, data, constant=1):
    """A function that calls `call`, loads the word at `data` through a high and a low half and ends."""
    return struct.pack(
        ">9I",
        0x27BDFFE8,  # addiu sp, sp, -24
        0xAFBF0010,  # sw ra, 16(sp)
        0x3C040000 | data + 0x8000 >> 16,  # lui a0, %hi(data)
        0x0C000000 | call >> 2 & 0x3FFFFFF,  # jal call
        0x8C840000 | data & 0xFFFF,  # lw a0, %lo(data)(a0)
        0x24020000 | constant,  # addiu v0, zero, constant
        0x8FBF0010,  # lw ra, 16(sp)
        0x03E00008,  # jr ra
        0x27BD0018,  # addiu sp, sp, 24
    )


class RelinkTest(unittest.TestCase):
    LIVE = make_function(0x200400, 0x800C9000) + make_function(0x200400, 0x800CA000, 2)
    SIZE = len(LIVE) // 2

    def walk(self, old, live=LIVE):
        rom = live + old
        ledger = Ledger(rom)
        functions = [(at, at + self.SIZE) for at in range(0, len(live), self.SIZE)]
        relink.walk_link(ledger, len(live), len(rom), [relink.Link(rom, functions)])
        return [((s.start - len(live)) // self.SIZE, (s.end - len(live)) / self.SIZE) for s in ledger.spans]

    def moved(self, step=0):
        """Four functions of one link, each `step` bytes past the addresses of the first link."""
        base = 0x800B8000 + step
        return b"".join(make_function(0x210800 + step, base + 0x1000 * (n % 2), 1 + n % 2) for n in range(4))

    def test_moved_functions_are_written_back(self):
        self.assertEqual(self.walk(self.moved()), [(n, n + 1) for n in range(4)])

    def test_fewer_functions_than_a_link_has_stay_unread(self):
        self.assertEqual(self.walk(self.moved()[: 3 * self.SIZE]), [])

    def test_an_address_that_disagrees_with_the_link_stays_unread(self):
        old = self.moved() + make_function(0x210800, 0x800B8004)
        self.assertEqual(self.walk(old), [(n, n + 1) for n in range(4)])

    def test_two_links_in_one_range_have_a_table_each(self):
        self.assertEqual(sorted(self.walk(self.moved() + self.moved(8))), [(n, n + 1) for n in range(8)])

    def test_pages_of_many_links_have_a_table_each(self):
        """Every address has as many votes as there are pages, so only the runs give a table."""
        old = b"\xff" * self.SIZE + (b"\xff" * self.SIZE).join(self.moved(8 * n) for n in range(5))
        self.assertEqual(len(self.walk(old)), 20)

    def test_a_page_whose_shared_functions_went_to_its_neighbor_is_read(self):
        """Two pages of two links agree on three functions. Alone, the two others of the second page show no link."""
        live = b"".join(make_function(0x200400, 0x800C9000 + 0x1000 * n, n + 1) for n in range(5))
        first, second = (
            b"".join(
                make_function(0x210800, 0x800B8000 + 0x1000 * n + (step if n > 2 else 0), n + 1) for n in range(5)
            )
            for step in (0, 8)
        )
        link = relink.Link(live, [(n, n + self.SIZE) for n in range(0, len(live), self.SIZE)])
        rom = first.rjust(relink.PAGE, b"\xff") + second
        ledger = Ledger(rom)
        relink.walk_link(ledger, 0, len(rom), [link])
        self.assertEqual(total(ledger.spans), 2 * len(live))
        few = Ledger(rom[: -2 * self.SIZE])
        relink.walk_link(few, 0, len(few.rom), [link])
        self.assertEqual(total(few.spans), len(live) + 3 * self.SIZE)

    def test_another_instruction_stays_unread(self):
        good = make_function(0x210800, 0x800B8000)
        for word in range(self.SIZE // 4):
            if word not in (2, 3, 4):  # the words that hold an address
                spans = self.walk(self.moved() + flip(good, 4 * word + 3, 4))
                self.assertEqual(spans, [(n, n + 1) for n in range(4)], word)

    def test_a_cut_function_stays_unread(self):
        self.assertEqual(self.walk(self.moved() + self.moved()[: self.SIZE - 4]), [(n, n + 1) for n in range(4)])

    def cut_link(self):
        """Three live functions and a long one, and where the long one starts."""
        long = make_function(0x200400, 0x800C9000, 3)[:-12] + b"".join(
            struct.pack(">I", 0x24420000 | n) for n in range(1, 20)
        ) + make_function(0x200400, 0x800CA000)[8:]  # fmt: skip
        live = self.LIVE + make_function(0x200400, 0x800C9000, 4) + long
        at = 3 * self.SIZE
        return relink.Link(live, [(n, n + self.SIZE) for n in range(0, at, self.SIZE)] + [(at, len(live))]), live, at

    def cut_old(self, live):
        """The bytes of the live functions in a link that put the code and the data elsewhere."""
        return live.replace(struct.pack(">I", 0x0C080100), struct.pack(">I", 0x0C084200)).replace(
            struct.pack(">I", 0x3C04800D), struct.pack(">I", 0x3C04800C)
        )

    def test_what_is_left_of_a_function_cut_at_its_end_is_written_back(self):
        link, live, at = self.cut_link()
        old = self.cut_old(live)
        for words, extra in ((relink.CUT, 4 * relink.CUT), (relink.CUT - 1, 0)):
            ledger = Ledger(self.cut_old(live[:at]) + old[: at + 4 * words])
            relink.walk_link(ledger, 0, len(ledger.rom), [link])
            self.assertEqual(total(ledger.spans), 2 * at + extra)

    def test_what_is_left_of_a_function_cut_at_its_start_is_written_back(self):
        link, live, at = self.cut_link()
        old = self.cut_old(live)
        self.assertNotEqual(old, live)
        ledger = Ledger(old[at + 28 :] + old[:at])
        relink.walk_link(ledger, 0, len(ledger.rom), [link])
        self.assertEqual(total(ledger.spans), len(ledger.rom))

    def test_a_function_cut_between_two_pages_is_written_back(self):
        """A page ends inside the long function, and the next one starts inside it or with a function."""
        link, live, at = self.cut_link()
        old = self.cut_old(live)
        end = at + 4 * relink.CUT
        for following in (old[at + 28 :] + old[:at], old[:at]):
            for shift, extra in ((0, 4 * relink.CUT), (4, 0)):
                rom = b"\xff" * (relink.PAGE - end + shift) + old[:end] + following
                ledger = Ledger(rom)
                relink.walk_link(ledger, 0, len(rom), [link])
                tail = len(following) - at if not shift else 0
                self.assertEqual(total(ledger.spans), 2 * at + extra + tail)

    def test_a_cut_function_with_an_unknown_address_stays_unread(self):
        link, live, at = self.cut_link()
        old = self.cut_old(live)
        tail = old[at + 28 :].replace(struct.pack(">I", 0x8C84A000), struct.pack(">I", 0x8C84A004))
        ledger = Ledger(tail + old + b"\xff" * 4 + old)
        relink.walk_link(ledger, 0, len(ledger.rom), [link])
        self.assertNotIn(0, [s.start for s in ledger.spans])

    def test_look_alikes_are_told_apart_by_the_link_order(self):
        """Two live functions differ in their addresses only, and each has a neighbor of its own."""
        shared = [make_function(0x200400, 0x800C9000 + 0x100 * n) for n in range(2)]
        others = [make_function(0x200400, 0x800CA000, n) for n in range(2, 6)]
        live = b"".join([others[0], shared[0], others[1], others[2], shared[1], others[3]])
        link = relink.Link(live, [(n, n + self.SIZE) for n in range(0, len(live), self.SIZE)])
        ledger = Ledger(self.cut_old(live))
        relink.walk_link(ledger, 0, len(live), [link])
        self.assertEqual(total(ledger.spans), len(live))
        apart = Ledger((b"\xff" * self.SIZE).join([self.cut_old(x) for x in (*others, *shared)]))
        relink.walk_link(apart, 0, len(apart.rom), [link])
        self.assertEqual(total(apart.spans), 4 * self.SIZE)

    def test_the_version_that_writes_back_the_most_is_taken(self):
        old = self.moved()
        second = (self.SIZE, 2 * self.SIZE)
        links = [relink.Link(self.LIVE, x) for x in ([second], [(0, self.SIZE), second])]
        ledger = Ledger(old)
        relink.walk_link(ledger, 0, len(old), links)
        self.assertEqual(total(ledger.spans), len(old))

    def test_a_short_function_counts_only_after_its_neighbor(self):
        short = struct.pack(">2I", 0x03E00008, 0x24020001)  # jr ra; addiu v0, zero, 1
        live = self.LIVE + short
        link = relink.Link(live, [(0, self.SIZE), (self.SIZE, len(self.LIVE)), (len(self.LIVE), len(live))])
        for old, extra in ((self.moved() + short, len(short)), (short + self.moved(), 0)):
            ledger = Ledger(old)
            relink.walk_link(ledger, 0, len(old), [link])
            self.assertEqual(total(ledger.spans), 4 * self.SIZE + extra)

    def test_bytes_already_read_are_left_alone(self):
        ledger = Ledger(self.moved() + self.moved())
        ledger.credit(0, ledger.rom[:4], "a", "k")
        link = relink.Link(self.LIVE, [(0, self.SIZE), (self.SIZE, 2 * self.SIZE)])
        relink.walk_link(ledger, 0, len(ledger.rom), [link])
        check_disjoint(ledger.spans, [])
        self.assertEqual(total(ledger.spans), 4 + 7 * self.SIZE)


class ObjectTest(unittest.TestCase):
    """Streams in an object file whose heads cut them."""

    STREAM = stream1()
    HEADS = (100, 100 + objectfile.STEP)

    def make(self):
        """A joined section with a stream over each head, and the image of its records."""
        body = bytearray(b"\xee" * (100 + objectfile.CHUNK + 60))
        for at in (90, 90 + objectfile.CHUNK):
            body[at : at + len(self.STREAM)] = self.STREAM
        rom = body[:100] + objectfile.HEAD + body[100 : 100 + objectfile.CHUNK] + objectfile.HEAD
        return bytes(rom + body[100 + objectfile.CHUNK :])

    def test_a_stream_that_a_head_cuts_is_read_from_the_joined_bytes(self):
        rom = self.make()
        ledger = Ledger(rom)
        image.walk_object(ledger, 0, len(rom))
        check_disjoint(ledger.spans, [])
        self.assertEqual(total(ledger.spans), 2 * (len(self.STREAM) + len(objectfile.HEAD)))
        alone = Ledger(rom)
        image.walk_streams(alone, 0, len(rom))
        self.assertEqual(alone.spans, [])

    def test_a_damaged_stream_and_its_head_earn_nothing(self):
        rom = self.make()
        for at in (90, 90 + objectfile.STEP):
            rom = flip(rom, at + 25)
        ledger = Ledger(rom)
        image.walk_object(ledger, 0, len(rom))
        self.assertEqual(ledger.spans, [])

    def test_one_head_shows_no_object_file(self):
        self.assertIsNone(objectfile.find(self.make()[: self.HEADS[1] + 2], 0, self.HEADS[1] + 2))


def words_of(*values):
    return struct.pack(f">{len(values)}I", *values)


class MovedTest(unittest.TestCase):
    CONSTANTS = (0x3F800000, 7, 0x40490FDB, 0, 9, 0x42C80000, 11, 12)

    def walk(self, live, old):
        ledger = Ledger(old)
        moved.walk_data(ledger, 0, len(old), moved.Segments([("v", live)]))
        return spans_of(ledger)

    def test_live_data_at_another_place_is_written_back(self):
        live = words_of(1, 2, 3, *self.CONSTANTS, 4)
        old = words_of(0xFFFFFFFF, *self.CONSTANTS, 0xFFFFFFFF)
        self.assertEqual(self.walk(live, old), [(4, 36)])

    def test_a_short_run_or_one_of_few_values_earns_nothing(self):
        self.assertEqual(self.walk(words_of(*self.CONSTANTS), words_of(*self.CONSTANTS[:7])), [])
        self.assertEqual(self.walk(words_of(*[1, 2, 3] * 5), words_of(*[1, 2, 3] * 5)), [])

    def test_addresses_that_moved_together_are_written_back(self):
        live = [0x80210000 + 8 * n * n for n in range(8)]
        old = [x - 0x1230 for x in live]
        self.assertEqual(self.walk(words_of(*live), words_of(*old)), [(0, 32)])

    def test_an_address_that_nothing_confirms_stays_unread(self):
        live = words_of(*self.CONSTANTS, 0x80210000, *self.CONSTANTS[::-1])
        old = words_of(*self.CONSTANTS, 0x00442F6C, *self.CONSTANTS[::-1])
        self.assertEqual(self.walk(live, old), [(0, 32), (36, 68)])
        self.assertEqual(self.walk(live * 2, old * 2), [(0, 136)])  # two places give the pair

    def test_a_place_that_disagrees_with_the_table_stays_unread(self):
        live = words_of(*self.CONSTANTS, 0x80210000)
        old = words_of(*self.CONSTANTS, 0x00442F6C)
        other = words_of(*self.CONSTANTS, 0x00442F70)
        self.assertEqual(self.walk(live * 3, old * 2 + other), [(0, 104)])


class LiveDataTest(unittest.TestCase):
    """The live data of a version, where the recorded main data segment runs past it."""

    BASE = 0x800C0000
    END = 0x40

    def version(self, name, end):
        rows = [(command.MAIN_DATA, 0, end, False), ("menu", 0x48, 0x4C, False)]
        return {
            "name": name,
            "segment": [{"name": n, "rom": a, "end": b, "vram": self.BASE, "code": c} for n, a, b, c in rows],
        }

    def setUp(self):
        live_end = dict.fromkeys(("a", "b"), self.END)
        patch = unittest.mock.patch.object(command, "LIVE_END", live_end)
        patch.start()
        self.addCleanup(patch.stop)
        body = words_of(*MovedTest.CONSTANTS, 21, 22, 23, 24)
        self.rom = body + words_of(*[self.BASE + 0x10] * 4) + b"leftovermenu"

    def test_live_data_ends_at_its_last_names(self):
        found = command.data_segments(self.rom, self.version("a", 0x48), [])
        self.assertEqual(found, [("a", self.rom[: self.END]), ("a", b"menu")])

    def test_an_end_that_names_no_strings_is_refused(self):
        rom = self.rom[:0x34] + words_of(self.BASE + self.END) + self.rom[0x38:]
        with self.assertRaises(BlobError):
            command.data_segments(rom, self.version("a", 0x48), [])

    def test_a_table_between_functions_counts_without_the_fill_before_it(self):
        size = 0x40 + command.TABLE
        rom = bytes(range(1, 256)) * 3
        version = {"name": "a", "segment": [{"name": "code", "rom": 0, "end": size + 0x44, "vram": self.BASE}]}
        found = command.data_segments(rom, version, [(0, 0x38), (size, size + 0x20)])
        self.assertEqual(found, [("a", rom[0x40:size])])
        self.assertEqual(command.data_segments(rom, version, [(0, 0x44), (size, size + 0x20)]), [])


class PoolTest(unittest.TestCase):
    BASE = 0x80150000

    def make(self, count=80):
        """A section of numbered strings with accents, the table of their addresses and a string that none names."""
        body, table = bytearray(), []
        for n in range(count):
            table.append(self.BASE + len(body))
            body += pool.write_string(f"\xe9tat secret {n * n}")
        body += pool.write_string("alone here")
        return bytes(body), table

    def walk(self, rom):
        ledger = Ledger(rom)
        pool.walk_pool(ledger, 0, len(rom))
        check_disjoint(ledger.spans, [])
        return ledger

    def test_strings_and_their_table_are_written_back(self):
        body, table = self.make()
        rom = body + words_of(*table[:40], 0, 0, *table[40:])
        self.assertEqual(total(self.walk(rom).spans), len(rom))

    def test_short_strings_count_only_where_they_fill_the_room_between_verified_parts(self):
        body, table = self.make()
        short = b"".join(map(pool.write_string, ("buf1", "a <= 15", "src")))
        for room, counted in ((short, True), (pool.write_string("It$"), False), (b"\x80\1\2\3" + short, False)):
            rom = body + room + words_of(*table)
            self.assertEqual(total(self.walk(rom).spans), len(rom) if counted else len(rom) - len(room))

    def test_an_address_off_a_string_stays_unread(self):
        body, table = self.make()
        rom = body + words_of(*table, table[5] + 4)
        self.assertEqual(total(self.walk(rom).spans), len(rom) - 4)

    def test_a_short_string_that_no_address_names_stays_unread(self):
        body, table = self.make()
        rom = body + words_of(0x3F333333, 0, *table)
        self.assertEqual(total(self.walk(rom).spans), len(rom) - 8)

    def test_garbage_before_a_file_name_stays_unread(self):
        body, table = self.make()
        rom = body + b"ECT_" + pool.write_string("C:/src/heap.cpp") + words_of(*table)
        self.assertEqual(total(self.walk(rom).spans), len(rom) - 4)

    def test_a_string_with_bytes_in_its_padding_stays_unread(self):
        body, table = self.make()
        at = body.index(b"\0\0") + 1
        rom = body[:at] + b"x" + body[at + 1 :] + words_of(*table)
        self.assertLess(total(self.walk(rom).spans), len(rom) - 8)

    def test_few_addresses_show_no_section(self):
        body, table = self.make(pool.MINIMUM - 1)
        self.assertEqual(self.walk(body + words_of(*table)).spans, [])


def make_image():
    """A whole image: a header, one code segment, a leftover stream, the archive and the four banks."""
    menu, _words = make_archive()
    menu += bytes(-len(menu) % 8)
    control = make_control()
    sequence = struct.pack(">17I", 68, *[0] * 15, 480) + bytes([0, 0xFF, 0x2F, 0])
    music = make_directory([struct.pack(">3I", 4, 1, 50) + bytes(4), make_directory([b"\0" * 7 + b"\1", sequence])])
    cues = make_directory([make_directory([struct.pack(">2I", 0, 0)]), music])
    resources = make_directory([stream1().ljust(48, b"\0")] + [struct.pack(">2I", 0, 0)] * 23)
    body = bytearray(b"H" * 0x1000 + b"C" * 0x100 + bytes(4) + stream1() + b"??")
    body = body.ljust(image.ARCHIVE, b"\0")
    body += menu
    # The archive has its own alignment, so its end is the end of the last section.
    del body[image.ARCHIVE + struct.unpack_from(">20I", menu)[18] + struct.unpack_from(">20I", menu)[19] :]
    words, at = [], len(body) + 32
    for part in (control, SAMPLE, cues, resources):
        words += [at, at + len(part)]
        at += len(part)
    body += struct.pack(">8I", *words) + control + SAMPLE + cues + resources
    return bytes(body) + bytes(32) + b"\xff" * 64


class ImageTest(unittest.TestCase):
    OWNED = [(0, 0x1000), (0x1000, 0x1100)]

    def test_every_byte_is_verified_or_unread(self):
        rom = make_image()
        ledger = image.decode(rom, self.OWNED, [], moved.Segments([]), audio.Samples())
        self.assertEqual(total(ledger.spans) + total(ledger.unread), len(rom) - 0x1100)
        self.assertIn(Span(0x1104, 0x1104 + len(stream1()), "stream.1104", "stream"), ledger.spans)
        reasons = {s.name: s.end - s.start for s in ledger.unread}
        self.assertEqual(reasons.pop("audio.music.0.unset"), 2)
        self.assertEqual(reasons.pop(f"gap.{len(rom) - 96:x}"), 96)  # the zeros and 0xFF after the last bank

    def test_a_damaged_leftover_stream_earns_nothing(self):
        rom = flip(make_image(), 0x1104 + 20)
        names = [s.name for s in image.decode(rom, self.OWNED, [], moved.Segments([]), audio.Samples()).spans]
        self.assertNotIn("stream.1104", names)

    def test_a_stream_counts_as_cut_only_up_to_the_end_of_its_room(self):
        block = long_stream()[:-20]
        ledger = Ledger(b"\xee" * 4 + block)
        image.walk_cut_stream(ledger, 0, len(ledger.rom))
        self.assertEqual(ledger.spans, [Span(4, len(ledger.rom), "stream.cut.4", "cut-stream")])
        taken = Ledger(ledger.rom)
        taken.skip(len(ledger.rom) - 1, len(ledger.rom), "other", "read by another")
        image.walk_cut_stream(taken, 0, len(taken.rom))
        self.assertEqual(taken.spans, [])

    def test_a_damaged_bank_stops_the_run(self):
        rom = make_image()
        at = rom.index(SAMPLE)
        with self.assertRaises(BlobError):
            image.decode(flip(rom, at, 0x0F), self.OWNED, [], moved.Segments([]), audio.Samples())


class CommandTest(unittest.TestCase):
    def run_in(self, rom, digest, argv=(), function=0x80000400):
        """The exit code, the spans written and the messages of a run on a project of one version."""
        with tempfile.TemporaryDirectory() as folder:
            if rom is not None:
                Path(folder, "dump.z64").write_bytes(rom)
            Path(folder, "cakeunbake.toml").write_text(
                f'[project]\nbuild = "build"\n[[version]]\nname = "v"\ndump = "dump.z64"\nhash = "{digest}"\n'
                '[[version.segment]]\nname = "code"\nrom = 0x1000\nend = 0x1100\nvram = 0x80000400\n'
            )
            symbols = Path(folder, "versions", "v", "symbols.tsv")
            symbols.parent.mkdir(parents=True)
            symbols.write_text(f"name\taddress\tsize\tkind\tunit\nmain\t{function:#x}\t32\tfunc\ta.c\n")
            out = Path(folder, "build", "v", "blobs-decoded.json")
            out.parent.mkdir(parents=True)
            out.write_text("[[0, 1]]")
            before = os.getcwd()
            messages = io.StringIO()
            os.chdir(folder)
            try:
                with contextlib.redirect_stdout(messages), contextlib.redirect_stderr(messages):
                    code = command.main(list(argv))
            finally:
                os.chdir(before)
            return code, json.loads(out.read_text()) if out.exists() else None, messages.getvalue()

    def test_spans_are_written_for_the_report(self):
        rom = make_image()
        code, rows, messages = self.run_in(rom, hashlib.sha1(rom).hexdigest())
        self.assertEqual(code, 0, messages)
        self.assertTrue(all(set(r) == {"start", "end", "name", "kind", "exact"} and r["name"] and r["kind"] for r in rows))
        self.assertTrue(all(r["exact"] is True for r in rows))
        self.assertEqual(rows, sorted(rows, key=lambda r: r["start"]))

    def test_a_wrong_dump_leaves_no_spans(self):
        rom = make_image()
        code, rows, messages = self.run_in(flip(rom, 0), hashlib.sha1(rom).hexdigest())
        self.assertEqual((code, rows), (1, None))
        self.assertIn("not the one of record", messages)

    def test_a_function_outside_the_segments_is_refused(self):
        rom = make_image()
        code, rows, messages = self.run_in(rom, hashlib.sha1(rom).hexdigest(), function=0x800004F0)
        self.assertEqual((code, rows), (1, None))
        self.assertIn("main lies in 0 segments", messages)

    def test_an_unknown_version_is_refused(self):
        self.assertEqual(self.run_in(b"", "", ["w"])[0], 1)

    def test_a_missing_dump_removes_previous_spans(self):
        code, rows, messages = self.run_in(None, "")
        self.assertEqual((code, rows), (1, None))
        self.assertIn("dump.z64", messages)


if __name__ == "__main__":
    unittest.main()
