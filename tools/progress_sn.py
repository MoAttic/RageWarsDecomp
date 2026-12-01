"""Reproduce SN gap bytes from matching data, source fields and SDK commands."""

import json
import re
import struct


def covers(ranges, start, end):
    return any(low <= start < end <= high for low, high in ranges)


def intersects(ranges, start, end):
    return any(low < end and start < high for low, high in ranges)


def require(condition, detail):
    if not condition:
        raise ValueError(detail)


def copies(root, target, donor, linked, debt):
    witnesses = json.loads((root / "config/sn-copy-witnesses.json").read_text())
    for start, end, offset, context in witnesses:
        length = end - start
        require(covers(linked, offset, offset + length) and not intersects(debt, offset, offset + length),
                f"SN donor lacks matched data credit at {offset:#x}")
        require(context in (16, 20) and context <= start < end <= len(target) - context
                and context <= offset <= len(donor) - length - context,
                f"SN copy witness is outside the ROM at {start:#x}")
        if context == 16:
            require(offset == start + 0xB000, f"SN paired layout differs at {start:#x}")
        else:
            require(min(len(set(target[start - context:start])), len(set(target[end:end + context]))) >= 4,
                    f"SN anchors lack distinct bytes at {start:#x}")
        require(target[start - context:end + context] == donor[offset - context:offset + length + context],
                f"SN copy bytes differ at {start:#x}")
        yield start, end


def cheat_table(root, image, catalogue):
    start, donor, length = 0x1BC20C, 0x1C020C, 196
    evidence = catalogue["stale-data.eu-x.earlier-link.1c0210"]
    require(evidence["state"] == "decoded" and covers(evidence["rom"]["eu-x"], donor + 4, donor + length),
            "Cheat table donor lacks decoded credit")
    require(image[start - length:start] == image[donor - length:donor] and
            image[start + length:start + length + 16] == image[donor + length:donor + length + 16],
            "Cheat table surrounding bytes differ")
    field = struct.Struct(">I")
    record = struct.Struct(">IIII")
    delta = [field.unpack_from(image, 0x1BD428 + offset)[0] -
             field.unpack_from(image, 0x1C1428 + offset)[0] for offset in (92, 128)]
    require(delta == [16, 16], "Cheat table pointer relocation differs")
    source = (root / "Source/Menu/Event/event_drawclippedwidgetchildren.c").read_text()
    match = re.search(r"0x00010201, (\(unsigned int\)&g_encodedCheatTextAndHeaderEuX\[168\].*?)"
                      r", 0x00010000,", source, re.S)
    require(match is not None, "Cheat table source initializer missing")
    flags = [int(word, 16) for word in re.findall(r"0x([0-9A-F]{8})", match[1])]
    require(len(flags) == 24, "Cheat table source field count differs")
    require(field.unpack_from(image, donor)[0] == 0x00010201, "Cheat table donor header differs")
    rebuilt = bytearray(field.pack(0x00010201))
    for index, (name, code, mask, enabled) in enumerate(record.iter_unpack(image[donor + 4:donor + length])):
        require(0x80000000 <= name < 0x80800000 and 0x80000000 <= code < 0x80800000
                and [mask, enabled] == flags[2 * index:2 * index + 2], "Cheat table record differs")
        rebuilt.extend(record.pack(name + delta[0], code + delta[0], mask, enabled))
    require(rebuilt == image[start:start + length], "Reproduced cheat table differs")
    return start, start + length


def callback_copy(root, image, donor, linked, debt):
    start, offset, length = 0x1BAF2C, 0x1C9F2C, 4
    require(covers(linked, offset, offset + length) and not intersects(debt, offset, offset + length),
            "SN callback donor lacks matched data credit")
    source = (root / "leftover/Engine/codepointer_eu_1c9f2c.c").read_text()
    word = re.search(r"g_codePointer_eu_1C9F2C\[1\]\s*=\s*\{\s*\(void \*\)(0x[\da-fA-F]+)", source)
    require(word is not None, "SN callback donor initializer missing")
    require(struct.pack(">I", int(word[1], 16)) == donor[offset:offset + length],
            "SN callback donor differs from its initializer")
    require(image[start - 16:start + length + 12] == donor[offset - 16:offset + length + 12],
            "SN callback bytes or context differ")
    return start, start + length


