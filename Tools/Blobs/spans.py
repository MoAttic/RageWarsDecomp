"""The ledger every decoder writes to: verified spans, bytes that were met but not read, and padding."""

from __future__ import annotations

from dataclasses import dataclass


class BlobError(ValueError):
    """Bytes that a decoder could not account for."""


def need(condition: object, message: str) -> None:
    if not condition:
        raise BlobError(message)


@dataclass(frozen=True, order=True)
class Span:
    """A range of file offsets whose bytes a decoder read and wrote back."""

    start: int
    end: int
    name: str
    kind: str


class Ledger:
    """The verified spans of one image. A span enters only with the bytes its decoder wrote back."""

    def __init__(self, rom: bytes) -> None:
        self.rom = rom
        self.spans: list[Span] = []
        self.unread: list[Span] = []

    def credit(self, start: int, again: bytes, name: str, kind: str) -> None:
        """Record `again`, the bytes written back from decoded fields, as the span at `start`. They must equal the
        image."""
        end = start + len(again)
        need(0 <= start < end <= len(self.rom), f"{name}: {start:#x} to {end:#x} is outside the image")
        need(self.rom[start:end] == again, f"{name}: the fields do not write back to the bytes at {start:#x}")
        self.spans.append(Span(start, end, name, kind))

    def skip(self, start: int, end: int, name: str, why: str) -> None:
        """Record bytes that no decoder reads. They are never credited, not even as padding."""
        if start < end:
            self.unread.append(Span(start, end, name, why))


def uncovered(taken: list[tuple[int, int]], low: int, high: int) -> list[tuple[int, int]]:
    """The parts of [low, high) that no taken range covers."""
    out, at = [], low
    for start, end in sorted(taken):
        if start > at and at < high:
            out.append((at, min(start, high)))
        at = max(at, end)
    if at < high:
        out.append((at, high))
    return out


def check_disjoint(spans: list[Span], owned: list[tuple[int, int]]) -> None:
    """Refuse a byte claimed twice, or claimed inside the code and data segments."""
    last = Span(0, 0, "the image start", "")
    for span in sorted(spans + [Span(a, b, "a code or data segment", "") for a, b in owned]):
        need(span.start >= last.end, f"{span.name} at {span.start:#x} overlaps {last.name}")
        last = span


def credit_padding(ledger: Ledger, owned: list[tuple[int, int]]) -> None:
    """Credit each gap that is zero from end to end. The gap at the image end may close with the 0xFF fill of the
    unwritten cartridge. A gap with any other byte is recorded as unread."""
    rom = ledger.rom
    taken = owned + [(s.start, s.end) for s in ledger.spans + ledger.unread]
    for start, end in uncovered(taken, 0, len(rom)):
        zeros = end - start - len(rom[start:end].lstrip(b"\0"))
        rest = end - start - zeros
        if rest and (end != len(rom) or rom.count(b"\xff", start + zeros, end) != rest):
            ledger.skip(start, end, f"gap.{start:x}", "no reader")
            continue
        if zeros:
            ledger.credit(start, bytes(zeros), f"padding.{start:x}", "padding")
        if rest:
            ledger.credit(start + zeros, b"\xff" * rest, f"fill.{start + zeros:x}", "padding")
