"""The menu archive: images, bitmap fonts, languages, strings and page layouts behind one directory.

The directory is 84 bytes: an offset and a size for each of ten sections that sit end to end, then 0xFFFFFFFF. Each
descriptor names its payload by offset, and the payloads fill their sections with nothing but alignment zeros left.
"""

from __future__ import annotations

import struct

from .spans import Ledger, aligned, need

SECTIONS = ("image", "font", "palette", "glyph", "language", "string", "page", "node", "pixel", "bitmap")
HEAD = struct.Struct(">21I")
IMAGE = struct.Struct(">2I6H2I")
FONT = struct.Struct(">2I6H3I")
GLYPH = struct.Struct(">2H2BH")
PAGE = struct.Struct(">3I")
GLYPHS = 96
ROW_PIXELS = {4: 16, 8: 8, 16: 4}  # pixels of one 8 byte row unit, by depth
# A page node is the common widget header and the fields of its type. The header is the three tree links, id and type,
# alpha, flags, the rectangle, the draw offset, the scale and the switch that applies it (struct Layout).
NODE_HEAD = "3I2HBxH6h2fi"
NODE_TAILS = {
    1: "",  # a group
    2: "7i4B",  # the root (struct MenuWidget): four link words, screen, handler, cells and the grid size
    3: "i",  # an image: its index
    4: "6BHiI",  # a text (struct TextWidget): three font and style pairs, alignment, string id and literal
    6: "4I",  # a gradient: one ARGB color per corner
    8: "3I",  # a choice (struct DraftWidget): the normal, selected and disabled children
    9: "6i",  # a widget drawn by a callback (struct MenuWidget): four link words, screen and handler
}
NODES = {kind: struct.Struct(">" + NODE_HEAD + tail) for kind, tail in NODE_TAILS.items()}


def pixels(data: bytes, depth: int, stride: int, colors: int) -> bytes:
    """Palette indices, or RGBA5551 texels, read and written back. An index outside the palette is refused."""
    if depth == 16:
        need(not colors, "archive: a direct color image names a palette")
        rows = [texel(x) for (x,) in struct.iter_unpack(">H", data)]
        return b"".join(struct.pack(">H", untexel(x)) for x in rows)
    indices = [n for byte in data for n in (byte >> 4, byte & 15)] if depth == 4 else list(data)
    need(max(indices) < colors, f"archive: a pixel names color {max(indices)} of {colors}")
    need(len(indices) % stride == 0, "archive: the pixels are not whole rows")
    if depth == 8:
        return bytes(indices)
    return bytes(a << 4 | b for a, b in zip(indices[::2], indices[1::2], strict=True))


def texel(value: int) -> tuple[int, int, int, int]:
    return value >> 11, value >> 6 & 31, value >> 1 & 31, value & 1


def untexel(color: tuple[int, int, int, int]) -> int:
    return color[0] << 11 | color[1] << 6 | color[2] << 1 | color[3]


def palette(data: bytes) -> bytes:
    return b"".join(struct.pack(">H", untexel(texel(x))) for (x,) in struct.iter_unpack(">H", data))


