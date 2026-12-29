<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game.md) | [Up](../../Home.md) | [Next](join.md)

# image

Source: `Source/Frontend/image.c`

## Data

None.

## Functions

### Frontend_FindPixelFormat

```c
s32 Frontend_FindPixelFormat(Format *format);
```

Maps a format description back to its index in the pixel format table.

Behavior:

- Searches the 36 table entries for equal indexed flag, type and four channel masks. Changes nothing.

Parameters:

- `format`: description to look up. Its bit count and shifts are not compared.

Returns: the first matching index, or 0 when nothing matches.

Note: A miss cannot be told apart from a match on entry 0.

### Frontend_DecodeFormatColor

```c
static inline u32 Frontend_DecodeFormatColor(u32 value, Format *format);
```

Expands a packed pixel into 0xAARRGGBB using a format's channel layout.

Behavior:

- Masks each channel and shifts it into place, shifting left for a negative shift. Changes nothing.

Parameters:

- `value`: packed pixel.
- `format`: channel masks and shifts in red, green, blue, alpha order.

Returns: the colour, with alpha 0 when the format has no alpha mask.

### Frontend_EncodeFormatColor

```c
static inline u32 Frontend_EncodeFormatColor(u32 color, Format *format);
```

Packs a 0xAARRGGBB colour into a format's channel layout.

Behavior:

- Shifts each channel, to the right for a negative shift, and masks it. Changes nothing.

Parameters:

- `color`: colour as 0xAARRGGBB.
- `format`: channel masks and shifts in red, green, blue, alpha order.

Returns: the packed pixel value.

### Frontend_ConvertPixelFormat

```c
u32 Frontend_ConvertPixelFormat(u32 value, s32 from, s32 to);
```

Re-packs one pixel from one table format into another.

Behavior:

- Decodes to 0xAARRGGBB and encodes again. Changes nothing.

Parameters:

- `value`: packed pixel in the source format.
- `from`: source index in the pixel format table, which MUST be valid.
- `to`: destination index in the pixel format table, which MUST be valid.

Returns: the pixel in the destination format.

Note: A source without an alpha mask yields alpha 0, unlike the source pixel readers, which treat it as opaque.

### Frontend_ConfigureImageConversion

```c
void Frontend_ConfigureImageConversion(ImageDescriptor *destination, ImageDescriptor *source);
```

Pointer hazard: A colour depth other than 16, 24 or 32 bits leaves the colour hook null, as does an unhandled type for the index hook. Destination index writes need an index type of 4 or 8.

Selects the images and pixel access routines that later pixel reads and writes use.

Behavior:

- Clears all conversion globals, then for each image copies its format descriptor, picks its colour and index buffers, installs the colour and index hooks and stores its channel masks and shifts. An indexed format reads colours from the palette and indices from the pixels.

Invariants:

- Both images MUST stay alive while the pixel accessors are in use.

Parameters:

- `destination`: image to be written, or 0 to leave that side cleared.
- `source`: image to be read, or 0 to leave that side cleared.

### Frontend_ClearOwnedImage

```c
void Frontend_ClearOwnedImage(int value);
```

Pointer hazard: Buffers the record owned before are leaked. Use Frontend_ReleaseOwnedImageBuffers for a live image.

Initialises an image record to own nothing.

Behavior:

- Zeroes 32 bytes at the address without freeing anything.

Parameters:

- `value`: address of the image record.

### Frontend_ReleaseOwnedImageBuffers

```c
void Frontend_ReleaseOwnedImageBuffers(OwnedImage *res);
```

Frees what an image owns and leaves it empty.

Behavior:

- Frees the pixels when flag 1 is set, frees the palette when flag 2 is set and the palette byte count is positive, then zeroes the 32-byte record.

Parameters:

- `res`: image record that MUST be initialised.

### Frontend_ReturnImageZero

```c
int Frontend_ReturnImageZero(void);
```

Placeholder that reports false.

Behavior:

- Has no effects.

Returns: always zero.

### Frontend_CopyOwnedImage

```c
s32 Frontend_CopyOwnedImage(OwnedImage *dst, OwnedImage *src);
```

Original bug: When the pixel allocation fails the destination is not cleared. It keeps the source palette pointer with the ownership flag set, so releasing it frees the source's palette.

Makes an image an independent, self-owning duplicate of another.

Behavior:

- Frees what the destination owns, copies the source record, marks the destination as owner, and duplicates the pixels and, when present, the palette into new allocations.

Parameters:

- `dst`: initialised image that receives the copy.
- `src`: image to copy. It MUST NOT be dst, whose buffers are freed first.

Returns: 1 when an allocation fails, otherwise 0.

Note: A palette allocation failure frees the new pixels and zeroes the destination.

