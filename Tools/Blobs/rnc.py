"""Rob Northen compressed streams, methods 1 and 2: decode to tokens, check both CRCs, write the tokens back.

The header is 18 bytes, big endian: `RNC`, the method, the unpacked size, the packed size, the CRC16 of the unpacked
bytes, the CRC16 of the packed bytes, a leeway byte and the chunk count.

Method 1 takes bits from 16 bit little endian words, low bit first. A chunk is three prefix code tables (run lengths,
distances, match lengths), a 16 bit pair count and the pairs: a byte run, then a match. The last pair has no match.
Method 2 takes bits from single bytes, high bit first. Each token is a literal, a run or a match, and an end token
closes a chunk. Both methods read a word or a byte only when a bit of it is needed, so byte runs sit between them.
Two bits open the stream.

A method 2 stream that was cut off has no CRC to check. The tokens that survive are read, with the token the cut
fell in, and written back.
"""

from __future__ import annotations

import struct
from typing import Any

from .spans import BlobError, need

HEADER = struct.Struct(">3sBIIHHBB")
LIMIT = 16 << 20
CUT_MINIMUM = 64  # fewer surviving bytes than this do not show a stream
Chunk = tuple[list[list[int]], list[tuple[bytes, int, int]]]


def _crc_table() -> list[int]:
    out = []
    for value in range(256):
        for _ in range(8):
            value = value >> 1 ^ (0xA001 if value & 1 else 0)
        out.append(value)
    return out


CRC = _crc_table()


def crc16(data: bytes | bytearray) -> int:
    crc = 0
    for byte in data:
        crc = crc >> 8 ^ CRC[(crc ^ byte) & 0xFF]
    return crc


def codes(lengths: list[int]) -> dict[int, tuple[int, int]]:
    """Each symbol's code of a canonical prefix code, as (width, code with the first bit lowest)."""
    out, code = {}, 0
    for width in range(1, 16):
        for symbol, size in enumerate(lengths):
            if size == width:
                need(code < 1 << width, "rnc: the code lengths oversubscribe the table")
                out[symbol] = (width, int(f"{code:0{width}b}"[::-1], 2))
                code += 1
        code <<= 1
    return out


def lookup(lengths: list[int]) -> tuple[int, dict[int, tuple[int, int]]]:
    """The widest code and a table from each window of that many bits to (width, symbol)."""
    widest = max(lengths, default=0)
    table = {}
    for symbol, (width, code) in codes(lengths).items():
        for high in range(1 << (widest - width)):
            table[high << width | code] = (width, symbol)
    return widest, table


class Reader1:
    def __init__(self, data: bytes) -> None:
        self.data, self.at, self.window, self.count = data, 0, 0, 0

    def _word(self) -> int:
        need(self.at < len(self.data), "rnc: the stream ends inside a token")
        return int.from_bytes(self.data[self.at : self.at + 2], "little")

    def bits(self, width: int) -> int:
        while self.count < width:
            self.window |= self._word() << self.count
            self.at += 2
            self.count += 16
        value = self.window & ((1 << width) - 1)
        self.window >>= width
        self.count -= width
        return value

    def number(self, table: tuple[int, dict[int, tuple[int, int]]]) -> int:
        """A code symbol, then for a symbol of 2 or more its low bits."""
        widest, entries = table
        window = self.window
        if self.count < widest:
            window |= int.from_bytes(self.data[self.at : self.at + 2], "little") << self.count
        entry = entries.get(window & ((1 << widest) - 1))
        need(entry, "rnc: no code matches the bits")
        assert entry is not None
        self.bits(entry[0])
        symbol = entry[1]
        return symbol if symbol < 2 else 1 << (symbol - 1) | self.bits(symbol - 1)

    def run(self, size: int) -> bytes:
        if not size:
            return b""  # the last word may be cut to one byte, so the position may be one past the end
        need(self.at + size <= len(self.data), "rnc: the stream ends inside a run")
        self.at += size
        return self.data[self.at - size : self.at]


class Writer1:
    def __init__(self) -> None:
        self.out, self.slot, self.free = bytearray(), 0, 0

    def bits(self, value: int, width: int) -> None:
        while width:
            if not self.free:
                self.slot, self.free = len(self.out), 16
                self.out += b"\0\0"
            take = min(width, self.free)
            word = (value & ((1 << take) - 1)) << (16 - self.free)
            self.out[self.slot] |= word & 0xFF
            self.out[self.slot + 1] |= word >> 8
            self.free -= take
            value >>= take
            width -= take

    def number(self, table: dict[int, tuple[int, int]], value: int) -> None:
        symbol = value.bit_length()
        need(symbol in table, "rnc: a value has no code")
        width, code = table[symbol]
        self.bits(code, width)
        if symbol > 1:
            self.bits(value & ((1 << (symbol - 1)) - 1), symbol - 1)


