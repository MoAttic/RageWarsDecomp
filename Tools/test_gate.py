"""Unit test for the order of ci/gate.sh. It reads the script and runs nothing."""
import os
import unittest

GATE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "ci", "gate.sh")


class GateOrder(unittest.TestCase):
    def test_lint_comes_before_the_rom_build_and_a_failure_stops(self):
        with open(GATE, encoding="utf-8") as handle:
            steps = [line.strip() for line in handle if line.strip() and not line.startswith("#")]
        self.assertEqual(
            steps,
            ["set -eu", 'cd "$(dirname -- "$0")/.."', "sh ci/build", "make check",
             "python3 -B -m unittest discover -s Tools"])


if __name__ == "__main__":
    unittest.main()