### Frontend_GetOwnedImageFormat

```c
u8 Frontend_GetOwnedImageFormat(u8 *record);
```

Gets the format code of an image.

Behavior:

- Reads the first byte of the record.

Parameters:

- `record`: image record.

Returns: the index of its format in the pixel format table.

### Frontend_GetImagePixelType

```c
s32 Frontend_GetImagePixelType(const void *imageRecord);
```

Gets how the pixels of an image are typed.

Behavior:

- Reads the type word of the image's format descriptor.

Parameters:

- `imageRecord`: image record whose first byte is a valid format index.

Returns: the type value, such as 4 or 8 for indexed pixels and 16, 24 or 32 for direct colour.

### Frontend_GetImageBitsPerPixel

```c
s32 Frontend_GetImageBitsPerPixel(u8 *record);
```

Gets the colour depth of an image's format.

Behavior:

- Reads the bit count word of the format descriptor.

Parameters:

- `record`: image record whose first byte is a valid format index.

Returns: the bits of one colour entry of the format.

### Frontend_GetOwnedImageWidth

```c
s16 Frontend_GetOwnedImageWidth(s16 *record);
```

Reads the image record halfword at byte offset 2.

Behavior:

- Returns the field without changing the record.

Parameters:

- `record`: image record.

Returns: the field named width.

Note: Frontend_ConfigureOwnedImage stores the palette entry count in this field.

### Frontend_GetOwnedImageHeight

```c
s16 Frontend_GetOwnedImageHeight(s16 *record);
```

Reads the image record halfword at byte offset 4.

Behavior:

- Returns the field without changing the record.

Parameters:

- `record`: image record.

Returns: the field named height.

Note: Frontend_ConfigureOwnedImage stores the pixel width in this field.

### Frontend_GetOwnedImageStride

```c
s16 Frontend_GetOwnedImageStride(s16 *record);
```

Reads the image record halfword at byte offset 6.

Behavior:

- Returns the field without changing the record.

Parameters:

- `record`: image record.

Returns: the field named stride.

Note: Frontend_ConfigureOwnedImage stores the pixel height in this field.

### Frontend_GetOwnedImageRowCount

```c
s16 Frontend_GetOwnedImageRowCount(s16 *record);
```

Reads the image record halfword at byte offset 8.

Behavior:

- Returns the field without changing the record.

Parameters:

- `record`: image record.

Returns: the field named rowCount.

Note: Frontend_ConfigureOwnedImage stores the row stride in pixels in this field.

### Frontend_GetOwnedImagePaletteCount

```c
s16 Frontend_GetOwnedImagePaletteCount(s16 *record);
```

Reads the image record halfword at byte offset 10.

Behavior:

- Returns the field without changing the record.

Parameters:

- `record`: image record.

Returns: the field named paletteEntries.

Note: Frontend_ConfigureOwnedImage stores the number of pixel rows in this field.

### Frontend_GetImagePaletteByteCount

```c
int Frontend_GetImagePaletteByteCount(int *value);
```

Gets how large an image's palette is.

Behavior:

- Reads the fifth word of the record.

Parameters:

- `value`: image record viewed as words.

Returns: the palette size in bytes, zero when there is no palette.

### Frontend_GetImagePixelByteCount

```c
int Frontend_GetImagePixelByteCount(int *value);
```

Gets how large an image's pixel data is.

Behavior:

- Reads the fourth word of the record.

Parameters:

- `value`: image record viewed as words.

Returns: the pixel data size in bytes.

### Frontend_GetOwnedImagePixels

```c
s32 Frontend_GetOwnedImagePixels(s32 *record);
```

Gets the pixel data of an image.

Behavior:

- Returns the stored pointer. Ownership does not move.

Parameters:

- `record`: image record.

Returns: the pixel buffer address as an integer, zero when none.

### Frontend_GetOwnedImagePalette

```c
s32 Frontend_GetOwnedImagePalette(s32 *record);
```

Gets the palette of an image.

Behavior:

- Returns the stored pointer. Ownership does not move.

Parameters:

- `record`: image record.

Returns: the palette buffer address as an integer, zero when none.

### Frontend_HasOwnedImagePalette

```c
int Frontend_HasOwnedImagePalette(void *object);
```

Reports whether an image carries a palette.

Behavior:

- Tests the palette byte count. Changes nothing.

Parameters:

- `object`: image record.

Returns: 1 when the palette byte count is above zero, otherwise 0.

### Frontend_HasImageFormatMaskComponent

```c
s32 Frontend_HasImageFormatMaskComponent(u8 *record);
```

Reports whether an image's format has an alpha channel.

Behavior:

- Tests the alpha mask of the format descriptor. Changes nothing.

