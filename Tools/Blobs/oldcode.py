"""The unoptimized debug code of an earlier build that lies in front of the menu archive in the European images.

No live function equals it and no C builds it, so it is read as MIPS III assembly. Each word is decoded into an
instruction and its operands and written back from them. A word that is no instruction the assembler takes back stays
a `.word`. The addresses that the code was linked at are not known, so jump targets stay numbers. The spans count as an
estimate of the code, never as exact.
"""

from __future__ import annotations

import struct
from dataclasses import dataclass

from .spans import Ledger, Span, uncovered

KIND = "old-code"
# Where the old code lies, by version. The other images have none.
WINDOWS = {"eu": (0x1CDBB0, 0x200000), "eu-x": (0x1C2BE0, 0x1F5000)}

REGISTERS = (
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra",
)  # fmt: skip

# The operand letters and the bits each takes. `o` is an offset and its base register, `E` the two codes of `break`.
FIELDS = {
    "s": (21, 5), "t": (16, 5), "d": (11, 5), "a": (6, 5), "T": (16, 5), "S": (11, 5), "D": (6, 5), "c": (11, 5),
    "C": (11, 5), "k": (16, 5), "i": (0, 16), "u": (0, 16), "b": (0, 16), "j": (0, 26), "o": (0, 16), "O": (21, 5),
    "E": (6, 20), "Y": (6, 20), "R": (6, 10),
}  # fmt: skip


@dataclass(frozen=True)
class Form:
    """A mnemonic, the bits that name it and its operands in the order of the assembly text."""

    name: str
    match: int
    operands: str
    mask: int


def _bits(operands: str) -> int:
    used = 0
    for letter in operands:
        for part in ("oO" if letter == "o" else letter):
            shift, width = FIELDS[part]
            used |= (1 << width) - 1 << shift
    return used


def _form(name: str, match: int, operands: str) -> Form:
    return Form(name, match, operands, 0xFFFFFFFF & ~_bits(operands))


def _forms() -> list[Form]:
    out = [_form("nop", 0, "")]

    def add(match: int, table: str, operands: str, step: int = 0) -> None:
        for entry in table.split():
            name, number = entry.split(":")
            out.append(_form(name, match | int(number) << step, operands))

    add(0, "sll:0 srl:2 sra:3 dsll:56 dsrl:58 dsra:59 dsll32:60 dsrl32:62 dsra32:63", "dta")
    add(0, "sllv:4 srlv:6 srav:7 dsllv:20 dsrlv:22 dsrav:23", "dts")
    add(0, "jr:8 mthi:17 mtlo:19", "s")
    add(0, "jalr:9", "ds")
    add(0, "syscall:12", "Y")
    add(0, "break:13", "E")
    add(0, "sync:15", "")
    add(0, "mfhi:16 mflo:18", "d")
    add(0, "mult:24 multu:25 dmult:28 dmultu:29", "st")
    add(0, "div:26 divu:27 ddiv:30 ddivu:31", "st")
    add(0, "add:32 addu:33 sub:34 subu:35 and:36 or:37 xor:38 nor:39 slt:42 sltu:43", "dst")
    add(0, "dadd:44 daddu:45 dsub:46 dsubu:47", "dst")
    add(0, "tge:48 tgeu:49 tlt:50 tltu:51 teq:52 tne:54", "stR")
    add(1 << 26, "bltz:0 bgez:1 bltzl:2 bgezl:3 bltzal:16 bgezal:17 bltzall:18 bgezall:19", "sb", 16)
    add(1 << 26, "tgei:8 tgeiu:9 tlti:10 tltiu:11 teqi:12 tnei:14", "si", 16)
    add(0, "j:2 jal:3", "j", 26)
    add(0, "beq:4 bne:5 beql:20 bnel:21", "stb", 26)
    add(0, "blez:6 bgtz:7 blezl:22 bgtzl:23", "sb", 26)
    add(0, "addi:8 addiu:9 slti:10 sltiu:11 daddi:24 daddiu:25", "tsi", 26)
    add(0, "andi:12 ori:13 xori:14", "tsu", 26)
    add(0, "lui:15", "tu", 26)
    add(0, "ldl:26 ldr:27 lb:32 lh:33 lwl:34 lw:35 lbu:36 lhu:37 lwr:38 lwu:39 sb:40 sh:41 swl:42 sw:43", "to", 26)
    add(0, "sdl:44 sdr:45 swr:46 ll:48 lld:52 ld:55 sc:56 scd:60 sd:63", "to", 26)
    add(0, "cache:47", "ko", 26)
    add(0, "lwc1:49 ldc1:53 swc1:57 sdc1:61", "To", 26)
    cop0, cop1 = 16 << 26, 17 << 26
    add(cop0, "mfc0:0 dmfc0:1 mtc0:4 dmtc0:5", "tC", 21)
    add(cop0 | 16 << 21, "tlbr:1 tlbwi:2 tlbwr:6 tlbp:8 eret:24", "")
    add(cop1, "mfc1:0 dmfc1:1 mtc1:4 dmtc1:5", "tS", 21)
    add(cop1, "cfc1:2 ctc1:6", "tc", 21)
    add(cop1 | 8 << 21, "bc1f:0 bc1t:1 bc1fl:2 bc1tl:3", "b", 16)
    conditions = "f un eq ueq olt ult ole ule sf ngle seq ngl lt nge le ngt".split()
    for letter, fmt in (("s", 16), ("d", 17)):
        base = cop1 | fmt << 21
        add(base, " ".join(f"{n}.{letter}:{i}" for i, n in enumerate(("add", "sub", "mul", "div"))), "DST")
        ones = ("sqrt:4 abs:5 mov:6 neg:7 round.l:8 trunc.l:9 ceil.l:10 floor.l:11 round.w:12 trunc.w:13 "
                "ceil.w:14 floor.w:15 cvt.w:36 cvt.l:37")  # fmt: skip
        add(base, " ".join(f"{e.split(':')[0]}.{letter}:{e.split(':')[1]}" for e in ones.split()), "DS")
        add(base, " ".join(f"c.{n}.{letter}:{48 + i}" for i, n in enumerate(conditions)), "ST")
    add(cop1 | 16 << 21, "cvt.d.s:33", "DS")
    add(cop1 | 17 << 21, "cvt.s.d:32", "DS")
    add(cop1 | 20 << 21, "cvt.s.w:32 cvt.d.w:33", "DS")
    add(cop1 | 21 << 21, "cvt.s.l:32 cvt.d.l:33", "DS")
    return out


