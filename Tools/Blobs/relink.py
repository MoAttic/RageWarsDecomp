"""The code of an earlier link, left between the segments, read as the live functions at other addresses.

An earlier build holds most functions of the game as they are now. Only the addresses in them differ, because the linker
placed the code and data elsewhere. A function is read here as a live function and its relocation sites. A site is a
jump target, or the high half of an address in `lui` with the low half in the instruction that uses the register. Each
site gives a pair: the live address and the old one.

One link gives one symbol one address, so the pairs of its functions make one table. The functions with a single
candidate vote for it. Live functions can share a shape, and then the one that is next to its neighbor in the link order
is taken. A function counts only when the live function, written with the addresses of the table, is the bytes in the
image. One that differs in an instruction or disagrees with the table stays unread.

A later build can write over the end or the start of a function. The part that survives is read in the same way when it
has `CUT` words or more and the cut lies at an end of a range that nothing else read, or between two pages.

A range can hold parts of several links, and an old link can be closer to another version of the game. So each version
is tried, the one whose table writes back the most bytes is taken, and the rest of the range is read again, until no
table writes back `MINIMUM` functions. Pages of many links outvote each other, so then each unbroken run of functions
gets a table of its own. A function too short to be found by its words counts where it follows, in the
image as in the link order of that version, one that was written back.

Neighboring pages can come from links that put some functions at the same addresses. The table of one page then reads
those functions of the other page too, and leaves too few there to show its link. So at the end each page gets a table
from all of its functions, also the ones already read, and what that table writes back in the unread rest counts.
"""

from __future__ import annotations

import struct
from bisect import bisect_right
from collections import Counter, defaultdict
from collections.abc import Iterator
from dataclasses import dataclass
from itertools import accumulate

from .spans import Ledger, uncovered

KEY_WORDS = 6  # the opening words that find a candidate, and the shortest function they find
CUT = 16  # the fewest words of a function that was written over in part
PAGE = 0x1000  # old builds survive in pieces of whole pages
MINIMUM = 4  # fewer functions than this do not show a link
ALIGNMENT = 16  # the most bytes between two functions of a run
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
    order: int = 0  # the place in the link order


@dataclass(frozen=True)
class Part:
    """The words from `first` up to `last` of a live function: all of them, or what a later build left."""

    live: Routine
    first: int
    last: int

    @property
    def size(self) -> int:
        return 4 * (self.last - self.first)

    @property
    def whole(self) -> bool:
        return self.last - self.first == len(self.live.words)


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


def write_part(part: Part, table: dict[int, int]) -> bytes | None:
    """The part with each address in it replaced by the one of the table, or None when the table lacks one."""
    words = list(part.live.words)
    for site in part.live.sites:
        if not (part.first <= site.high < part.last or part.first <= site.low < part.last):
            continue
        old = table.get(site.address)
        if old is None:
            return None
        if site.high == site.low:
            words[site.low] = words[site.low] & 0xFC000000 | old >> 2 & 0x3FFFFFF
        else:
            words[site.high] = words[site.high] & 0xFFFF0000 | old + 0x8000 >> 16 & 0xFFFF
            words[site.low] = words[site.low] & 0xFFFF0000 | old & 0xFFFF
    return struct.pack(f">{part.last - part.first}I", *words[part.first : part.last])


def pairs(part: Part, words: Words) -> list[tuple[int, int]] | None:
    """The live and the old address of each site that is whole in the part, or None when the words are not the part."""
    moved = {at for s in part.live.sites for at in (s.high, s.low)}
    for at, (a, b) in enumerate(zip(part.live.words[part.first : part.last], words, strict=True), part.first):
        if a != b and (at not in moved or shape(a) != shape(b)):
            return None
    old = find_sites(words)
    sites = [s for s in part.live.sites if part.first <= s.high and s.low < part.last]
    if [(s.high + part.first, s.low + part.first) for s in old] != [(s.high, s.low) for s in sites]:
        return None
    return [(a.address, b.address) for a, b in zip(sites, old, strict=True)]


Pairs = list[tuple[int, int]]
Found = dict[int, list[tuple[Part, Pairs]]]  # by offset, each candidate and its address pairs
Written = dict[int, tuple[Part, bytes]]  # by offset, each function and the bytes written back


def pack_shapes(words: Words) -> bytes:
    return struct.pack(f">{len(words)}I", *map(shape, words))


