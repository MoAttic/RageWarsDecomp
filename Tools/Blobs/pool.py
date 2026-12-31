"""The string pool and the address tables of an old data section, whose addresses show where the section was loaded.

The compiler writes each string with zeros up to the next 4 bytes, and a table of strings as a run of addresses. The
load address of the section is the one at which most of its addresses are the start of one of its strings. An address
table is then a run of words that are each the address of a string or of an address word of the section, or zero, with
`TABLE` addresses or more. A section with fewer than `MINIMUM` such words has no load address that can be trusted, and
nothing of it counts.

A table is written back from the places its words name, and a string from its text. A string that no table names counts
only when it is plain text with a word of `LETTERS` in it, because a constant can look like a short string. A shorter one
counts where such strings fill the whole room between two parts that were read this way.
"""

from __future__ import annotations

import re
import struct
from collections import Counter
from collections.abc import Iterator
from itertools import islice, pairwise

from .spans import Ledger
from .stale import adopt

TABLE = 4  # the fewest addresses in a table
NULLS = 8  # the most zero words between two addresses of a table
MINIMUM = 64  # the fewest table words that show a load address
LETTERS = 4  # the shortest word that shows text
SAMPLE = 512  # the addresses that vote for the load address
CACHED = 0x80  # the top byte of an address in memory
TEXT = re.compile(rb"[\t\n\r\x20-\x7e\xa0-\xff]*\0")
PLAIN = re.compile(TEXT.pattern[:-3] + b"*[A-Za-z]{%d}" % LETTERS + TEXT.pattern)
# A string of 3 characters or more. A float such as 1000000.0 looks like text with a `$`, so no `$` counts.
SHORT = re.compile(rb"[\t\n\r\x20-\x23\x25-\x7e]{3,}\0")
SOURCE = b"C:/"  # an assert names its file, and the word before it can be memory the linker never set


def write_string(text: str) -> bytes:
    body = text.encode("latin-1") + b"\0"
    return body + bytes(-len(body) % 4)


def read_string(rom: bytes, at: int, high: int, form: re.Pattern[bytes]) -> str | None:
    """The string of the `form` at `at` with zeros up to the next 4 bytes, or None."""
    found = form.match(rom, at, high)
    if found is None:
        return None
    text = found[0][:-1].decode("latin-1")
    again = write_string(text)
    return text if at + len(again) <= high and rom[at : at + len(again)] == again else None


def plain_strings(rom: bytes, low: int, high: int) -> dict[int, str]:
    """The strings of plain text in [low, high) by place. One starts after a zero byte or with the name of a file."""
    out = {}
    at = low
    while at < high:
        starts = at == low or not rom[at - 1] or rom.startswith(SOURCE, at)
        text = read_string(rom, at, high, PLAIN) if starts else None
        inner = text.find(SOURCE.decode(), 1) if text is not None else -1
        if text is None or (inner > 0 and inner % 4 == 0):
            at += 4
            continue
        out[at] = text
        at += len(write_string(text))
    return out


def load_distance(words: dict[int, int], strings: dict[int, str]) -> int | None:
    """The distance from a place in the image to its address that puts the most addresses on a string."""
    distinct = sorted({w for w in words.values() if w >> 24 == CACHED})
    sample = list(islice(distinct, 0, None, max(1, len(distinct) // SAMPLE)))
    votes = Counter(address - at for address in sample for at in strings)
    return max(votes, key=lambda x: (votes[x], -x), default=None)


def tables(words: dict[int, int], places: dict[int, int], low: int, high: int) -> Iterator[list[int]]:
    """The places of each run of words that are addresses in `places` or zero, from one address to another."""
    run: list[int] = []
    count = nulls = 0
    for at in range(low, high + 4, 4):
        if at in places:
            run.append(at)
            count, nulls = count + 1, 0
            continue
        if at < high and run and not words[at] and nulls < NULLS:
            run.append(at)
            nulls += 1
            continue
        if count >= TABLE:
            yield run[: len(run) - nulls]
        run, count, nulls = [], 0, 0


def named(rom: bytes, words: dict[int, int], distance: int, high: int) -> tuple[dict[int, int], dict[int, str]]:
    """By place, what each address word names in the section, and the strings that they name."""
    strings: dict[int, str] = {}
    places: dict[int, int] = {}
    for at, word in words.items():
        target = word - distance
        if target not in words or word >> 24 != CACHED:
            continue
        text = read_string(rom, target, high, TEXT)
        if text is not None and (target - 4 not in words or not rom[target - 1]):
            strings[target] = text
            places[at] = target
        elif words[target] >> 24 == CACHED:
            places[at] = target
    return places, strings


def filling(rom: bytes, low: int, high: int) -> dict[int, str]:
    """The strings by place that fill [low, high) end to end, or none when anything else is there."""
    out = {}
    at = low
    while at < high:
        text = read_string(rom, at, high, SHORT)
        if text is None:
            return {}
        out[at] = text
        at += len(write_string(text))
    return out


def walk_pool(ledger: Ledger, low: int, high: int) -> None:
    """Credit the strings and address tables of the old data section in [low, high) that nothing else has read."""
    rom = ledger.rom
    low += -low % 4
    high -= high % 4
    if low >= high:
        return
    words = dict(zip(range(low, high, 4), struct.unpack_from(f">{(high - low) // 4}I", rom, low), strict=True))
    plain = plain_strings(rom, low, high)
    distance = load_distance(words, plain)
    if distance is None:
        return
    places, strings = named(rom, words, distance, high)
    runs = list(tables(words, places, low, high))
    kept = {at for run in runs for at in run if at in places}
    if len(kept) < MINIMUM:
        return
    kept_strings = {places[at] for at in kept} & strings.keys()
    scratch = Ledger(rom)
    for run in runs:
        again = [places[at] + distance if at in places else 0 for at in run]
        scratch.credit(run[0], struct.pack(f">{len(again)}I", *again), f"stale.addresses.{run[0]:x}", "stale-addresses")
    end = low
    taken = {at for run in runs for at in run}
    for at, text in sorted({**plain, **{at: strings[at] for at in kept_strings}}.items()):
        again = write_string(text)
        if at < end or any(x in taken for x in range(at, at + len(again), 4)):
            continue  # inside another string, or an address that looks like text
        scratch.credit(at, again, f"stale.string.{at:x}", "stale-text")
        end = at + len(again)
    for before, after in pairwise(sorted(scratch.spans)):
        for at, text in filling(rom, before.end, after.start).items():
            scratch.credit(at, write_string(text), f"stale.string.{at:x}", "stale-text")
    adopt(ledger, scratch)