Parameters:

- `record`: image record whose first byte is a valid format index.

Returns: 1 when the alpha mask is nonzero, otherwise 0.

### Frontend_OwnsImagePalette

```c
u8 Frontend_OwnsImagePalette(u8 *record);
```

Reports whether releasing an image would free its palette.

Behavior:

- Tests bit 1 of the record's flag byte.

Parameters:

- `record`: image record.

Returns: 1 when the palette is owned, otherwise 0.

### Frontend_OwnsImagePixels

```c
u8 Frontend_OwnsImagePixels(u8 *record);
```

Reports whether releasing an image would free its pixels.

Behavior:

- Tests bit 0 of the record's flag byte.

Parameters:

- `record`: image record.

Returns: 1 when the pixel data is owned, otherwise 0.

### Frontend_ConfigureOwnedImage

```c
void Frontend_ConfigureOwnedImage(struct Config *out, int type, short x, short y, int a, int b, int enable1, int d, int e, int enable2, int f, int g, int last);
```

Describes existing pixel and palette buffers as an image record.

Behavior:

- Writes every field of the record from the arguments and builds the ownership flags. Allocates and copies nothing.

Parameters:

- `out`: record to fill.
- `type`: index of the format in the pixel format table.
- `x`: width in pixels.
- `y`: height in pixels.
- `a`: row stride in pixels.
- `b`: number of pixel rows.
- `enable1`: nonzero makes the record own the pixel buffer (flag 1).
- `d`: size of the pixel data in bytes.
- `e`: address of the pixel data, stored in the g field.
- `enable2`: nonzero makes the record own the palette (flag 2).
- `f`: size of the palette in bytes, stored in the e field.
- `g`: address of the palette, stored in the f field.
- `last`: number of palette entries.

### Frontend_GetPixelFormatDescriptor

```c
void Frontend_GetPixelFormatDescriptor(s32 index, struct Format *out);
```

Fetches the description of one pixel format.

Behavior:

- Copies the table entry into the output.

Parameters:

- `index`: entry in the pixel format table, which MUST be valid.
- `out`: receives the descriptor.

### Frontend_ReadSourcePixelColor

```c
u32 Frontend_ReadSourcePixelColor(s32 x, s32 y);
```

Reads a source pixel as a full 0xAARRGGBB colour, resolving palettes.

Behavior:

- Sets the source offset, runs the index and colour hooks and decodes the result. Overwrites the source offset, index and encoded colour globals.

Invariants:

- Frontend_ConfigureImageConversion MUST have been given a source image.

Parameters:

- `x`: column, 0 to the image stride less one.
- `y`: row, in pixels from the first row.

Returns: the colour, fully opaque when the format has no alpha mask.

### Frontend_ReadSourcePixelIndex

```c
s32 Frontend_ReadSourcePixelIndex(s32 x, s32 y);
```

Reads the raw index of a source pixel.

Behavior:

- Sets the source offset and runs the index hook, which updates the source pixel and colour index globals.

Invariants:

- Frontend_ConfigureImageConversion MUST have been given a source image.

Parameters:

- `x`: column in pixels.
- `y`: row in pixels.

Returns: the palette index for indexed formats, or the pixel offset for direct colour.

### Frontend_ReadSourceColorEntry

```c
u32 Frontend_ReadSourceColorEntry(s32 index);
```

Reads one entry of the source colour buffer as 0xAARRGGBB.

Behavior:

- Sets the source colour index, runs the colour hook and decodes the result.

Invariants:

- Frontend_ConfigureImageConversion MUST have been given a source image.

Parameters:

- `index`: palette entry, or pixel offset for direct colour.

Returns: the colour, fully opaque when the format has no alpha mask.

### Frontend_WriteDestinationPixelColor

```c
void Frontend_WriteDestinationPixelColor(s32 x, s32 y, u32 color);
```

Writes a colour into a destination pixel in the destination format.

Behavior:

- Packs the colour into the encoded colour global, sets the colour index to the pixel offset and runs the store hook.

Invariants:

- Frontend_ConfigureImageConversion MUST have been given a direct-colour destination image.

Parameters:

- `x`: column in pixels.
- `y`: row in pixels.
- `color`: colour as 0xAARRGGBB.

### Frontend_WriteDestinationPixelIndex

```c
void Frontend_WriteDestinationPixelIndex(s32 x, s32 y, s32 value);
```

Writes a palette index into a destination pixel.

Behavior:

- Sets the destination index and offset globals and runs the index writer.

Invariants:

- Frontend_ConfigureImageConversion MUST have been given a destination with 4 or 8 bit indices.

Parameters:

- `x`: column in pixels.
- `y`: row in pixels.
- `value`: palette index. The 4-bit writer keeps only its low nibble.

