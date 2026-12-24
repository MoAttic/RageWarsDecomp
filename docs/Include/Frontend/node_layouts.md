<!-- cakeunbake:generated, do not edit by hand -->

[Prev](layout.md) | [Up](../../Home.md) | [Next](player_menu_records.md)

# node_layouts

Source: `Include/Frontend/node_layouts.h`

## Data

### struct NodeTexture

```c
struct NodeTexture
```

The 0x20 byte image record of a glyph texture, as the image functions build and release it.

Behavior:

- Holds the format, size, palette and pixel data of one tile image, and callers MUST clear it before building into it.

### struct TextureSlot

```c
struct TextureSlot
```

One loaded glyph texture with its use stamp, flags and image record.

Behavior:

- Records a texture a screen has loaded and when it expires, so the bank can release it.

### struct Tile

```c
struct Tile
```

One glyph tile of a bank with its data offset and size.

Behavior:

- Locates the pixels of one tile inside the bank data. A tile with no format or size draws nothing.

### struct BankImage

```c
struct BankImage
```

The archive record of one bank with its palette size and data span.

Behavior:

- Tells the loader the pixel depth of a bank and where its pixel data sits in the archive.

### struct NodeBank

```c
struct NodeBank
```

A 0x49C byte bank of 96 glyph tiles with their data pointers, texture slots and colour lists per pass.

Behavior:

- Tracks the tiles and textures a font has loaded, so the node code can load, hold and release them as passes draw.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [node](../../Source/Frontend/node.md)
- Related Blobs: none
