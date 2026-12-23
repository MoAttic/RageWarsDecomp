<!-- cakeunbake:generated, do not edit by hand -->

[Prev](handle_unlocked_level_selection_body.md) | [Up](../../Home.md) | [Next](join_layouts.md)

# image_and_display_command_views

Source: `Include/Menu/image_and_display_command_views.h`

## Data

### struct SwizzledImageView

```c
struct SwizzledImageView
```

Partial view of a swizzled image with its width and height and its pixel pointer at offset 0x18.

Behavior:

- Lets menu code read the size and pixels of an image that was swizzled for the display.

### struct Command

```c
struct Command
```

One display list command of two words.

Behavior:

- Holds a single graphics command that menu code writes into a display list.

### struct Vtx10

```c
struct Vtx10
```

A 16 byte display list vertex, read either with a colour or with a normal.

Behavior:

- Holds one vertex of a menu model in the form the display list loads.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](../Common/runtime_declarations.md), [types](../types.md)
- Used By: [combine](../../Source/Menu/Gfx/combine.md), [Source/Menu/Gfx/image](../../Source/Menu/Gfx/image.md)
- Related Blobs: none
