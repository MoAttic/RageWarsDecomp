"""Unit tests for the reader of the old code. Every word is made here, so no game byte is involved.

Run from the root of the checkout: python3 -m unittest Tools.test_oldcode
"""

import json
import shutil
import struct
import subprocess
import tempfile
import unittest
import unittest.mock
from pathlib import Path

from Tools.Blobs import __main__ as command
from Tools.Blobs import oldcode
from Tools.Blobs.spans import Ledger, Span

PROLOGUE = 0x27BDFFE8  # addiu $sp, $sp, -24
RETURN = 0x03E00008  # jr $ra


def every_form():
    """Words of each instruction form with its operand fields all set, all clear and mixed."""
    words = []
    for form in oldcode.FORMS:
        free = 0xFFFFFFFF & ~form.mask
        words += [form.match | free & pattern for pattern in (0, 0xFFFFFFFF, 0x55555555, 0xAAAAAAAA, 0x00821080)]
    return words


def pack(words):
    return struct.pack(f">{len(words)}I", *words)


class DecodeTest(unittest.TestCase):
    def test_every_word_is_written_back(self):
        words = every_form() + [0xFFFFFFFF, 0x12345678, 0x03E00009]
        self.assertEqual([oldcode.decode(word).word() for word in words], words)

    def test_text(self):
        cases = {
            0: "nop",
            PROLOGUE: "addiu $sp, $sp, -24",
            0xAFBF0014: "sw $ra, 20($sp)",
            RETURN: "jr $ra",
            0x0C008000: "jal 0x80020000",
            0x3C028012: "lui $v0, 0x8012",
            0x46000002: "mul.s $f0, $f0, $f0",
            0x0007000D: "break 7",
            0x0085001A: "div $zero, $a0, $a1",
        }
        for word, text in cases.items():
            self.assertEqual(oldcode.render(oldcode.decode(word), 0, {}), text)

    def test_what_the_assembler_refuses_stays_a_word(self):
        same_register_jalr = 4 << 21 | 4 << 11 | 9
        odd_double = 17 << 26 | 17 << 21 | 1 << 6
        link_on_ra = 1 << 26 | 31 << 21 | 17 << 16
        for word in (same_register_jalr, odd_double, link_on_ra, 0x70000000):
            self.assertIsNone(oldcode.decode(word).form)


class ListingTest(unittest.TestCase):
    def test_labels_name_functions_and_branch_targets(self):
        words = [PROLOGUE, 0x10000001, 0, 0, RETURN, 0, PROLOGUE, 0x1000FF00]
        text, again = oldcode.listing(pack(words), 0x100)
        self.assertEqual(again, pack(words))
        self.assertIn("old_func_000100:\n", text)
        self.assertIn("old_func_000118:\n", text)
        self.assertIn("beq $zero, $zero, .Lold_00010C\n", text)
        self.assertIn(".Lold_00010C:\n", text)
        self.assertIn("beq $zero, $zero, . - 1020\n", text)  # a target outside the span stays a distance

    @unittest.skipUnless(shutil.which("mips-linux-gnu-as"), "needs the MIPS binutils of the ROM build")
    def test_the_assembler_gives_the_bytes_back(self):
        data = pack(every_form() + [0xFFFFFFFF, PROLOGUE, RETURN])
        text, _again = oldcode.listing(data, 0x100)
        with tempfile.TemporaryDirectory() as folder:
            source, built, raw = (Path(folder) / x for x in ("a.s", "a.o", "a.bin"))
            source.write_text(text, encoding="utf-8")
            flags = ["-march=vr4300", "-mabi=32", "-EB", "--no-pad-sections", "-mips3"]
            subprocess.run(["mips-linux-gnu-as", *flags, str(source), "-o", str(built)], check=True)
            subprocess.run(
                ["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".text", str(built), str(raw)], check=True
            )
            self.assertEqual(raw.read_bytes(), data)


class WalkTest(unittest.TestCase):
    def test_credits_only_what_nothing_else_read(self):
        ledger = Ledger(pack([PROLOGUE] * 16))
        ledger.credit(16, pack([PROLOGUE]), "stream.10", "stream")
        ledger.skip(0, 16, "gap.0", "no reader")
        ledger.skip(20, 64, "gap.14", "no reader")
        with unittest.mock.patch.dict(oldcode.WINDOWS, {"eu": (8, 48)}):
            listings = oldcode.walk(ledger, "eu")
        self.assertEqual(sorted(listings), [8, 20])
        credited = [(s.start, s.end) for s in ledger.spans if s.kind == oldcode.KIND]
        self.assertEqual(credited, [(8, 16), (20, 48)])
        self.assertEqual([(s.start, s.end) for s in ledger.unread], [(0, 8), (48, 64)])

    def test_the_other_versions_have_no_old_code(self):
        ledger = Ledger(bytes(64))
        for version in ("us", "us-rev1", "de"):
            self.assertEqual(oldcode.walk(ledger, version), {})
        self.assertEqual(ledger.spans, [])

    def test_the_rows_of_old_code_are_estimates(self):
        ledger = Ledger(bytes(16))
        ledger.spans = [Span(0, 8, "old.code.0", oldcode.KIND), Span(8, 16, "banks", "directory")]
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "blobs-decoded.json"
            command.write(path, ledger)
            rows = json.loads(path.read_text(encoding="utf-8"))
        self.assertEqual([row["exact"] for row in rows], [False, True])

    def test_listings_replace_the_ones_of_an_earlier_run(self):
        with tempfile.TemporaryDirectory() as folder:
            out = Path(folder) / "oldcode"
            command.write_listings(out, {0x10: "nop\n"})
            command.write_listings(out, {0x20: "nop\n"})
            self.assertEqual([p.name for p in out.iterdir()], ["000020.s"])


if __name__ == "__main__":
    unittest.main()
