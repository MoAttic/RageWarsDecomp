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

Finds the index of the pixel format descriptor with the same flags, type and channel masks as the given format.

Behavior:

- Returns the table index of the pixel format that matches the given format, or reports no match.

Parameters:

- `format`: format to look up.

Returns: the matching table index, or 0 when none matches.

### Frontend_DecodeFormatColor

```c
static inline u32 Frontend_DecodeFormatColor(u32 value, Format *format);
```

Decodes a packed pixel of the given format into a 0xAARRGGBB colour using its channel masks and signed shifts.

Parameters:

- `value`: packed pixel value.
- `format`: format whose masks and shifts apply.

Returns: the colour as alpha, red, green and blue bytes.

### Frontend_EncodeFormatColor

```c
static inline u32 Frontend_EncodeFormatColor(u32 color, Format *format);
```

Encodes a 0xAARRGGBB colour into a packed pixel of the given format using its channel shifts and masks.

Parameters:

- `color`: colour as alpha, red, green and blue bytes.
- `format`: format whose shifts and masks apply.

Returns: the packed pixel value.

### Frontend_ConvertPixelFormat

```c
u32 Frontend_ConvertPixelFormat(u32 value, s32 from, s32 to);
```

Converts a packed pixel from one format of the descriptor table to another through the intermediate 0xAARRGGBB colour.

Behavior:

- Returns the same colour packed for the target format. Detail lost by a narrower target is not recovered.

Parameters:

- `value`: packed pixel in the source format.
- `from`: table index of the source format.
- `to`: table index of the destination format.

Returns: the packed pixel in the destination format.

### Frontend_ConfigureImageConversion

```c
void Frontend_ConfigureImageConversion(ImageDescriptor *destination, ImageDescriptor *source);
```

Resets the conversion state and, for each image given, selects its buffers, the pixel read or write hooks for its bit depth and index type, and its channel masks and shifts.

Behavior:

- Prepares the shared conversion state for a copy from the source image to the destination image. Later pixel reads and writes use the formats chosen here.

Parameters:

- `destination`: image that conversion writes to, or 0 to leave the destination cleared.
- `source`: image that conversion reads from, or 0 to leave the source cleared.

### Frontend_ClearOwnedImage

```c
void Frontend_ClearOwnedImage(int value);
```

Zeroes the 32-byte image record.

Behavior:

- Blanks the image record so it owns no pixel or palette data.

Parameters:

- `value`: address of the image record to clear.

### Frontend_ReleaseOwnedImageBuffers

```c
void Frontend_ReleaseOwnedImageBuffers(OwnedImage *res);
```

Frees the pixel buffer and the palette buffer the image owns, then clears the whole record.

Behavior:

- Frees the pixel and palette memory the image owns and leaves an empty record.

Parameters:

- `res`: image record to release.

### Frontend_ReturnImageZero

```c
int Frontend_ReturnImageZero(void);
```

Handler placeholder that reports false.

Behavior:

- Does nothing and returns false.

Returns: always zero.

### Frontend_CopyOwnedImage

```c
s32 Frontend_CopyOwnedImage(OwnedImage *dst, OwnedImage *src);
```

Releases what the destination image owns, then copies the source header, pixel data and palette into newly allocated buffers.

Behavior:

- Makes the destination an independent copy of the source image. Whatever the destination held before is freed first.

Parameters:

- `dst`: image that receives the copy.
- `src`: image that is copied.

Returns: 1 when an allocation fails, leaving the destination cleared, otherwise 0.

### Frontend_GetOwnedImageFormat

```c
u8 Frontend_GetOwnedImageFormat(u8 *record);
```

Reads the format byte at the start of an image record.

Behavior:

- Returns the format code of the image record.

Parameters:

- `record`: image record.

Returns: the first byte of the record.

### Frontend_GetImagePixelType

```c
s32 Frontend_GetImagePixelType(const void *imageRecord);
```

Looks up the pixel type of the image's format in the format table.

Behavior:

- Returns the pixel type that the image's format code stands for.

Parameters:

- `imageRecord`: image record whose first byte selects the format.

Returns: the type field of that table entry.

### Frontend_GetImageBitsPerPixel

```c
s32 Frontend_GetImageBitsPerPixel(u8 *record);
```

