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

Copies image src into dst when they differ, then fixes the pixel rows of dst through Image_SwizzleImage when the image is large enough to need the G_LOADBLOCK row swap.

Behavior:

- Leaves dst holding the pixels of src with its rows fixed for texture memory when the image is large enough to need it. Always reports zero.

Parameters:

- `dst`: the destination image, which also receives the row fix
- `src`: the source image, or the same image as dst for an in place fix

Returns: always zero

Note: A paletted image is fixed above 0x800 bytes of pixels and a true color image above 0x1000 bytes. The two limits match the 4096 byte texture memory, which a palette shares with the pixels.

### Smp_SetImageStateWord

```c
void Smp_SetImageStateWord(int value);
```

Sets the switch that lets Image_SwizzleImage rewrite pixel rows.

Behavior:

- Turns the pixel row fix on or off for the images copied afterwards.

Parameters:

- `value`: nonzero enables the row fix and zero disables it

---

## Related

- Uses: [teammenu](../../Include/Menu/teammenu.md), [fx](../fx.md)
- Used By: none
- Related Blobs: none
