<!-- cakeunbake:generated, do not edit by hand -->

[Prev](layout.md) | [Up](../../Home.md) | [Next](player_menu_records.md)

# node_layouts

Source: `Include/Frontend/node_layouts.h`

## Data

### struct NodeTexture

```c
struct NodeTexture
```

The 0x20 byte texture block embedded in a texture slot.

Behavior:

- Reserves the texture data that a texture slot hands to the renderer.

### struct TextureSlot

```c
struct TextureSlot
```

One loaded texture slot with its use stamp, flags and texture block.

Behavior:

- Records a texture a screen has loaded and when it was last used, so the bank can reuse the oldest slot.

### struct Tile

```c
struct Tile
```

One tile of a bank image with its data offset, format, size and width.

Behavior:

- Locates the pixels of one tile inside the bank image data.

### struct BankImage

```c
struct BankImage
```

The header of one bank image with its depth, metadata, base and size.

Behavior:

- Describes where one image of a node bank sits and how large it is, which the loader reads before it loads tiles.

### struct NodeBank

```c
struct NodeBank
```

A node bank holding 96 tiles and their data offsets, the texture slots and lists of each pass, and the current image.

Behavior:

- Tracks the tiles and textures a node screen has loaded, so the node code can load, hold and release them as passes draw.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [node](../../Source/Frontend/node.md)
- Related Blobs: none