class Link:
    """The live functions of one version, found by the shape of their opening words."""

    def __init__(self, rom: bytes, functions: list[tuple[int, int]]) -> None:
        self.by_shape: dict[Words, list[Routine]] = defaultdict(list)
        self.by_start: dict[int, Routine] = {}
        self.routines: list[Routine] = []
        for order, (start, end) in enumerate(sorted(functions)):
            words = read_words(rom, start, end)
            routine = self.by_start[start] = Routine(start, words, find_sites(words), order)
            self.routines.append(routine)
            if len(words) >= KEY_WORDS:
                self.by_shape[tuple(shape(w) for w in words[:KEY_WORDS])].append(routine)
        self.shapes = b"".join(pack_shapes(r.words) for r in self.routines)
        self.places = list(accumulate((4 * len(r.words) for r in self.routines), initial=0))

    def tails(self, words: Words) -> Iterator[Part]:
        """The parts of live functions, without their first words, that `words` can start with."""
        key = pack_shapes(words[:CUT])
        at = self.shapes.find(key) if len(words) >= CUT else -1
        while at >= 0:
            index = bisect_right(self.places, at) - 1
            live = self.routines[index]
            first = (at - self.places[index]) // 4
            last = min(len(live.words), first + len(words))
            if at % 4 == 0 and first and last - first >= CUT:
                yield Part(live, first, last)
            at = self.shapes.find(key, at + 1)

    def candidates(self, rom: bytes, start: int, end: int) -> Found:
        """The live functions that each offset of [start, end) may hold, with their address pairs. One can be cut at the
        end or before the next page, and at the start or after a page boundary when no function begins there."""
        start = min(end, start + -start % 4)
        words = read_words(rom, start, end - (end - start) % 4)
        shapes = [shape(w) for w in words]
        out: Found = {}
        for at in range(len(words) - KEY_WORDS + 1):
            place = start + 4 * at
            left = len(words) - at
            page = min(left, (PAGE - place % PAGE) // 4)
            lives = self.by_shape.get(tuple(shapes[at : at + KEY_WORDS]), ())
            tries = [[Part(live, 0, min(len(live.words), size)) for size in (left, page)] for live in lives]
            if not tries and (at == 0 or place % PAGE == 0):
                tries = [[part] for part in self.tails(words[at:])]
            for parts in tries:
                for part in parts:
                    fits = part.whole or part.last - part.first >= CUT
                    addresses = pairs(part, words[at : at + part.last - part.first]) if fits else None
                    if addresses is not None:
                        out.setdefault(place, []).append((part, addresses))
                        break
        return out


class Chosen:
    """The function taken at each offset, and the offsets that border it."""

    def __init__(self) -> None:
        self.starts: dict[int, Part] = {}
        self.ends: dict[int, Part] = {}

    def add(self, at: int, part: Part) -> None:
        self.starts[at] = self.ends[at + part.size] = part

    def borders(self, at: int, part: Part) -> bool:
        """Whether the function before or after the part at `at` is the one that is there in the link order too."""
        for pad in range(0, ALIGNMENT, 4):
            before, after = self.ends.get(at - pad), self.starts.get(at + part.size + pad)
            if before is not None and before.live.order + 1 == part.live.order:
                return True
            if after is not None and after.live.order - 1 == part.live.order:
                return True
        return False


def settle(found: Found) -> dict[int, int]:
    """The old address of each live one: the pair most functions with a single candidate give, then what the functions
    with several candidates add. One of those is taken where it alone borders its neighbor in the link order, and then
    where it alone agrees with the table."""
    votes: dict[int, Counter[int]] = defaultdict(Counter)
    for options in found.values():
        if len(options) == 1:
            for live, old in set(options[0][1]):
                votes[live][old] += 1
    table = {live: count.most_common(1)[0][0] for live, count in votes.items()}
    chosen = Chosen()
    for at, options in found.items():
        if len(options) == 1 and agrees(table, options[0][1]):
            chosen.add(at, options[0][0])
    open_at = [at for at, options in sorted(found.items()) if len(options) > 1]
    for near in (True, False):
        found_one = True
        while found_one:
            found_one = False
            for at in open_at + open_at[::-1]:
                fits = [x for x in found[at] if agrees(table, x[1]) and (not near or chosen.borders(at, x[0]))]
                if at not in chosen.starts and len(fits) == 1:
                    chosen.add(at, fits[0][0])
                    table.update(fits[0][1])
                    found_one = True
    return table


def agrees(table: dict[int, int], addresses: Pairs) -> bool:
    return all(table.get(live, old) == old for live, old in addresses)


def verify(rom: bytes, found: Found) -> tuple[dict[int, int], Written]:
    """The table of the candidates, and by offset each function that it writes back with its bytes."""
    table = settle(found)
    out: Written = {}
    fill = 0
    for at, options in sorted(found.items()):
        for part, _pairs in options if at >= fill else ():
            again = write_part(part, table)
            if again is not None and rom[at : at + len(again)] == again:
                out[at] = part, again
                fill = at + len(again)
                break
    return table, out


def add_followers(rom: bytes, link: Link, table: dict[int, int], done: Written, gaps: list[tuple[int, int]]) -> None:
    """Add to `done` each function shorter than the opening words that follows a written back one in both orders."""
    ends = {at + part.size: part.live.start + 4 * part.last for at, (part, _again) in done.items()}
    while ends:
        at, start = ends.popitem()
        live = link.by_start.get(start)
        if live is None or len(live.words) >= KEY_WORDS or at in done:
            continue
        part = Part(live, 0, len(live.words))
        again = write_part(part, table)
        inside = again is not None and any(a <= at and at + len(again) <= b for a, b in gaps)
        if again is not None and inside and rom[at : at + len(again)] == again:
            done[at] = part, again
            ends[at + len(again)] = start + len(again)


def split_runs(found: Found) -> list[Found]:
    """The candidates of each unbroken run of functions."""
    runs: list[Found] = []
    end = -ALIGNMENT
    for at, options in sorted(found.items()):
        if at >= end + ALIGNMENT:
            runs.append({})
        runs[-1][at] = options
        end = max(end, at + max(part.size for part, _pairs in options))
    return runs


def split_pages(found: Found) -> dict[int, Found]:
    """The candidates that start in each page, by the page."""
    pages: dict[int, Found] = defaultdict(dict)
    for at, options in found.items():
        pages[at // PAGE][at] = options
    return pages


def best(rom: bytes, tries: list[tuple[Link, Found]]) -> tuple[Link, dict[int, int], Written] | None:
    """The link whose table writes back the most bytes, with that table and its functions, or None."""
    results = [(link, *verify(rom, found)) for link, found in tries if len(found) >= MINIMUM]
    results = [x for x in results if len(x[2]) >= MINIMUM]
    return max(results, key=lambda x: sum(part.size for part, _again in x[2].values()), default=None)


def walk_pages(ledger: Ledger, gaps: list[tuple[int, int]], links: list[Link], founds: list[Found]) -> None:
    """Credit what the table of each page writes back in the `gaps`. All candidates of the page vote for its table."""
    by_link = [split_pages(found) for found in founds]
    for page in sorted({a // PAGE for a, _b in gaps} | {(b - 1) // PAGE for _a, b in gaps}):
        result = best(ledger.rom, [(link, pages.get(page, {})) for link, pages in zip(links, by_link, strict=True)])
        for at, (_part, again) in sorted(result[2].items()) if result else ():
            if any(a <= at and at + len(again) <= b for a, b in gaps):
                ledger.credit(at, again, f"stale.code.{at:x}", "stale-code")


def walk_link(ledger: Ledger, low: int, high: int, links: list[Link]) -> None:
    """Credit each function of the earlier links in [low, high) that the table of its link writes back."""
    rom = ledger.rom
    gaps = uncovered([(s.start, s.end) for s in ledger.spans + ledger.unread], low, high)
    founds = [{at: x for a, b in gaps for at, x in link.candidates(rom, a, b).items()} for link in links]
    every = founds
    while True:
        tries = list(zip(links, founds, strict=True))
        result = best(rom, tries) or best(rom, [(link, run) for link, found in tries for run in split_runs(found)])
        if result is None:
            walk_pages(ledger, gaps, links, every)
            return
        link, table, done = result
        add_followers(rom, link, table, done, gaps)
        for at, (_part, again) in sorted(done.items()):
            ledger.credit(at, again, f"stale.code.{at:x}", "stale-code")
        taken = [(at, at + part.size) for at, (part, _again) in done.items()]
        gaps = uncovered(taken + uncovered(gaps, low, high), low, high)
        founds = [keep_inside(found, gaps) for found in founds]


def keep_inside(found: Found, gaps: list[tuple[int, int]]) -> Found:
    """The candidates that lie whole in one of the sorted `gaps`."""
    starts = [a for a, _b in gaps]
    out: Found = {}
    for at, options in found.items():
        index = bisect_right(starts, at) - 1
        fits = [x for x in options if index >= 0 and at + x[0].size <= gaps[index][1]]
        if fits:
            out[at] = fits
    return out
