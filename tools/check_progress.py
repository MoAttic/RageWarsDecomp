"""Verify a single published progress snapshot against the matching ROMs."""

import hashlib
import json
import re
import sys
import tomllib
from pathlib import Path

from progress_credits import verify_french_credits
from progress_fill import calculate
from progress_sn import reproduce

ROOT = Path(__file__).resolve().parent.parent
VERSIONS = ("de", "eu", "eu-x", "us", "us-rev1")
ARTIFACTS = ("progress.json", "docs/overview-us-rev1.svg",
             *(f"docs/map-{version}.json" for version in VERSIONS))
BLOCK = rb"<!-- progress -->\r?\n(.*?)\r?\n<!-- /progress -->"


def digest(data):
    return hashlib.sha256(data).hexdigest()


def snapshot(root, rendered=None):
    files = rendered if rendered is not None else {
        name: (root / name).read_bytes() for name in ("README.md", *ARTIFACTS)
    }
    readme = files["README.md"]
    blocks = re.findall(BLOCK, readme, re.S)
    if len(blocks) != 1:
        raise ValueError("README needs one progress block")
    return {"README progress": digest(blocks[0]),
            **{name: digest(files[name]) for name in ARTIFACTS}}


def count(spans):
    return sum(end - start for start, end in spans)


def bar(label, exact, total, reach, tail=""):
    percent = 10000 * exact // total
    fuzzy = 10000 * reach // total
    solid, soft = percent // 500, fuzzy // 500
    cells = "█" * solid + "▒" * (soft - solid) + "░" * (20 - soft)
    suffix = f" (~{fuzzy / 100:.2f}%)" if fuzzy != percent else ""
    return f"<code>{label:<9} [{cells}]  {percent / 100:5.2f}%{suffix}  {exact:,} of {total:,}{tail}</code>"


def json_bytes(value):
    return (json.dumps(value, sort_keys=True) + "\n").encode()