Looks up the bits per pixel of the image's format in the record value table.

Behavior:

- Returns how many bits one pixel of the image's format takes.

Parameters:

- `record`: image record whose first byte selects the format.

Returns: the table word for that format.

### Frontend_GetOwnedImageWidth

```c
s16 Frontend_GetOwnedImageWidth(s16 *record);
```

Reads the width of an image record.

Behavior:

- Returns the image width in pixels.

Parameters:

- `record`: image record.

Returns: the width field.

### Frontend_GetOwnedImageHeight

```c
s16 Frontend_GetOwnedImageHeight(s16 *record);
```

Reads the height of an image record.

Behavior:

- Returns the image height in pixels.

Parameters:

- `record`: image record.

Returns: the height field.

### Frontend_GetOwnedImageStride

```c
s16 Frontend_GetOwnedImageStride(s16 *record);
```

Reads the stride of an image record.

Behavior:

- Returns the distance between the starts of two pixel rows of the image.

Parameters:

- `record`: image record.

Returns: the stride field.

### Frontend_GetOwnedImageRowCount

```c
s16 Frontend_GetOwnedImageRowCount(s16 *record);
```

Reads the row count of an image record.

Behavior:

- Returns how many pixel rows the image stores.

Parameters:

- `record`: image record.

Returns: the row count field.

### Frontend_GetOwnedImagePaletteCount

```c
s16 Frontend_GetOwnedImagePaletteCount(s16 *record);
```

Reads the palette entry count of an image record.

Behavior:

- Returns how many colours the image palette holds.

Parameters:

- `record`: image record.

Returns: the palette entries field.

### Frontend_GetImagePaletteByteCount

```c
int Frontend_GetImagePaletteByteCount(int *value);
```

Reads the palette size in bytes from an image header.

Behavior:

- Returns the size of the image palette in bytes.

Parameters:

- `value`: image header words.

Returns: the fifth word, the palette byte count.

### Frontend_GetImagePixelByteCount

```c
int Frontend_GetImagePixelByteCount(int *value);
```

Reads the pixel data size in bytes from an image header.

Behavior:

- Returns the size of the image pixel data in bytes.

Parameters:

- `value`: image header words.

Returns: the fourth word, the pixel byte count.

### Frontend_GetOwnedImagePixels

```c
s32 Frontend_GetOwnedImagePixels(s32 *record);
```

Reads the pixel buffer address of an image record.

Behavior:

- Returns the address of the image's pixel data.

Parameters:

- `record`: image record.

Returns: the pixels field as an integer.

### Frontend_GetOwnedImagePalette

```c
s32 Frontend_GetOwnedImagePalette(s32 *record);
```

Reads the palette buffer address of an image record.

Behavior:

- Returns the address of the image's palette data.

Parameters:

- `record`: image record.

Returns: the palette field as an integer.

### Frontend_HasOwnedImagePalette

```c
int Frontend_HasOwnedImagePalette(void *object);
```

Tests whether an image record has palette entries.

Behavior:

- Returns nonzero when the image carries a palette.

Parameters:

- `object`: image record.

Returns: nonzero when the palette count is above zero.

### Frontend_HasImageFormatMaskComponent

```c
s32 Frontend_HasImageFormatMaskComponent(u8 *record);
```

Tests the first channel flag of the image's format in the format flag table.

Behavior:

- Returns nonzero when the image's format has the first channel flag set.

Parameters:

- `record`: image record whose first byte selects the format.

Returns: nonzero when that flag is set.

### Frontend_OwnsImagePalette

```c
u8 Frontend_OwnsImagePalette(u8 *record);
```

Reads the palette ownership flag of an image record.

Behavior:

- Returns nonzero when the image is responsible for freeing its palette.

Parameters:

- `record`: image record.

Returns: 1 when the image owns its palette, otherwise 0.

### Frontend_OwnsImagePixels

```c
u8 Frontend_OwnsImagePixels(u8 *record);
```

Reads the pixel ownership flag of an image record.

Behavior:

- Returns nonzero when the image is responsible for freeing its pixel data.

Parameters:

- `record`: image record.

Returns: 1 when the image owns its pixel data, otherwise 0.

### Frontend_ConfigureOwnedImage