def resource_link_tail(root, image, eu_image, catalogue):
    start, linked = 0x1BB224, 0x13F354
    source = (root / "Source/Frontend/Node/node_resource_and_collision_link_data.c").read_text()
    match = re.search(r"g_nodeResourceLinkTailEuX = \{\s*g_cheatModeActivatedMessageTableEuX \+ (\d+),"
                      r"\s*\{\s*(\d+),\s*(\d+)\s*\}", source)
    require(match is not None, "SN resource link initializer missing")
    addend, mask, enabled = map(int, match.groups())
    symbols = (root / "versions/eu-x/symbol_addrs.txt").read_text()
    symbol = re.search(r"^g_cheatModeActivatedMessageTableEuX = (0x[\da-fA-F]+);", symbols, re.M)
    require(symbol is not None, "SN resource link label address missing")
    tail = struct.Struct(">III")
    require(image[linked:linked + tail.size] == tail.pack(int(symbol[1], 16) + addend, mask, enabled),
            "SN linked resource tail differs from source")
    require(image[start - 16:start] == image[linked - 16:linked] and
            image[start + tail.size:start + tail.size + 16] == image[linked + tail.size:linked + tail.size + 16],
            "SN resource tail code boundaries differ")

    record = struct.Struct(">IIII")
    offset = 0x1C0210
    evidence = catalogue["stale-data.eu-x.earlier-link.1c0210"]
    require(evidence["state"] == "decoded" and covers(evidence["rom"]["eu-x"], offset, offset + 12 * record.size),
            "SN resource tail donor lacks decoded credit")
    rows = [row for row in record.iter_unpack(image[offset:offset + 12 * record.size]) if row[2:] == (mask, enabled)]
    require(len(rows) == 1 and eu_image[0x1C6220:0x1C6230] == record.pack(*rows[0]),
            "SN resource tail record selection differs")
    require(image[start:start + tail.size] == tail.pack(*rows[0][1:]), "SN resource tail differs")
    return start, start + 4


def gbi_opcodes(root):
    header = (root / "sdk/include/PR/gbi.h").read_text()
    commands = re.findall(r"^#\s*define\s+(G_ENDDL|G_VTX|G_MOVEMEM|G_MV_LIGHT)\s+(0x[\da-fA-F]+|\d+)\s*$",
                          header, re.M)
    opcodes = {}
    for name, value in commands:
        opcodes.setdefault(name, int(value, 0))
    return opcodes


def display_list_end(opcodes, image, start):
    require(start % 8 == 0 and image[start - 8] == opcodes["G_VTX"],
            "SN display-list vertex command differs")
    end_command = struct.pack(">II", opcodes["G_ENDDL"] << 24, 0)
    require(image[start:start + len(end_command)] == end_command, "SN display-list end command differs")
    return start, start + 4


def light_buffer(root, version):
    ledger = (root / f"versions/{version}/earlier_build_symbols.txt").read_text()
    names = ("g_poolStr_eu_15DAF8", "g_poolWord_eu_15DAFC", "g_poolWord_eu_15DF98")
    anchors = []
    for name in names:
        match = re.search(rf"^{name} = (0x[\da-fA-F]+); // rom:(0x[\da-fA-F]+) size:(0x[\da-fA-F]+)$",
                          ledger, re.M)
        require(match is not None, f"SN light buffer anchor missing: {name}")
        anchors.append(tuple(int(value, 16) for value in match.groups()))
    (first, first_rom, first_size), (left, left_rom, left_size), (right, right_rom, _) = anchors
    require(first_size == left_size == 4 and first + first_size == left and first_rom + first_size == left_rom
            and left - left_rom == right - right_rom and right_rom - left_rom == 0x49C,
            "SN light buffer anchors disagree")
    return left + left_size, left_rom + left_size


