"""Compare compiled objects before and after a source edit: python3 Tools/unitdiff.py save|diff [-s] [-v VERSION]... [UNIT...]

`save` copies the built objects to the snapshot folder. `diff` rebuilds with make and compares code, data and
relocations with the snapshot. A UNIT is a source path such as Source/Engine/Cache/heap.c; with none, every object of
the version takes part. `-s` prints the changed lines of each differing object. Touched headers are safe: the object of a named unit is removed first, so it compiles again.

Run from the root of the checkout, after a `make` that built the objects once. An equal object links to equal bytes.
A different relocation symbol can still link to equal bytes, so `make check` stays the final word.
"""

import argparse
import difflib
import os
import shutil
import subprocess
import sys
import tempfile

VERSIONS = ("us", "us-rev1", "eu", "eu-x", "de")
OBJDUMP = os.environ.get("OBJDUMP", "mips-linux-gnu-objdump")
# Sections whose bytes reach the ROM. Debug and procedure tables change with line numbers, so they are left out.
SECTIONS = (".text", ".data", ".rodata", ".sdata", ".bss", ".sbss")


def objects(version, units):
    """The object paths of a version, limited to the named units when there are any."""
    if units:
        return [os.path.join("build", version, unit + ".o") for unit in units]
    found = []
    for folder, _, names in os.walk(os.path.join("build", version)):
        found.extend(os.path.join(folder, name) for name in names if name.endswith(".o"))
    return sorted(found)


def run(command):
    """The standard output of a command; the script stops with its error when it fails."""
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode:
        sys.exit(result.stderr or f"{command[0]} failed with {result.returncode}")
    return result.stdout


def listing(path):
    """The sizes, bytes, instructions and relocations of the ROM sections of an object."""
    wanted = []
    for line in run([OBJDUMP, "-h", path]).splitlines():
        fields = line.split()
        if len(fields) > 2 and fields[1].startswith(SECTIONS):
            wanted.append((fields[1], fields[2]))
    text = [f"{name} {size}" for name, size in wanted]
    for name, _ in wanted:
        flags = "-drz" if name.startswith(".text") else "-sr"
        output = run([OBJDUMP, flags, "--no-addresses", "-j", name, path] if flags == "-drz"
                     else [OBJDUMP, flags, "-j", name, path]).splitlines()
        text.extend(line for line in output if "file format" not in line)
    return text


def main():
    """Saves a snapshot or compares the rebuilt objects with it; exits 1 when any object differs."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("action", choices=("save", "diff"))
    parser.add_argument("units", nargs="*", help="source paths, such as Source/Engine/Cache/heap.c")
    parser.add_argument("-v", "--version", action="append", choices=VERSIONS, help="default: all five")
    parser.add_argument("-d", "--snapshot", default=os.path.join(tempfile.gettempdir(), "unitdiff"))
    parser.add_argument("-j", "--jobs", default="2")
    parser.add_argument("-s", "--show", action="store_true", help="print the changed lines")
    args = parser.parse_args()
    versions = args.version or VERSIONS

    if args.action == "diff" and args.units:
        targets = [path for version in versions for path in objects(version, args.units)]
        for path in targets:
            for stale in (path, path[:-2] + ".i.ok"):
                if os.path.exists(stale):
                    os.remove(stale)
        run(["make", "-s", f"-j{args.jobs}", *targets])
    elif args.action == "diff":
        run(["make", "-s", f"JOBS={args.jobs}", *(f"build/{version}/RageWars.elf" for version in versions)])

    different = compared = 0
    for version in versions:
        for path in objects(version, args.units):
            saved = os.path.join(args.snapshot, os.path.relpath(path, "build"))
            if args.action == "save":
                os.makedirs(os.path.dirname(saved), exist_ok=True)
                shutil.copy2(path, saved)
            elif not os.path.exists(saved):
                sys.exit(f"no snapshot of {path}: run save first")
            else:
                with open(path, "rb") as new, open(saved, "rb") as old:
                    same = new.read() == old.read()
                before, after = ([], []) if same else (listing(saved), listing(path))
                if before != after:
                    different += 1
                    print(f"DIFF {path}")
                    if args.show:
                        print("\n".join(difflib.unified_diff(before, after, "saved", "built", lineterm="", n=2)))
            compared += 1
    if args.action == "save":
        print(f"saved {compared} objects to {args.snapshot}")
        return 0
    print(f"{compared} objects compared, {different} differ")
    return 1 if different else 0


if __name__ == "__main__":
    sys.exit(main())