```c
void Frontend_ConfigureOwnedImage(struct Config *out, int type, short x, short y, int a, int b, int enable1, int d, int e, int enable2, int f, int g, int last);
```

Fills an image configuration record from the given fields and sets its ownership flags from the two enable arguments.

Behavior:

- Describes an image in the configuration record and marks which of its buffers the image will own.

Parameters:

- `out`: configuration record to fill.
- `type`: image type.
- `x`: horizontal size or position.
- `y`: vertical size or position.
- `a`: first image parameter.
- `b`: second image parameter.
- `enable1`: nonzero sets flag 1.
- `d`: third image parameter.
- `e`: fourth image parameter, stored in the g field.
- `enable2`: nonzero sets flag 2.
- `f`: fifth image parameter, stored in the e field.
- `g`: sixth image parameter, stored in the f field.
- `last`: final image parameter.

### Frontend_GetPixelFormatDescriptor

```c
void Frontend_GetPixelFormatDescriptor(s32 index, struct Format *out);
```

Copies a descriptor from the pixel format table.

Behavior:

- Copies the descriptor of one pixel format out of the format table.

Parameters:

- `index`: table index of the format.
- `out`: receives the descriptor.

### Frontend_ReadSourcePixelColor

```c
u32 Frontend_ReadSourcePixelColor(s32 x, s32 y);
```

Reads the pixel at the given position of the source image and returns it as a 0xAARRGGBB colour, using full alpha when the format has no alpha mask.

Behavior:

- Returns the colour of a source pixel as 0xAARRGGBB. Formats without alpha read as fully opaque.

Parameters:

- `x`: column of the pixel.
- `y`: row of the pixel.

Returns: the decoded colour.

### Frontend_ReadSourcePixelIndex

```c
s32 Frontend_ReadSourcePixelIndex(s32 x, s32 y);
```

Sets the source read offset to the given position and returns the palette index the format's index reader produces.

Behavior:

- Returns the palette index stored at a source pixel.

Parameters:

- `x`: column of the pixel.
- `y`: row of the pixel.

Returns: the pixel's index value.

### Frontend_ReadSourceColorEntry

```c
u32 Frontend_ReadSourceColorEntry(s32 index);
```

Reads a palette or colour entry through the source colour hook and returns it as a 0xAARRGGBB colour, using full alpha when the format has no alpha mask.

Behavior:

- Returns one source palette entry as 0xAARRGGBB. Formats without alpha read as fully opaque.

Parameters:

- `index`: entry index to fetch.

Returns: the decoded colour.

### Frontend_WriteDestinationPixelColor

```c
void Frontend_WriteDestinationPixelColor(s32 x, s32 y, u32 color);
```

Encodes a colour for the destination format and writes it to the pixel at the given position through the format's store hook.

Behavior:

- Writes a 0xAARRGGBB colour into a destination pixel, packed in the destination format.

Parameters:

- `x`: column of the pixel.
- `y`: row of the pixel.
- `color`: colour as alpha, red, green and blue bytes.

### Frontend_WriteDestinationPixelIndex

```c
void Frontend_WriteDestinationPixelIndex(s32 x, s32 y, s32 value);
```

Stores a palette index at the given position of the destination image through the format's index writer.

Behavior:

- Writes a palette index into a destination pixel.

Parameters:

- `x`: column of the pixel.
- `y`: row of the pixel.
- `value`: index to store.

### Frontend_WriteDestinationColorEntry

```c
void Frontend_WriteDestinationColorEntry(s32 index, u32 color);
```

Encodes a colour for the destination format and writes it to the given colour entry through the store hook.

Behavior:

- Writes a 0xAARRGGBB colour into one destination palette entry, packed in the destination format.

Parameters:

- `index`: entry index to write.
- `color`: colour as alpha, red, green and blue bytes.

### Frontend_EncodePixelColor

```c
u32 Frontend_EncodePixelColor(u32 color, s32 format);
```

Encodes a 0xAARRGGBB colour into the packed form of a table format.

Behavior:

- Packs a 0xAARRGGBB colour into the layout of the chosen table format.

Parameters:

- `color`: colour as alpha, red, green and blue bytes.
- `format`: table index of the target format.

