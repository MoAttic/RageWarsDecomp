"""The code of an earlier link, left between the segments, read as the live functions at other addresses.

An earlier build holds most functions of the game as they are now. Only the addresses in them differ, because the linker
placed the code and data elsewhere. A function is read here as a live function and its relocation sites. A site is a
jump target, or the high half of an address in `lui` with the low half in the instruction that uses the register. Each
site gives a pair: the live address and the old one.

One link gives one symbol one address, so the pairs of all functions in a range make one table. The functions with a
single live candidate vote for it. A function counts only when the live function, written with the addresses of the
table, is the bytes in the image. One that differs in an instruction or disagrees with the table stays unread.
"""

from __future__ import annotations

import struct
from collections import Counter, defaultdict
from dataclasses import dataclass

from .spans import Ledger, uncovered

KEY_WORDS = 6  # the opening words that find a candidate, and the shortest function that is read
JUMPS = (2, 3)
LUI, ADDIU, SPECIAL = 15, 9, 0
ADDU = 33
LOW_USERS = frozenset([ADDIU, *range(32, 40), *range(40, 47), 49, 53, 55, 57, 61, 63])
WRITES_RT = frozenset([*range(8, 15), *range(24, 28), *range(32, 40), 55])

Words = tuple[int, ...]


@dataclass(frozen=True)
class Site:
    """One address in a function: the word of its high half and of its low half, or the same word twice for a jump."""

    high: int
    low: int
    address: int


@dataclass(frozen=True)
class Routine:
    start: int  # the offset in the image
    words: Words
    sites: tuple[Site, ...]


def read_words(rom: bytes, start: int, end: int) -> Words:
    return struct.unpack(f">{(end - start) // 4}I", rom[start:end])


def shape(word: int) -> int:
    """The word without the bits that a relocation can set."""
    op = word >> 26
    if op in JUMPS:
        return op << 26
    return word & 0xFFFF0000 if op == LUI or op in LOW_USERS else word


def find_sites(words: Words) -> tuple[Site, ...]:
    """The relocation sites in order. A register holds a high half from its `lui` until another write to it, and an
    index added to it keeps it."""
    held: dict[int, int] = {}
    out = []
    for at, word in enumerate(words):
        op, rs, rt = word >> 26, word >> 21 & 31, word >> 16 & 31
        if op in JUMPS:
            out.append(Site(at, at, (word & 0x3FFFFFF) << 2))
        elif op == LUI:
            held[rt] = at
        elif op == SPECIAL:
            source = held.get(rs, held.get(rt)) if word & 63 == ADDU else None
            held.pop(word >> 11 & 31, None)
            if source is not None:
                held[word >> 11 & 31] = source
        else:
            if op in LOW_USERS and rs in held:
                low = word & 0xFFFF
                out.append(Site(held[rs], at, ((words[held[rs]] & 0xFFFF) << 16) + low - (low >> 15 << 16)))
            if op in WRITES_RT:
                held.pop(rt, None)
    return tuple(out)


def write_routine(live: Routine, table: dict[int, int]) -> bytes | None:
    """The live function with each address replaced by the one of the table, or None when the table lacks one."""
    words = list(live.words)
    for site in live.sites:
        old = table.get(site.address)
        if old is None:
            return None
        if site.high == site.low:
            words[site.low] = words[site.low] & 0xFC000000 | old >> 2 & 0x3FFFFFF
        else:
            words[site.high] = words[site.high] & 0xFFFF0000 | old + 0x8000 >> 16 & 0xFFFF
            words[site.low] = words[site.low] & 0xFFFF0000 | old & 0xFFFF
    return struct.pack(f">{len(words)}I", *words)


def pairs(live: Routine, words: Words) -> list[tuple[int, int]] | None:
    """The live and the old address of each site, or None when the words are not this function."""
    moved = {at for s in live.sites for at in (s.high, s.low)}
    for at, (a, b) in enumerate(zip(live.words, words, strict=True)):
        if a != b and (at not in moved or shape(a) != shape(b)):
            return None
    old = find_sites(words)
    if [(s.high, s.low) for s in old] != [(s.high, s.low) for s in live.sites]:
        return None
    return [(a.address, b.address) for a, b in zip(live.sites, old, strict=True)]


class Link:
    """The live functions, found by the shape of their opening words."""

    def __init__(self, rom: bytes, functions: list[tuple[int, int]]) -> None:
        self.rom = rom
        self.routines: dict[Words, list[Routine]] = defaultdict(list)
        for start, end in functions:
            words = read_words(rom, start, end)
            if len(words) >= KEY_WORDS:
                key = tuple(shape(w) for w in words[:KEY_WORDS])
                self.routines[key].append(Routine(start, words, find_sites(words)))

    def candidates(self, start: int, end: int) -> dict[int, list[tuple[Routine, list[tuple[int, int]]]]]:
        """The live functions that each offset of [start, end) may hold, with their address pairs."""
        start += -start % 4
        words = read_words(self.rom, start, end - (end - start) % 4)
        shapes = [shape(w) for w in words]
        out = {}
        for at in range(len(words) - KEY_WORDS + 1):
            found = []
            for live in self.routines.get(tuple(shapes[at : at + KEY_WORDS]), ()):
                body = words[at : at + len(live.words)]
                addresses = pairs(live, body) if len(body) == len(live.words) else None
                if addresses is not None:
                    found.append((live, addresses))
            if found:
                out[start + 4 * at] = found
        return out


def settle(found: dict[int, list[tuple[Routine, list[tuple[int, int]]]]]) -> dict[int, int]:
    """The old address of each live one: the pair most functions with a single candidate give, then what the functions
    with several candidates add where exactly one of them agrees with it."""
    votes: dict[int, Counter[int]] = defaultdict(Counter)
    for options in found.values():
        if len(options) == 1:
            for live, old in set(options[0][1]):
                votes[live][old] += 1
    table = {live: count.most_common(1)[0][0] for live, count in votes.items()}
    for options in found.values():
        if len(options) > 1:
            fits = [a for _live, a in options if all(table.get(x, y) == y for x, y in a)]
            if len(fits) == 1:
                table.update(fits[0])
    return table


def walk_link(ledger: Ledger, low: int, high: int, link: Link) -> None:
    """Credit each function of an earlier link in [low, high) that the table of the link writes back."""
    taken = [(s.start, s.end) for s in ledger.spans + ledger.unread]
    found = {}
    for start, end in uncovered(taken, low, high):
        found.update(link.candidates(start, end))
    table = settle(found)
    fill = low
    for at, options in sorted(found.items()):
        if at < fill:
            continue
        for live, _pairs in options:
            again = write_routine(live, table)
            if again is not None and ledger.rom[at : at + len(again)] == again:
                ledger.credit(at, again, f"stale.code.{at:x}", "stale-code")
                fill = at + len(again)
                break