def display_list_light(opcodes, image, address, start):
    # gsSPSetLights1 expands to NUMLIGHTS_1, light slot 1, then ambient slot 2.
    # gsDma2p packs a 16-byte Light transfer and an offset of (slot * 24 + 24).
    command = (opcodes["G_MOVEMEM"] << 24) | (((16 - 1) // 8) << 19) | opcodes["G_MV_LIGHT"]
    lights = image[start:start + 24]
    require(len(lights) == 24 and lights[:4] == lights[4:8] and lights[8:12] == lights[12:16]
            and lights[0] != lights[8] and lights[20:24] == bytes(4), "SN one-light data differs")
    commands = struct.pack(">8I", 0xDB020000, 24,
                           command | ((48 // 8) << 8), address + 8,
                           command | ((72 // 8) << 8), address,
                           opcodes["G_ENDDL"] << 24, 0)
    require(image[start + 0x40:start + 0x60] == commands, "SN display-list one-light commands differ")
    return start + 0x4D, start + 0x58


def particle_quad_vertices(root, version, image):
    names = ("g_resultReplayPending", "g_resultExitPending", "g_campaignCompletionMenuEnabled",
             "g_particleQuadVertices")
    aliases = (root / f"versions/{version}/aliases.txt").read_text()
    symbols = {}
    for name in names:
        match = re.search(rf"^{name} = (0x[\da-fA-F]+);", aliases, re.M)
        require(match is not None, f"SN particle quad BSS symbol missing: {name}")
        symbols[name] = int(match[1], 16)

    # Earlier Achieve_UpdateResultsScreen clears the replay and exit flags, then
    # compares the campaign completion flag to 1 and the level to 35.
    old_results = {"eu": 0x1F9AD4, "eu-x": 0x1EEAD4}[version]
    words = struct.unpack_from(">14I", image, old_results)
    instructions = (0x3C01, 0xAC20, 0x3C01, 0xAC20, 0x3C02, 0x8C42)
    require(tuple(word >> 16 for word in words[:6]) == instructions
            and words[6:] == (0x24030001, 0x14430038, 0, 0x3C028020, 0x8C4268EC,
                              0x28430023, 0x14600033, 0),
            "SN earlier results instructions differ")
    immediates = struct.unpack(">6h", b"".join(struct.pack(">I", word)[2:] for word in words[:6]))
    addresses = [(high % 0x10000) * 0x10000 + low for high, low in zip(immediates[::2], immediates[1::2])]
    relocations = {address - symbols[name] for name, address in zip(names, addresses)}
    require(len(relocations) == 1, "SN earlier results BSS relocation differs")
    quad = symbols["g_particleQuadVertices"]
    return quad, quad + relocations.pop()


def display_list_vertices(root, version, image):
    modern, old = particle_quad_vertices(root, version, image)
    live = {"eu": (0xCD848, 0xCD8D0, 0xCF420, 0xCF4D8),
            "eu-x": (0xCE218, 0xCE2A0, 0xCFDF0, 0xCFEA8)}[version]
    stale = (0x15DED8, 0x15DF60, 0x160D00, 0x160DB8)
    if version == "eu-x":
        stale = tuple(offset - 0xB000 for offset in stale)
    for source, target in zip(live, stale):
        # Preserve four preceding MoveWord commands, the vertex command and the
        # following triangle or terminator. Only the BSS operand is relocated.
        require(image[source:source + 8] == struct.pack(">II", 0x01004008, modern),
                "SN linked particle quad command differs")
        rebuilt = image[source - 32:source + 4] + struct.pack(">I", old) + image[source + 8:source + 16]
        require(image[target - 32:target + 16] == rebuilt, f"SN particle quad list differs at {target:#x}")
        yield target + 5, target + 8


def sn_definition(image, offset):
    # SN COFF definitions store little-endian fields and length-prefixed names.
    header = struct.Struct("<IBHHI")
    address, tag, storage, type_code, size = header.unpack_from(image, offset)
    cursor = offset + header.size
    extension = b""
    if tag == 0x96:
        dims, = struct.unpack_from("<H", image, cursor)
        require(storage == 102 and dims == 0, "SN enum definition class or dimensions differ")
        extension = struct.pack("<H", dims)
        cursor += len(extension)
    length = image[cursor]
    name = image[cursor + 1:cursor + 1 + length]
    require(tag in (0x94, 0x96) and storage in (15, 16, 102) and len(name) == length
            and re.fullmatch(rb"[A-Za-z_][A-Za-z_0-9]*", name), "SN definition differs")
    return header.pack(address, tag, storage, type_code, size) + extension + bytes((length,)) + name, name


def buffer_displacement(version, image, donor, anchors):
    shift = -0xB000 if version == "eu-x" else 0
    displacements = set()
    for old, paired, length in anchors:
        here = paired + shift
        require(image[here:here + length] == donor[old:old + length], f"SN buffer anchor differs at {here:#x}")
        displacements.add(here - old)
    require(len(displacements) == 1, "SN buffer displacement differs")
    return displacements.pop()


def sn_buffer_definitions(root, version, image, catalogue):
    donor = (root / "roms/baserom.us-rev1.z64").read_bytes()
    evidence = catalogue["sn-debug.us-rev1.debug.101000"]
    require(evidence["state"] == "decoded" and covers(evidence["rom"]["us-rev1"], 0x103C60, 0x14D02E),
            "SN buffer donor lacks decoded credit")
    # The same buffer displacement survives at multiple known pickup records.
    pickup_shift = buffer_displacement(version, image, donor, (
        (0x1491E2, 0x152854, 12), (0x14A750, 0x153DC2, 14), (0x14AA11, 0x154083, 13),
        (0x14CCB4, 0x156326, 10), (0x14D025, 0x156697, 9),
    ))
    animation_shift = buffer_displacement(version, image, donor, (
        (0x103F79, 0x15F554, 12), (0x1049BD, 0x15FF98, 8), (0x104BA9, 0x160184, 12),
        (0x104C59, 0x160234, 12), (0x104F09, 0x1604E4, 12), (0x105359, 0x160934, 12),
    ))

    offset = 0x149DAD
    enum, enum_name = sn_definition(donor, offset)
    symbol, symbol_name = sn_definition(donor, offset + len(enum))
    require(enum_name == symbol_name + b"equ", "SN enum definition and symbol names differ")
    enum_tail = (offset + len(enum) - 1 + pickup_shift, enum[-1:] + symbol[:2])

    offset = 0x14CF26
    symbol, name = sn_definition(donor, offset)
    require(name.startswith(b"AI_OBJECT_PICKUP_"), "SN pickup definition name differs")
    pickup_marker = (offset + len(symbol) - len(name) + 7 + pickup_shift, name[7:10])

    offset = 0x103C60
    symbol, name = sn_definition(donor, offset)
    require(name.endswith(b"_IDLE5equ"), "SN left wall idle name differs")
    marker = name.index(b"_IDLE") + 1
    idle = (offset + len(symbol) - len(name) + marker + animation_shift, name[marker:marker + 3])
    require(image[idle[0] - 1:idle[0]] == b"_", "SN idle name prefix differs")

    offset = 0x103EDA
    symbol, name = sn_definition(donor, offset)
    require(name.endswith(b"_IDLE5equ"), "SN right wall idle name differs")
    idle_tail = (offset + len(symbol) - 2 + animation_shift, name[-2:])
    for here, rebuilt in (enum_tail, pickup_marker, idle, idle_tail):
        end = here + len(rebuilt)
        require(image[here:end] == rebuilt, f"SN buffer definition bytes differ at {here:#x}")
        yield here, end


def cosine_copy(root, image):
    source = (root / "sdk/MATH/MATHDATA/MATHDATA.c").read_text()
    match = re.search(r"g_Math_CosfConstantWords_eu\[15\]\s*=\s*\{([^}]+)\}", source)
    require(match is not None, "SN cosine initializer missing")
    words = [int(word, 16) for word in re.findall(r"0x[\da-fA-F]{8}", match[1])]
    require(len(words) == 15, "SN cosine initializer length differs")
    table = struct.pack(">15I", *words)
    donor, start = 0xC9008, 0x159D4C
    require(image[donor:donor + len(table)] == table, "SN linked cosine table differs from source")
    # Compare the preceding five words and the following zero with the matching table.
    require(image[start - 20:start + 8] == table[-28:], "SN cosine slice or context differs")
    return start, start + 4


def reproduce(root, version, image, catalogue, donor=None, mapping=None, debt=()):
    if version not in ("eu", "eu-x"):
        return []
    start = {"eu": 0x160DC0, "eu-x": 0x155DC0}[version]
    opcodes = gbi_opcodes(root)
    address, light = light_buffer(root, version)
    verified = [display_list_end(opcodes, image, start), display_list_light(opcodes, image, address, light)]
    verified.extend(display_list_vertices(root, version, image))
    verified.extend(sn_buffer_definitions(root, version, image, catalogue))
    if version == "eu-x":
        linked = mapping["spans"]["data"]
        verified.extend(copies(root, image, donor, linked, debt))
        verified.extend((cheat_table(root, image, catalogue), callback_copy(root, image, donor, linked, debt),
                         resource_link_tail(root, image, donor, catalogue)))
    else:
        verified.append(cosine_copy(root, image))
    verified.sort()
    gaps = catalogue[f"sn-debug.{version}.record-gaps"]
    require(gaps["state"] == "identified", "SN gap credit changed")
    require(all(covers(gaps["rom"][version], start, end) for start, end in verified),
            "SN proof exceeds identified gaps")
    require(all(a[1] <= b[0] for a, b in zip(verified, verified[1:])), "SN proof ranges overlap")
    return verified
