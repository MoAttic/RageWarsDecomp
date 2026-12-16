"""Preprocess a matching unit and preserve its timestamp when its compile key holds."""

import contextlib
import os
import subprocess
import sys
from pathlib import Path


def read(path: str) -> bytes:
    return Path(path).read_bytes()


# @PersistentWrite: the preprocessed text and flags stamps written here are read by make on the next build after a restart
def write(path: str, data: bytes) -> None:
    Path(path).write_bytes(data)


def same(a: str, b: str) -> bool:
    """`cmp -s a b`: both files exist and hold the same bytes."""
    try:
        return read(a) == read(b)
    except OSError:
        return False


def newer(a: str, b: str) -> bool:
    """`[ a -nt b ]`: a exists and b is older or missing."""
    try:
        return not os.path.exists(b) or os.stat(a).st_mtime_ns > os.stat(b).st_mtime_ns
    except OSError:
        return False


# @PersistentWrite: the compile key file is read by settle on the next build after a restart
def compile_key(hdrkey: str, text: str, out: str) -> bool:
    """`hdrkey text > out`; False when the tool is missing or fails."""
    import subprocess

    if not os.access(hdrkey, os.X_OK):
        return False
    with open(out, "wb") as handle:
        return subprocess.run([hdrkey, text], stdout=handle, check=False).returncode == 0


# @PersistentWrite: the settled text and key files are read by make and the compiler on the next build after a restart
def settle(i: str, hdrkey: str) -> None:
    """Put the text `i.new` where `i` is, the key beside it (`i.key`); when it has the compile key the old text had (a
    header edit that moves no code changes nothing the compiler sees), `i` keeps the old date, so its object stands.
    The bytes always reflect the current source."""
    new, key_file = i + ".new", i + ".key"
    if same(new, i):
        os.unlink(new)
        return
    kept = False
    if compile_key(hdrkey, new, key_file + ".new"):
        kept = (
            os.path.isfile(i)
            and (newer(key_file, i) or compile_key(hdrkey, i, key_file))
            and same(key_file + ".new", key_file)
        )
    else:
        _remove(key_file + ".new")
    if kept:
        dated = os.stat(i)
        os.replace(new, i)
        os.utime(i, ns=(dated.st_atime_ns, dated.st_mtime_ns))
        _remove(key_file + ".new")
        return
    os.replace(new, i)
    if os.path.exists(key_file + ".new") and os.path.getsize(key_file + ".new"):
        os.replace(key_file + ".new", key_file)
    else:
        _remove(key_file)
        _remove(key_file + ".new")


def _remove(path: str) -> None:
    with contextlib.suppress(FileNotFoundError):
        os.unlink(path)


def trim_text(path: str, size: str) -> None:
    """The .text size of a big-endian ELF32 object cut to `size` bytes when the bytes past it are zero (the object
    assembles to a text the ROM's slot holds in full)."""
    import struct

    n = int(size, 0)
    d = bytearray(read(path))
    o = struct.unpack_from(">I", d, 32)[0]
    e, c, x = struct.unpack_from(">HHH", d, 46)
    names = struct.unpack_from(">I", d, o + x * e + 16)[0]
    text = [
        o + k * e
        for k in range(c)
        if d[names + struct.unpack_from(">I", d, o + k * e)[0] :].split(b"\0")[0] == b".text"
    ]
    start, length = struct.unpack_from(">II", d, text[0] + 16) if text else (0, 0)
    if text and length > n and not d[start + n : start + length].strip(b"\0"):
        struct.pack_into(">I", d, text[0] + 20, n)
        write(path, bytes(d))


# @PersistentWrite: the stamp, preprocessed text and flags files are read by make on the next build after a restart
def unit(stamp, flags, hdrkey, stamprec, preprocessor, *args):
    path = Path(stamp)
    path.parent.mkdir(parents=True, exist_ok=True)
    made = subprocess.run([preprocessor, *args], stdout=subprocess.PIPE, check=False)
    if made.returncode:
        return made.returncode
    text = stamp.removesuffix(".ok")
    write(text + ".new", made.stdout)
    settle(text, hdrkey)
    write(stamp + ".flags", (flags + "\n").encode(errors="surrogateescape"))
    path.touch()
    code = subprocess.run([stamprec, "record", stamp], check=False).returncode
    if code == 2:
        return subprocess.run(
            [sys.executable, "-I", Path(__file__).with_name("stamp_sweep.py"),
             Path(stamprec).parent, "record", stamp], check=False,
        ).returncode
    return code


if __name__ == "__main__":
    if sys.argv[1] == "--trim":
        trim_text(*sys.argv[2:])
    else:
        sys.exit(unit(*sys.argv[1:]))
