"""The ledger every decoder writes to: verified spans and the bytes that no decoder reads."""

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
        """Record bytes that no decoder reads. They are never credited."""
        if start < end:
            self.unread.append(Span(start, end, name, why))


def aligned(rom: bytes, base: int, start: int, again: bytes) -> bytes:
    """`again` with the zeros that bring its end to a multiple of 8 bytes from `base`, where a bank aligns its next
    part. The bytes stay as they are when the image holds anything but zeros there."""
    pad = bytes(-(start + len(again) - base) % 8)
    at = start + len(again)
    return again + pad if rom[at : at + len(pad)] == pad else again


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


def skip_gaps(ledger: Ledger, owned: list[tuple[int, int]]) -> None:
    """Record every range that no decoder met as unread, and say what it holds. Fill that no decoder reads earns nothing,
    whether it is zeros or the 0xFF of the unwritten cartridge."""
    taken = owned + [(s.start, s.end) for s in ledger.spans + ledger.unread]
    for start, end in uncovered(taken, 0, len(ledger.rom)):
        body = ledger.rom[start:end]
        if not any(body):
            why = "zero fill"
        elif not body.lstrip(b"\0").strip(b"\xff"):
            why = "zero and unwritten cartridge fill"
        else:
            why = "no reader"
        ledger.skip(start, end, f"gap.{start:x}", why)
