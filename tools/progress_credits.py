"""Verify the source-owned French credits entry against the linked bytes."""

import ast
import re
import struct

from progress_sn import covers, require

LICENCE = "g_frenchCreditsLicenceText"
COPYRIGHT = "g_creditsTextDacclaimTousDroitsReservesLowercase"
TRADEMARK = "g_creditsTextAcclaimEstUneMarqueDeposeeLowercase"
PICKUP = "leftover/Pickup/"


def initializer(source, name):
    row = re.search(rf'\bchar {name}\[(\d+)\]\s*=\s*("[^"]*");', source)
    require(row is not None, f"French credits initializer missing: {name}")
    return ast.literal_eval(row[2]).encode("latin-1"), int(row[1])


def rom_symbol(ledger, name):
    row = re.search(rf"^{name} = (0x[\da-fA-F]+); // rom:(0x[\da-fA-F]+) size:(0x[\da-fA-F]+)$", ledger, re.M)
    require(row is not None, f"French credits symbol missing: {name}")
    return tuple(int(value, 16) for value in row.groups())


def verify_french_credits(root, version, image, data):
    ledger = (root / f"versions/{version}/earlier_build_symbols.txt").read_text()
    vram, rom, size = rom_symbol(ledger, LICENCE)
    table_source = (root / "leftover/Engine/poolpointers_eu_165968.c").read_text()
    table_name = "g_poolPointers_eu_165968"
    row = re.search(rf"\b{table_name}\[26\]\s*=\s*\{{([^}}]+)\}};", table_source)
    require(row is not None, "French credits pointer table initializer missing")
    fields = [field.strip().removeprefix("(void *)") for field in row[1].split(",")]
    require(len(fields) == 26 and fields[-2:] == [LICENCE, "0"], "French credits table binding differs")
    pointers = [vram if field == LICENCE else int(field, 0) for field in fields]
    _, table, table_size = rom_symbol(ledger, table_name)
    packed = struct.pack(">26I", *pointers)
    require(table_size == len(packed) and image[table:table + table_size] == packed,
            "French credits linked pointer table differs")

    source = (root / (PICKUP + "creditstextdacclaimtousdroitsreserveslowercase.c")).read_text()
    displacements = set()
    for slot, name in ((21, TRADEMARK), (22, COPYRIGHT)):
        _, offset, stored = rom_symbol(ledger, name)
        string, bound = initializer(source, name)
        require(bound == stored > len(string) and image[offset:offset + bound] == string.ljust(bound, b"\0"),
                f"French credits neighbour differs: {name}")
        displacements.add(offset - pointers[slot])
    require(len(displacements) == 1, "French credits neighbour mappings differ")
    displacement = displacements.pop()
    start = pointers[24] + displacement
    end = pointers[23] + displacement
    require(start == rom and end - start == size == 32 and image[end:end + 4] == b" \0\0\0",
            "French credits record bound differs")

    source = (root / (PICKUP + "creditsfrenchlicencetext.c")).read_text()
    string, bound = initializer(source, LICENCE)
    require(bound == size and b"\0" not in string and len(string) < bound
            and image[start:end] == string.ljust(bound, b"\0"), "French credits linked string differs")
    require(covers(data, start, end), "French credits string lacks matched data ownership")