def extend(out: bytearray, distance: int, length: int) -> None:
    need(1 <= distance <= len(out), f"rnc: a match reaches {distance} bytes back of {len(out)}")
    start = len(out) - distance
    if distance >= length:
        out += out[start : start + length]
    else:
        out += (out[start:] * (length // distance + 1))[:length]


def decode1(data: bytes, size: int) -> tuple[int, list[Chunk], bytes]:
    reader = Reader1(data)
    lead = reader.bits(2)
    out, chunks = bytearray(), []
    while len(out) < size:
        lengths = [[reader.bits(4) for _ in range(reader.bits(5))] for _ in range(3)]
        runs, distances, matches = (lookup(x) for x in lengths)
        pairs = []
        count = reader.bits(16)
        need(count, "rnc: a chunk holds no pair")
        for left in range(count - 1, -1, -1):
            raw = reader.run(reader.number(runs))
            out += raw
            distance = length = 0
            if left:
                distance = reader.number(distances) + 1
                length = reader.number(matches) + 2
                extend(out, distance, length)
            pairs.append((raw, distance, length))
        need(len(out) <= size, "rnc: a chunk writes past the unpacked size")
        chunks.append((lengths, pairs))
    return lead, chunks, bytes(out)


def encode1(lead: int, chunks: list[Chunk]) -> bytes:
    writer = Writer1()
    writer.bits(lead, 2)
    for lengths, pairs in chunks:
        for table in lengths:
            writer.bits(len(table), 5)
            for width in table:
                writer.bits(width, 4)
        runs, distances, matches = (codes(x) for x in lengths)
        writer.bits(len(pairs), 16)
        for raw, distance, length in pairs:
            writer.number(runs, len(raw))
            writer.out += raw
            if length:
                writer.number(distances, distance - 1)
                writer.number(matches, length - 2)
    return bytes(writer.out)


# The high part of a method 2 distance, as the bits that spell it.
HIGH = {"0": 0, "110": 1, "1000": 2, "1001": 3}
HIGH |= {f"1{h}1{b}1": 4 | h << 1 | b for h in (0, 1) for b in (0, 1)}
HIGH |= {f"1{h}1{b}0{c}": (4 | h << 1 | b) << 1 | c for h in (0, 1) for b in (0, 1) for c in (0, 1)}
# The opening bits of a method 2 token: a literal, a match length, a run or a long match.
OPEN = {"0": "literal", "110": 2, "1110": 3, "1000": 4, "1010": 5, "10010": 6, "10011": 7, "10110": 8,
        "10111": "run", "1111": "long"}  # fmt: skip
HIGH_BITS = {value: bits for bits, value in HIGH.items()}
OPEN_BITS = {value: bits for bits, value in OPEN.items()}


class Cut(BlobError):
    """The stream ends inside a token."""


class Reader2:
    def __init__(self, data: bytes) -> None:
        self.data, self.at, self.window, self.count = data, 0, 0, 0
        self.log: list[int | bytes] = []  # each bit and each run of bytes, in the order they were read

    def _take(self, size: int) -> bytes:
        if self.at + size > len(self.data):
            self.log.append(self.data[self.at :])
            self.at = len(self.data)
            raise Cut("rnc: the stream ends inside a token")
        self.at += size
        return self.data[self.at - size : self.at]

    def run(self, size: int) -> bytes:
        raw = self._take(size)
        self.log.append(raw)
        return raw

    def bit(self) -> int:
        if not self.count:
            self.window, self.count = self._take(1)[0], 8
        self.count -= 1
        value = self.window >> self.count & 1
        self.log.append(value)
        return value

    def code(self, table: dict[str, Any]) -> Any:
        bits = ""
        while bits not in table:
            need(len(bits) < 8, "rnc: no code matches the bits")
            bits += str(self.bit())
        return table[bits]


class Writer2:
    def __init__(self) -> None:
        self.out, self.slot, self.free = bytearray(), 0, 0

    def bits(self, bits: str) -> None:
        for bit in bits:
            if not self.free:
                self.slot, self.free = len(self.out), 8
                self.out += b"\0"
            self.free -= 1
            self.out[self.slot] |= int(bit) << self.free


def read_token(reader: Reader2, out: bytearray) -> tuple[Any, ...]:
    """The next token of a method 2 stream, with what it unpacks added to `out`."""
    kind = reader.code(OPEN)
    if kind == "literal" or kind == "run":
        count = 1 if kind == "literal" else 12 + 4 * int("".join(str(reader.bit()) for _ in range(4)), 2)
        raw = reader.run(count)
        out += raw
        return kind, raw
    length = kind if kind != "long" else reader.run(1)[0] + 8
    if kind == "long" and length == 8:
        return "end", reader.bit()
    high = 0 if length == 2 else reader.code(HIGH)
    distance = (high << 8 | reader.run(1)[0]) + 1
    extend(out, distance, length)
    return "match", length, distance


def decode2(data: bytes, size: int, cut: bool = False) -> tuple[int, list[tuple[Any, ...]], bytes]:
    """The lead bits, tokens and payload. With `cut` the data may end inside a token, and what was read of that token
    becomes the last one."""
    reader = Reader2(data)
    lead = reader.bit() << 1 | reader.bit()
    out: bytearray = bytearray()
    tokens: list[tuple[Any, ...]] = []
    while True:
        mark = len(reader.log)
        try:
            token = read_token(reader, out)
        except Cut:
            if not cut:
                raise
            while reader.count:  # the bits of the last byte that the cut token did not reach
                reader.bit()
            tokens.append(("cut", reader.log[mark:]))
            break
        tokens.append(token)
        need(len(out) <= size, "rnc: a token writes past the unpacked size")
        if token == ("end", 0):
            break
    return lead, tokens, bytes(out)


def encode2(lead: int, tokens: list[tuple[Any, ...]]) -> bytes:
    writer = Writer2()
    writer.bits(f"{lead:02b}")
    for kind, *fields in tokens:
        if kind == "literal" or kind == "run":
            writer.bits(OPEN_BITS[kind])
            if kind == "run":
                writer.bits(f"{(len(fields[0]) - 12) // 4:04b}")
            writer.out += fields[0]
        elif kind == "cut":
            for item in fields[0]:
                if isinstance(item, bytes):
                    writer.out += item
                else:
                    writer.bits(str(item))
        elif kind == "end":
            writer.bits(OPEN_BITS["long"])
            writer.out.append(0)
            writer.bits(str(fields[0]))
        else:
            length, distance = fields
            writer.bits(OPEN_BITS["long" if length > 8 else length])
            if length > 8:
                writer.out.append(length - 8)
            if length > 2:
                writer.bits(HIGH_BITS[distance - 1 >> 8])
            writer.out.append(distance - 1 & 0xFF)
    return bytes(writer.out)


def read(data: bytes, start: int = 0) -> tuple[bytes, bytes]:
    """The unpacked payload of the stream at `start`, and the whole stream written back from its tokens."""
    need(start + HEADER.size <= len(data), "rnc: no room for a header")
    magic, method, size, packed, unpacked_crc, packed_crc, leeway, chunks = HEADER.unpack_from(data, start)
    need(magic == b"RNC" and method in (1, 2), "rnc: no stream header")
    stream = data[start + HEADER.size : start + HEADER.size + packed]
    need(0 < size <= LIMIT and len(stream) == packed, "rnc: the sizes do not fit the bytes")
    need(crc16(stream) == packed_crc, "rnc: the packed CRC differs")
    if method == 1:
        lead, parts, payload = decode1(stream, size)
        again, count = encode1(lead, parts), len(parts)
    else:
        lead, tokens, payload = decode2(stream, size)
        again, count = encode2(lead, tokens), sum(t[0] == "end" for t in tokens)
    if len(again) == packed + 1 and not again[-1]:
        again = again[:-1]  # the packer drops the empty high byte of its last word
    need(len(payload) == size and crc16(payload) == unpacked_crc, "rnc: the unpacked size or CRC differs")
    need(count == chunks, f"rnc: {count} chunks where the header says {chunks}")
    need(again == stream, "rnc: the tokens do not write back to the stream")
    return payload, HEADER.pack(magic, method, size, packed, crc16(payload), crc16(again), leeway, count) + again


def read_cut(data: bytes) -> bytes:
    """The method 2 stream that starts `data` and runs past its end, written back from the tokens that survive. The two
    CRCs cover bytes that are gone, so they are written back as the header gives them."""
    need(len(data) >= HEADER.size + CUT_MINIMUM, "rnc: too little of a cut stream survives")
    magic, method, size, packed, unpacked_crc, packed_crc, leeway, chunks = HEADER.unpack_from(data)
    need(magic == b"RNC" and method == 2, "rnc: no method 2 stream header")
    stream = data[HEADER.size :]
    need(0 < size <= LIMIT and len(stream) < packed, "rnc: the stream is not cut")
    lead, tokens, _payload = decode2(stream, size, cut=True)
    need(sum(t[0] == "end" for t in tokens) < chunks, "rnc: a cut stream has every chunk")
    again = encode2(lead, tokens)
    need(again == stream, "rnc: the tokens do not write back to the cut stream")
    return HEADER.pack(magic, method, size, packed, unpacked_crc, packed_crc, leeway, chunks) + again