class Archive:
    def __init__(self, ledger: Ledger, base: int) -> None:
        self.ledger, self.rom, self.base = ledger, ledger.rom, base
        need(base + HEAD.size <= len(self.rom), "archive: no room for the directory")
        words = HEAD.unpack_from(self.rom, base)
        need(words[0] == HEAD.size and words[20] == 0xFFFFFFFF, f"archive: no directory at {base:#x}")
        self.sections = {}
        at = HEAD.size
        for name, offset, size in zip(SECTIONS, words[::2], words[1::2], strict=False):
            need(offset == at, f"archive: section {name} does not follow the one before it")
            self.sections[name] = (base + offset, base + offset + size)
            at += size
        self.end = base + at
        need(self.end <= len(self.rom), "archive: it runs past the image")
        ledger.credit(base, HEAD.pack(*words), "menu.directory", "directory")

    def rows(self, section: str, layout: struct.Struct) -> list[tuple[int, tuple[int, ...]]]:
        """Every descriptor of a section with its position."""
        start, end = self.sections[section]
        need((end - start) % layout.size == 0, f"archive: section {section} ends inside a record")
        return [(at, layout.unpack_from(self.rom, at)) for at in range(start, end, layout.size)]

    def part(self, section: str, offset: int, size: int) -> tuple[int, bytes]:
        start, end = self.sections[section]
        need(size > 0 and start + offset + size <= end, f"archive: a record leaves section {section}")
        return start + offset, self.rom[start + offset : start + offset + size]

    def images(self) -> None:
        for index, (at, row) in enumerate(self.rows("image", IMAGE)):
            z0, z1, depth, width, height, colors, z2, z3, data, shades = row
            name = f"menu.image.{index}"
            need(not (z0 or z1 or z2 or z3) and depth in ROW_PIXELS and width and height, f"{name}: bad descriptor")
            unit = ROW_PIXELS[depth]
            stride = (width + unit - 1) // unit * unit
            self.ledger.credit(at, IMAGE.pack(*row), name, "image")
            start, body = self.part("pixel", data, stride * height * depth // 8)
            self.ledger.credit(start, pixels(body, depth, stride, colors), name, "image")
            if colors:
                start, body = self.part("pixel", shades, 2 * colors)
                again = aligned(self.rom, self.sections["pixel"][0], start, palette(body))
                self.ledger.credit(start, again, f"{name}.palette", "image")

    def fonts(self) -> None:
        shades = self.rows("palette", struct.Struct(">I"))
        used = 0
        for index, (at, row) in enumerate(self.rows("font", FONT)):
            z0, z1, colors, _, _, styles, _, _, glyphs, bitmap, size = row
            name = f"menu.font.{index}"
            need(not (z0 or z1) and colors and styles, f"{name}: bad descriptor")
            self.ledger.credit(at, FONT.pack(*row), name, "font")
            start, body = self.part("glyph", glyphs, GLYPHS * GLYPH.size)
            letters = list(GLYPH.iter_unpack(body))
            fill = bitmap
            for zero, offset, width, height, _advance in letters:
                need(not zero and offset == fill and width <= 16, f"{name}: the glyphs do not fill the bitmap")
                fill += 8 * height  # 16 pixels of 4 bits make a row
            need(fill == bitmap + size, f"{name}: the glyphs do not fill the bitmap")
            self.ledger.credit(start, b"".join(GLYPH.pack(*x) for x in letters), f"{name}.glyphs", "font")
            start, body = self.part("bitmap", bitmap, size)
            self.ledger.credit(start, pixels(body, 4, 16, colors), f"{name}.bitmap", "font")
            need(used + styles <= len(shades), f"{name}: more styles than palettes")
            for at_word, (offset,) in shades[used : used + styles]:
                self.ledger.credit(at_word, struct.pack(">I", offset), f"{name}.styles", "font")
                start, body = self.part("bitmap", offset, 2 * colors)
                self.ledger.credit(start, palette(body), f"{name}.palette", "font")
            used += styles
        need(used == len(shades), "archive: a palette belongs to no font")

    def texts(self) -> None:
        start, end = self.sections["string"]
        body = self.rom[start:end]
        need(body.endswith(b"\0"), "archive: the last string has no end")
        strings = [x.decode("latin-1") for x in body[:-1].split(b"\0")]
        languages = self.rows("language", struct.Struct(">2I"))
        used = fill = 0
        for where, (offset, count) in languages:  # the byte offset of its first string, and how many it has
            need(offset == fill and 0 < count <= len(strings) - used, "archive: a language does not follow the last")
            self.ledger.credit(where, struct.pack(">2I", offset, count), "menu.languages", "text")
            fill += sum(len(x) + 1 for x in strings[used : used + count])
            used += count
        need(used == len(strings), "archive: a string belongs to no language")
        self.ledger.credit(start, b"".join(x.encode("latin-1") + b"\0" for x in strings), "menu.strings", "text")

    def pages(self) -> None:
        fill = 0
        for index, (at, (offset, size, zero)) in enumerate(self.rows("page", PAGE)):
            name = f"menu.page.{index}"
            need(not zero and offset == fill, f"{name}: the page does not follow the one before it")
            fill += size
            self.ledger.credit(at, PAGE.pack(offset, size, zero), name, "page")
            start, body = self.part("node", offset, size)
            self.ledger.credit(start, page_nodes(body, offset, name), name, "page")

    def read(self) -> None:
        self.images()
        self.fonts()
        self.texts()
        self.pages()


def page_nodes(body: bytes, offset: int, name: str) -> bytes:
    """The nodes of a page read into the fields of their types and written back. They fill the page by their type sizes,
    the root comes first and alone, and each parent, next and child link is zero or another node of the page."""
    nodes: dict[int, tuple[int, tuple[float, ...]]] = {}
    at = 0
    while at < len(body):
        need(at + 16 <= len(body), f"{name}: a node is cut")
        kind = struct.unpack_from(">H", body, at + 14)[0]
        need(kind in NODES and (kind == 2) == (at == 0), f"{name}: node type {kind} at {at:#x}")
        need(at + NODES[kind].size <= len(body), f"{name}: a node is cut")
        nodes[at] = kind, NODES[kind].unpack_from(body, at)
        at += NODES[kind].size
    for _kind, fields in nodes.values():
        need(all(not x or x - offset in nodes for x in fields[:3]), f"{name}: a link leaves the page")
    return b"".join(NODES[kind].pack(*fields) for kind, fields in nodes.values())


def walk_archive(ledger: Ledger, base: int) -> int:
    """Credit the archive at `base` and give the offset where it ends."""
    archive = Archive(ledger, base)
    archive.read()
    return archive.end