FORMS = _forms()
BY_OP: dict[int, list[Form]] = {}
for _entry in FORMS:
    BY_OP.setdefault(_entry.match >> 26, []).append(_entry)


@dataclass(frozen=True)
class Instruction:
    form: Form | None  # None for a `.word`
    values: tuple[int, ...]  # the operand fields, or the word itself

    def word(self) -> int:
        if self.form is None:
            return self.values[0]
        out = self.form.match
        parts = [p for letter in self.form.operands for p in ("oO" if letter == "o" else letter)]
        for letter, value in zip(parts, self.values, strict=True):
            out |= value << FIELDS[letter][0]
        return out


def _taken(form: Form, word: int) -> bool:
    """Whether the assembler takes the operands back. It refuses `jalr` to its own source, a linking branch that tests
    `$ra` and a double in an odd register."""
    if form.name == "jalr" and word >> 11 & 31 == word >> 21 & 31:
        return False
    if form.name in ("bltzal", "bgezal", "bltzall", "bgezall") and word >> 21 & 31 == 31:
        return False
    parts = form.name.split(".")
    if form.operands[:1] in ("D", "S"):
        # `cvt.s.d` writes a single from a double, `trunc.w.d` a word from a double.
        sizes = {"D": parts[1 if parts[0] in ("cvt", "round", "trunc", "ceil", "floor") else -1], "S": parts[-1]}
        sizes["T"] = parts[-1]
        for letter in form.operands:
            if sizes[letter] in ("d", "l") and word >> FIELDS[letter][0] & 1:
                return False
    if form.name in ("ldc1", "sdc1") and word >> 16 & 1:
        return False
    return True


def decode(word: int) -> Instruction:
    for form in BY_OP.get(word >> 26, ()):
        if word & form.mask == form.match and _taken(form, word):
            parts = [p for letter in form.operands for p in ("oO" if letter == "o" else letter)]
            return Instruction(form, tuple(word >> FIELDS[p][0] & (1 << FIELDS[p][1]) - 1 for p in parts))
    return Instruction(None, (word,))


def signed(value: int) -> int:
    return value - ((value & 0x8000) << 1)