### Frontend_WriteDestinationColorEntry

```c
void Frontend_WriteDestinationColorEntry(s32 index, u32 color);
```

Writes a colour into one entry of the destination colour buffer.

Behavior:

- Packs the colour and runs the store hook at the given entry.

Invariants:

- Frontend_ConfigureImageConversion MUST have been given a destination image.

Parameters:

- `index`: palette entry, or pixel offset for direct colour.
- `color`: colour as 0xAARRGGBB.

### Frontend_EncodePixelColor

```c
u32 Frontend_EncodePixelColor(u32 color, s32 format);
```

Packs a colour for a format chosen by table index.

Behavior:

- Encodes without touching the conversion globals.

Parameters:

- `color`: colour as 0xAARRGGBB.
- `format`: valid index in the pixel format table.

Returns: the packed pixel value.

### Frontend_DecodePixelColor

```c
u32 Frontend_DecodePixelColor(u32 value, s32 format);
```

Unpacks a pixel of a format chosen by table index.

Behavior:

- Decodes without touching the conversion globals.

Parameters:

- `value`: packed pixel.
- `format`: valid index in the pixel format table.

Returns: the colour as 0xAARRGGBB, with alpha 0 when the format has no alpha mask.

### Frontend_ReadSourceHalfwordPixel

```c
void Frontend_ReadSourceHalfwordPixel(void);
```

Colour hook for 16-bit source data.

Behavior:

- Loads the halfword at the source colour index into the encoded source colour global.

### Frontend_ReadSourceWordPixel

```c
void Frontend_ReadSourceWordPixel(void);
```

Colour hook for 32-bit source data.

Behavior:

- Loads the word at the source colour index into the encoded source colour global.

### Frontend_ReadSourceThreeBytePixel

```c
void Frontend_ReadSourceThreeBytePixel(void);
```

Colour hook for packed 24-bit source data.

Behavior:

- Joins the three bytes at the source colour index, first byte highest, into the encoded source colour global.

### Frontend_WriteDestinationHalfwordPixel

```c
void Frontend_WriteDestinationHalfwordPixel(void);
```

Store hook for 16-bit destination data.

Behavior:

- Writes the low 16 bits of the encoded destination colour at the destination colour index.

### Frontend_WriteDestinationWordPixel

```c
void Frontend_WriteDestinationWordPixel(void);
```

Store hook for 32-bit destination data.

Behavior:

- Writes the encoded destination colour at the destination colour index.

### Frontend_WriteDestinationThreeBytePixel

```c
void Frontend_WriteDestinationThreeBytePixel(void);
```

Store hook for packed 24-bit destination data.

Behavior:

- Writes the high, middle and low colour bytes to the three bytes at the destination colour index.

### Frontend_ReadSourceByteIndex

```c
void Frontend_ReadSourceByteIndex(void);
```

Index hook for 8-bit palette indices.

Behavior:

- Reads the byte at the source pixel offset into both the source pixel index and colour index.

### Frontend_ReadSourceNibbleIndex

```c
void Frontend_ReadSourceNibbleIndex(void);
```

Index hook for 4-bit palette indices.

Behavior:

- Reads the nibble at the source pixel offset, high nibble first, into both the source pixel index and colour index.

### Frontend_UseHalfwordPixelOffset

```c
void Frontend_UseHalfwordPixelOffset(void);
```

Index hook for 16-bit direct colour, which needs no palette lookup.

Behavior:

- Copies the source pixel offset into both the source pixel index and colour index.

### Frontend_UseThreeBytePixelOffset

```c
void Frontend_UseThreeBytePixelOffset(void);
```

Index hook for 24-bit direct colour, which needs no palette lookup.

Behavior:

- Copies the source pixel offset into both the source pixel index and colour index.

### Frontend_UseWordPixelOffset

```c
void Frontend_UseWordPixelOffset(void);
```

Index hook for 32-bit direct colour, which needs no palette lookup.

Behavior:

- Copies the source pixel offset into both the source pixel index and colour index.

### Frontend_WriteDestinationByteIndex

```c
void Frontend_WriteDestinationByteIndex(void);
```

Index writer for 8-bit palette indices.

Behavior:

- Stores the low byte of the destination pixel index at the destination pixel offset.

### Frontend_WriteDestinationNibbleIndex

```c
void Frontend_WriteDestinationNibbleIndex(void);
```

Index writer for 4-bit palette indices.

Behavior:

- Replaces the nibble at the destination pixel offset, high nibble first, and keeps its neighbour.

---

## Related

- Uses: [layout](../../Include/Frontend/layout.md), [resmgr_string_memory](../../Include/Resmgr/resmgr_string_memory.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
