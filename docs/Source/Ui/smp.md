<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smos_screen_events.md) | [Up](../../Home.md) | [Next](Quag/E_SMem.md)

# smp

Source: `Source/Ui/smp.c`

## Data

None.

## Functions

### Smp_CopyAndSwizzleImage

```c
s32 Smp_CopyAndSwizzleImage(GameImage *dst, GameImage *src);
```

Copies an image and reorders its pixel rows for a block load when it is too large to be loaded otherwise.

Behavior:

- Copies src into dst when they differ, then calls Image_SwizzleImage on dst when it has a palette and more than 0x800 bytes of pixels, or no palette and more than 0x1000 bytes. Image_SwizzleImage does nothing while the swizzle switch is off.

Parameters:

- `dst`: Destination image; its rows are rewritten in place.
- `src`: Source image; may equal dst.

Returns: Always 0.

Note: The limits follow the 4096 byte texture memory, half of which holds the palette of a paletted texture.

### Smp_SetImageStateWord

```c
void Smp_SetImageStateWord(int value);
```

Enables or disables the pixel row swizzle of images.

Behavior:

- Writes g_imageSwizzleEnabled.

Parameters:

- `value`: Nonzero enables Image_SwizzleImage; 0 disables it.

---

## Related

- Uses: [layout](../../Include/Frontend/layout.md), [teammenu](../../Include/Menu/teammenu.md), [types](../../Include/types.md), [fx](../fx.md)
- Used By: none
- Related Blobs: none