def target(instruction: Instruction, at: int) -> int | None:
    """The image offset a branch at `at` goes to, or None when the instruction is no branch."""
    form = instruction.form
    if form is None or "b" not in form.operands:
        return None
    return at + 4 + 4 * signed(instruction.values[form.operands.index("b")])


def render(instruction: Instruction, at: int, labels: dict[int, str]) -> str:
    """The assembly text of the instruction at `at`."""
    form = instruction.form
    if form is None:
        return f".word 0x{instruction.values[0]:08X}"
    values = iter(instruction.values)
    out = []
    for letter in form.operands:
        value = next(values)
        if letter in "stdO":
            out.append(f"${REGISTERS[value]}")
        elif letter in "TSD":
            out.append(f"$f{value}")
        elif letter in "cC":
            out.append(f"${value}")
        elif letter in "ak":
            out.append(str(value))
        elif letter == "i":
            out.append(str(signed(value)))
        elif letter == "u":
            out.append(f"0x{value:X}")
        elif letter == "j":
            out.append(f"0x{0x80000000 | value << 2:08X}")
        elif letter == "o":
            out.append(f"{signed(value)}(${REGISTERS[next(values)]})")
        elif letter == "b":
            goal = target(instruction, at)
            assert goal is not None
            out.append(labels.get(goal, f". + {goal - at}" if goal >= at else f". - {at - goal}"))
        elif letter == "E":
            high, low = value >> 10, value & 0x3FF
            out += [str(high), str(low)] if low else [str(high)]
        elif letter == "Y" or (letter == "R" and value):
            out.append(str(value))
    if form.name in ("div", "divu", "ddiv", "ddivu"):
        out.insert(0, "$zero")  # the form with no destination is a macro that adds checks
    return f"{form.name} {', '.join(out)}".rstrip()


def function_starts(instructions: list[Instruction]) -> list[int]:
    """The indices where a function opens: it takes a stack frame after a return and its delay slot."""
    out = []
    for index, instruction in enumerate(instructions):
        word = instruction.word()
        if word >> 16 != 0x27BD or not word & 0x8000:  # addiu sp, sp, -n
            continue
        before = index - 1
        while before >= 0 and not instructions[before].word():
            before -= 1
        # the return, then at most its delay slot and fill
        if index == 0 or any(instructions[i].word() == 0x03E00008 for i in range(max(before - 1, 0), before + 1)):
            out.append(index)
    return out


def listing(data: bytes, start: int) -> tuple[str, bytes]:
    """The assembly of the words of `data`, which start at `start` in the image, and the bytes written back from it."""
    instructions = [decode(word) for (word,) in struct.iter_unpack(">I", data)]
    end = start + len(data)
    labels = {start + 4 * i: f"old_func_{start + 4 * i:06X}" for i in function_starts(instructions)}
    for index, instruction in enumerate(instructions):
        goal = target(instruction, start + 4 * index)
        if goal is not None and start <= goal < end:
            labels.setdefault(goal, f".Lold_{goal:06X}")
    lines = [
        f"# Estimate of the old debug code at 0x{start:06X} to 0x{end:06X} of the image. It is not the source.",
        ".set noreorder",
        ".set noat",
        ".set gp=64",
        ".set oddspreg",
        '.section .text, "ax"',
    ]
    for index, instruction in enumerate(instructions):
        at = start + 4 * index
        if at in labels:
            lines.append(f"{labels[at]}:")
        lines.append(f"    {render(instruction, at, labels)}")
    again = struct.pack(f">{len(instructions)}I", *(i.word() for i in instructions))
    return "\n".join(lines) + "\n", again


def walk(ledger: Ledger, version: str) -> dict[int, str]:
    """Credit the old code of `version` that nothing else read, and give the assembly of each span by its start."""
    if version not in WINDOWS:
        return {}
    low, high = WINDOWS[version]
    out = {}
    read = []
    for start, end in uncovered([(s.start, s.end) for s in ledger.spans], low, min(high, len(ledger.rom))):
        start, end = start + -start % 4, end - end % 4
        if start >= end:
            continue
        out[start], again = listing(ledger.rom[start:end], start)
        ledger.credit(start, again, f"old.code.{start:x}", KIND)
        read.append((start, end))
    ledger.unread = [
        Span(a, b, span.name, span.kind) for span in ledger.unread for a, b in uncovered(read, span.start, span.end)
    ]
    return out