Returns: the packed pixel value.

### Frontend_DecodePixelColor

```c
u32 Frontend_DecodePixelColor(u32 value, s32 format);
```

Decodes a packed pixel of a table format into a 0xAARRGGBB colour.

Behavior:

- Unpacks a pixel of the chosen table format into a 0xAARRGGBB colour.

Parameters:

- `value`: packed pixel value.
- `format`: table index of the pixel's format.

Returns: the decoded colour.

### Frontend_ReadSourceHalfwordPixel

```c
void Frontend_ReadSourceHalfwordPixel(void);
```

Loads the 16-bit source colour at the current colour index into the encoded colour register.

Behavior:

- Fetches the 16 bit source colour at the current colour index for the conversion in progress.

### Frontend_ReadSourceWordPixel

```c
void Frontend_ReadSourceWordPixel(void);
```

Loads the 32-bit source colour at the current colour index into the encoded colour register.

Behavior:

- Fetches the 32 bit source colour at the current colour index for the conversion in progress.

### Frontend_ReadSourceThreeBytePixel

```c
void Frontend_ReadSourceThreeBytePixel(void);
```

Loads the packed 24-bit source colour at the current colour index into the encoded colour register.

Behavior:

- Fetches the packed 24 bit source colour at the current colour index for the conversion in progress.

### Frontend_WriteDestinationHalfwordPixel

```c
void Frontend_WriteDestinationHalfwordPixel(void);
```

Stores the encoded colour as a 16-bit pixel at the current destination colour index.

Behavior:

- Stores the converted colour as a 16 bit pixel at the destination colour index.

### Frontend_WriteDestinationWordPixel

```c
void Frontend_WriteDestinationWordPixel(void);
```

Stores the encoded colour as a 32-bit pixel at the current destination colour index.

Behavior:

- Stores the converted colour as a 32 bit pixel at the destination colour index.

### Frontend_WriteDestinationThreeBytePixel

```c
void Frontend_WriteDestinationThreeBytePixel(void);
```

Stores the three colour bytes as a packed 24-bit pixel at the current destination colour index.

Behavior:

- Stores the converted colour as a packed 24 bit pixel at the destination colour index.

### Frontend_ReadSourceByteIndex

```c
void Frontend_ReadSourceByteIndex(void);
```

Loads the byte at the source pixel offset into both the source pixel index and colour index.

Behavior:

- Reads a one byte palette index from the source and uses it as both the pixel index and the colour index.

### Frontend_ReadSourceNibbleIndex

```c
void Frontend_ReadSourceNibbleIndex(void);
```

Loads the 4-bit index at the source pixel offset, high nibble first, into both the source pixel index and colour index.

Behavior:

- Reads a four bit palette index from the source, high nibble first, and uses it as both the pixel index and the colour index.

### Frontend_UseHalfwordPixelOffset

```c
void Frontend_UseHalfwordPixelOffset(void);
```

Uses the source pixel offset itself as both the pixel index and colour index.

Behavior:

- Treats the source pixel offset as the pixel index and the colour index, for formats that store colour directly.

### Frontend_UseThreeBytePixelOffset

```c
void Frontend_UseThreeBytePixelOffset(void);
```

Uses the source pixel offset itself as both the pixel index and colour index.

Behavior:

- Treats the source pixel offset as the pixel index and the colour index, for formats that store colour directly.

### Frontend_UseWordPixelOffset

```c
void Frontend_UseWordPixelOffset(void);
```

Uses the source pixel offset itself as both the pixel index and colour index.

Behavior:

- Treats the source pixel offset as the pixel index and the colour index, for formats that store colour directly.

### Frontend_WriteDestinationByteIndex

```c
void Frontend_WriteDestinationByteIndex(void);
```

Stores the destination pixel index as a byte at the destination pixel offset.

Behavior:

- Stores the destination palette index as one byte at the destination pixel.

### Frontend_WriteDestinationNibbleIndex

```c
void Frontend_WriteDestinationNibbleIndex(void);
```

Stores the destination pixel index as a 4-bit value at the destination pixel offset, high nibble first.

Behavior:

- Stores the destination palette index as a four bit value at the destination pixel, high nibble first.

---

## Related

- Uses: [resmgr_string_memory](../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