def render(root, open_map=None):
    readme = (root / "README.md").read_text()
    report = json.loads((root / "progress.json").read_text())
    carts = report["carts"]
    catalogue = tomllib.loads((root / "config/blobs.toml").read_text())["blob"]
    versions = tomllib.loads((root / "config.toml").read_text())["version"]
    debt = json.loads((root / "config/progress-data-debt.json").read_text())
    if open_map is None:
        open_map = lambda version: (root / f"build/{version}/RageWars.map").open()
    if tuple(cart["version"] for cart in carts) != VERSIONS:
        raise ValueError("Progress snapshot has unexpected versions")
    files = {}
    roms = []
    unexplained_sn = {}
    for cart in carts:
        version = cart["version"]
        image = (root / f"build/{version}/RageWars.z64").read_bytes()
        original = (root / f"roms/baserom.{version}.z64").read_bytes()
        if hashlib.sha1(original).hexdigest() != versions[version]["sha1"]:
            raise ValueError(f"Reference ROM digest differs for {version}")
        map_path = f"docs/map-{version}.json"
        mapping = json.loads((root / map_path).read_text())
        if mapping["version"] != version or len(image) != mapping["rom_size"] or len(image) != cart["rom_size"]:
            raise ValueError(f"Progress size or version differs for {version}")
        if digest(image) not in readme:
            raise ValueError(f"README cartridge digest differs for {version}")
        functions = mapping["fns"]
        if (len(functions) != cart["functions"]["total"] or
                sum(row[3] == 100 for row in functions) != cart["functions"]["matched"] or
                sum(row[2] for row in functions) != cart["partition"]["code"]["bytes"]):
            raise ValueError(f"Map and progress counts differ for {version}")
        part = cart["partition"]
        with open_map(version) as lines:
            fill = calculate(root, version, original, image, mapping, part, catalogue, debt[version], lines)
        if version in ("eu", "eu-x"):
            verify_french_credits(root, version, image, mapping["spans"]["data"])
        if version == "eu":
            eu_rom, eu_map = image, mapping
        if version == "eu-x":
            sn = reproduce(root, version, image, catalogue, eu_rom, eu_map, debt["eu"])
        else:
            sn = reproduce(root, version, image, catalogue)
        sn_count = count(sn)
        gap = catalogue.get(f"sn-debug.{version}.record-gaps")
        if gap is not None:
            unexplained_sn[version] = count(gap["rom"][version]) - sn_count
        data = part["data"]
        uncredited = count(fill["data_uncredited"])
        layout = count(fill["data_layout"])
        exact = (part["code"]["matched"] + data["matched"] + part["blob"]["decoded"] +
                 part["header"]["bytes"] + count(fill["linker"]) + uncredited + layout + sn_count)
        remaining = part["blob"]["bytes"] - part["blob"]["decoded"] - sn_count
        if exact + remaining > len(image):
            raise ValueError(f"ROM credit exceeds image size for {version}")
        roms.append((exact, len(image), exact + remaining))
        cart["rom_credit"] = {"matched": exact, "identified_reach": exact + remaining,
                              "linker_fill": count(fill["linker"]), "data_fill_added": uncredited,
                              "data_layout_added": layout}
        mapping["verified_fill"] = fill
        data_matched = data["matched"] - data["fill_excluded"] + uncredited
        data_total = data["bytes"] - data["fill_excluded"] - layout
        data["verified"] = {"matched": data_matched, "bytes": data_total}
        data_line = bar("data", data_matched, data_total, data_matched)
        pattern = rf"(`{digest(image)}` \|\n\|---\|\n\| <pre><code>code[^<]*</code><br>)<code>data[^<]*</code>"
        readme, replaced = re.subn(pattern, lambda match: match[1] + data_line, readme)
        if replaced != 1:
            raise ValueError(f"README data bar missing for {version}")
        if sn:
            cart["rom_credit"]["sn_reproduced"] = sn_count
            mapping["verified_sn"] = sn
            blob = part["blob"]
            blob["verified_decoded"] = blob["decoded"] + sn_count
            blob_line = bar("blobs", blob["verified_decoded"], blob["bytes"], blob["bytes"])
            pattern = (rf"(`{digest(image)}` \|\n\|---\|\n\| <pre>(?:<code>[^<]*</code><br>){{3}})"
                       r"<code>blobs[^<]*</code>")
            readme, replaced = re.subn(pattern, lambda match: match[1] + blob_line, readme)
            if replaced != 1:
                raise ValueError(f"README blob bar missing for {version}")
        files[map_path] = json_bytes(mapping)

    total = tuple(map(sum, zip(*roms)))
    labels = ("all", *VERSIONS)
    rom_block = "<pre>" + "<br>".join(
        bar(label, exact, size, reach, " bytes" +
            (f", {unexplained_sn[label]:,} unexplained bytes" if unexplained_sn.get(label) else ""))
        for label, (exact, size, reach) in zip(labels, (total, *roms))
    ) + "</pre>"
    readme, replaced = re.subn(r"(<!-- progress -->\n)<pre>[^\n]+</pre>", lambda match: match[1] + rom_block, readme)
    if replaced != 1:
        raise ValueError("README ROM progress block missing")
    files["README.md"] = readme.encode()
    files["progress.json"] = json_bytes(report)
    svg = "docs/overview-us-rev1.svg"
    overview = (root / svg).read_text()
    desc = f'<desc id="rom-credit">Exact ROM coverage {roms[-1][0]:,} of {roms[-1][1]:,} bytes.</desc>'
    overview = re.sub(r'<desc id="rom-credit">[^<]*</desc>', "", overview)
    files[svg] = re.sub(r"(<svg[^>]*>)", lambda match: match[1] + desc, overview, count=1).encode()
    files["docs/progress-digests.json"] = (json.dumps(snapshot(root, files), indent=2) + "\n").encode()
    return files


def verify(root):
    files = render(root)
    stale = [name for name, data in files.items() if (root / name).read_bytes() != data]
    if stale:
        raise ValueError("Progress snapshot differs: " + ", ".join(stale))


if __name__ == "__main__":
    try:
        if sys.argv[1:] == ["--render"]:
            for name, data in render(ROOT).items():
                (ROOT / name).write_bytes(data)
        elif not sys.argv[1:]:
            verify(ROOT)
        else:
            raise ValueError("Usage: check_progress.py [--render]")
    except (OSError, ValueError, KeyError) as error:
        raise SystemExit(str(error)) from error
