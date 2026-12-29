"""The data of an earlier link, left between the segments, read as the live data at other addresses.

Most tables, constants and strings of an earlier build are the live ones of some version. The caller gives
only live data, because two leftovers that agree show nothing. A run of words is read here
as a run of live data words, and each live word that is an address may differ. A live word and the old one in its place
give a pair, and one earlier link gives one live address one old address, so the pairs make a table for each version.

A pair counts when two places give it, or when `AGREE` addresses moved by the same distance. The run is written back as
the live words with the addresses of the table. Only the words that then equal the image count, and only in runs that
hold `RUN` bytes and `DISTINCT` different words. A word that disagrees stays unread.

The live data that a version has past the end of its recorded segment is read in the same way from the other versions.
"""

from __future__ import annotations

import struct
from collections import Counter, defaultdict
from collections.abc import Iterator
from dataclasses import dataclass
from itertools import pairwise

from .spans import Ledger, uncovered

WINDOW = 4  # the words that find a candidate
RUN = 32  # the fewest bytes a run may write back
DISTINCT = 4  # the fewest different words in a run
AGREE = 4  # the addresses that have to move by one distance when no place repeats a pair
LIVE = (range(0x80000400, 0x80800000), range(0x00400000, 0x00500000))  # the memory, and the mapped overlay
OLD = (*LIVE, range(0x00100000, 0x00800000))  # an earlier build mapped more of its code

Words = tuple[int, ...]


@dataclass(frozen=True)
class Run:
    """`size` words at `at` in the image that are the words from `live` on of the data segment `source`."""

    at: int
    source: int
    live: int
    size: int


def is_live(word: int) -> bool:
    return any(word in span for span in LIVE)


def is_old(word: int) -> bool:
    return any(word in span for span in OLD)


def steps(words: Words) -> Words:
    """The distances between neighbors, which addresses that moved together keep."""
    return tuple(b - a for a, b in pairwise(words))


class Segments:
    """The live data segments, found by the words or by the distances between addresses."""

    def __init__(self, segments: list[tuple[str, bytes]]) -> None:
        self.names = [name for name, _data in segments]
        self.words: list[Words] = [struct.unpack(f">{len(d) // 4}I", d[: len(d) & ~3]) for _name, d in segments]
        self.same: dict[Words, list[tuple[int, int]]] = defaultdict(list)
        self.moved: dict[Words, list[tuple[int, int]]] = defaultdict(list)
        for source, words in enumerate(self.words):
            for at in range(len(words) - WINDOW + 1):
                window = words[at : at + WINDOW]
                if len(set(window)) < WINDOW - 1:
                    continue
                if all(is_live(w) for w in window):
                    self.moved[steps(window)].append((source, at))
                self.same[window].append((source, at))

    def candidates(self, window: Words) -> Iterator[tuple[int, int]]:
        yield from self.same.get(window, ())
        if all(is_old(w) for w in window):
            yield from self.moved.get(steps(window), ())

    def reach(self, words: Words, at: int, source: int, live: int, low: int) -> tuple[int, int]:
        """How many words before and after agree when word `at` is word `live` of the source. None before `low` does."""
        data = self.words[source]

        def agree(a: int, b: int) -> bool:
            return a == b or (is_live(b) and is_old(a))

        before = 0
        while at - before > low and live - before > 0 and agree(words[at - before - 1], data[live - before - 1]):
            before += 1
        after = 0
        while at + after < len(words) and live + after < len(data) and agree(words[at + after], data[live + after]):
            after += 1
        return before, after

    def runs(self, words: Words, base: int) -> list[Run]:
        """The longest run at each place of `words`, which start at `base` in the image, from the first word on."""
        out = []
        at = low = 0
        while at + WINDOW <= len(words):
            tries = []
            for source, live in self.candidates(words[at : at + WINDOW]):
                before, after = self.reach(words, at, source, live, low)
                tries.append((before + after, source, live - before, at - before))
            if not tries:
                at += 1
                continue
            size, source, live, first = max(tries)
            out.append(Run(base + 4 * first, source, live, size))
            at = low = first + size
        return out


def settle(rom: bytes, segments: Segments, runs: list[Run]) -> dict[tuple[str, int], int]:
    """The old address of each live address of a version, from the pairs that enough places give."""
    votes: dict[tuple[str, int], Counter[int]] = defaultdict(Counter)
    for run in runs:
        old = struct.unpack_from(f">{run.size}I", rom, run.at)
        for live, word in zip(segments.words[run.source][run.live : run.live + run.size], old, strict=True):
            if is_live(live) and is_old(word):
                votes[segments.names[run.source], live][word] += 1
    distances = Counter((name, old - live) for (name, live), count in votes.items() for old in count)
    table = {}
    for (name, live), count in votes.items():
        old, places = max(count.items(), key=lambda x: (x[1], distances[name, x[0] - live]))
        if places > 1 or distances[name, old - live] >= AGREE:
            table[name, live] = old
    return table


def write_run(segments: Segments, run: Run, table: dict[tuple[str, int], int]) -> list[int | None]:
    """The words of the run with the addresses of the table, and None for an address the table lacks."""
    name = segments.names[run.source]
    words = segments.words[run.source][run.live : run.live + run.size]
    return [table.get((name, w)) if is_live(w) else w for w in words]


def verified(rom: bytes, at: int, words: list[int | None]) -> Iterator[tuple[int, bytes]]:
    """Each stretch of the written words that equals the image and says enough, with its place."""
    old = struct.unpack_from(f">{len(words)}I", rom, at)
    stretch: list[int] = []
    for index, (word, other) in enumerate(zip([*words, None], [*old, 0], strict=True)):
        if word is not None and word == other:
            stretch.append(word)
            continue
        first = index - len(stretch)
        while stretch and not stretch[-1]:
            stretch.pop()  # zeros at an end can be fill
        while stretch and not stretch[0]:
            stretch.pop(0)
            first += 1
        if 4 * len(stretch) >= RUN and len(set(stretch)) >= DISTINCT:
            yield at + 4 * first, struct.pack(f">{len(stretch)}I", *stretch)
        stretch = []


def walk_data(ledger: Ledger, low: int, high: int, segments: Segments, kind: str = "stale-data") -> None:
    """Credit the live data that lies at other addresses in the parts of [low, high) that nothing has read."""
    rom = ledger.rom
    runs = []
    for start, end in uncovered([(s.start, s.end) for s in ledger.spans + ledger.unread], low, high):
        start += -start % 4
        if end - start >= RUN:
            runs += segments.runs(struct.unpack_from(f">{(end - start) // 4}I", rom, start), start)
    table = settle(rom, segments, runs)
    for run in runs:
        for at, again in verified(rom, run.at, write_run(segments, run, table)):
            ledger.credit(at, again, f"{kind.replace('-', '.')}.{at:x}", kind)
