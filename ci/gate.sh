#!/bin/sh
# The full gate. The cheap checks come first, so a change they refuse ends before a ROM build or a test: ci/build runs
# the source lint, the generated page check and the wiki rules. Then the five ROMs are built and compared with their
# dumps, and the unit tests run. The first failure stops the gate.
# The ROM build needs what CONTRIBUTING.md lists: the dumps in roms/, and cakeunbake and splat on PATH.
set -eu
cd "$(dirname -- "$0")/.."
sh ci/build
make check
python3 -B -m unittest discover -s Tools
