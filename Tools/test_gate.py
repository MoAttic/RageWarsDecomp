"""Unit tests for the order of ci/gate.sh, with a faked ci/build, make and python3."""
import os
import shutil
import subprocess
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def run_gate(failing):
    """Run the real gate over fakes. The fake named `failing` ends with a finding."""
    with tempfile.TemporaryDirectory() as tree:
        os.makedirs(os.path.join(tree, "ci"))
        os.makedirs(os.path.join(tree, "bin"))
        shutil.copy(os.path.join(ROOT, "ci", "gate.sh"), os.path.join(tree, "ci", "gate.sh"))
        calls = os.path.join(tree, "calls")
        for path, name in (("ci/build", "lint"), ("bin/make", "make"), ("bin/python3", "tests")):
            fake = os.path.join(tree, path)
            with open(fake, "w", encoding="utf-8") as handle:
                handle.write(f"#!/bin/sh\necho {name} >> '{calls}'\nexit {int(name == failing)}\n")
            os.chmod(fake, 0o755)
        env = dict(os.environ, PATH=os.path.join(tree, "bin") + os.pathsep + os.environ.get("PATH", "/usr/bin:/bin"))
        result = subprocess.run(["sh", "ci/gate.sh"], cwd=tree, env=env, check=False, capture_output=True)
        with open(calls, encoding="utf-8") as handle:
            return result.returncode, handle.read().split()


class GateOrder(unittest.TestCase):
    def test_lint_finding_ends_before_the_rom_build(self):
        code, calls = run_gate("lint")
        self.assertNotEqual(code, 0)
        self.assertEqual(calls, ["lint"])

    def test_clean_tree_runs_every_step_in_order(self):
        self.assertEqual(run_gate(None), (0, ["lint", "make", "tests"]))


if __name__ == "__main__":
    unittest.main()
