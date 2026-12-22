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

No docblock yet.

### Frontend_DecodeFormatColor

```c
static inline u32 Frontend_DecodeFormatColor(u32 value, Format *format);
```

No docblock yet.

### Frontend_EncodeFormatColor

```c
static inline u32 Frontend_EncodeFormatColor(u32 color, Format *format);
```

No docblock yet.

### Frontend_ConvertPixelFormat

```c
u32 Frontend_ConvertPixelFormat(u32 value, s32 from, s32 to);
```

No docblock yet.

### Frontend_ConfigureImageConversion

```c
void Frontend_ConfigureImageConversion(ImageDescriptor *destination, ImageDescriptor *source);
```

No docblock yet.

### Frontend_ClearOwnedImage

```c
void Frontend_ClearOwnedImage(int value);
```

No docblock yet.

### Frontend_ReleaseOwnedImageBuffers

```c
void Frontend_ReleaseOwnedImageBuffers(OwnedImage *res);
```

No docblock yet.

### Frontend_ReturnImageZero

```c
int Frontend_ReturnImageZero(void);
```

Report false.

### Frontend_CopyOwnedImage

```c
s32 Frontend_CopyOwnedImage(OwnedImage *dst, OwnedImage *src);
```

No docblock yet.

### Frontend_GetOwnedImageFormat

```c
u8 Frontend_GetOwnedImageFormat(u8 *record);
```

No docblock yet.

### Frontend_GetImagePixelType

```c
s32 Frontend_GetImagePixelType(const void *imageRecord);
```

No docblock yet.

### Frontend_GetImageBitsPerPixel

```c
s32 Frontend_GetImageBitsPerPixel(u8 *record);
```

No docblock yet.

### Frontend_GetOwnedImageWidth

```c
s16 Frontend_GetOwnedImageWidth(s16 *record);
```

No docblock yet.

### Frontend_GetOwnedImageHeight

```c
s16 Frontend_GetOwnedImageHeight(s16 *record);
```

No docblock yet.

### Frontend_GetOwnedImageStride

```c
s16 Frontend_GetOwnedImageStride(s16 *record);
```

No docblock yet.

### Frontend_GetOwnedImageRowCount

```c
s16 Frontend_GetOwnedImageRowCount(s16 *record);
```

No docblock yet.

### Frontend_GetOwnedImagePaletteCount

```c
s16 Frontend_GetOwnedImagePaletteCount(s16 *record);
```

No docblock yet.

### Frontend_GetImagePaletteByteCount

```c
int Frontend_GetImagePaletteByteCount(int *value);
```

No docblock yet.

### Frontend_GetImagePixelByteCount

```c
int Frontend_GetImagePixelByteCount(int *value);
```

No docblock yet.

### Frontend_GetOwnedImagePixels

```c
s32 Frontend_GetOwnedImagePixels(s32 *record);
```

No docblock yet.

### Frontend_GetOwnedImagePalette

```c
s32 Frontend_GetOwnedImagePalette(s32 *record);
```

No docblock yet.

### Frontend_HasOwnedImagePalette

```c
int Frontend_HasOwnedImagePalette(void *object);
```

No docblock yet.

### Frontend_HasImageFormatMaskComponent

```c
s32 Frontend_HasImageFormatMaskComponent(u8 *record);
```

No docblock yet.

### Frontend_OwnsImagePalette

```c
u8 Frontend_OwnsImagePalette(u8 *record);
```

No docblock yet.

### Frontend_OwnsImagePixels

```c
u8 Frontend_OwnsImagePixels(u8 *record);
```

No docblock yet.

### Frontend_ConfigureOwnedImage

```c
void Frontend_ConfigureOwnedImage(struct Config *out, int type, short x, short y, int a, int b, int enable1, int d, int e, int enable2, int f, int g, int last);
```

No docblock yet.

### Frontend_GetPixelFormatDescriptor

```c
void Frontend_GetPixelFormatDescriptor(s32 index, struct Format *out);
```

No docblock yet.

### Frontend_ReadSourcePixelColor

```c
u32 Frontend_ReadSourcePixelColor(s32 x, s32 y);
```

No docblock yet.

### Frontend_ReadSourcePixelIndex

```c
s32 Frontend_ReadSourcePixelIndex(s32 x, s32 y);
```

No docblock yet.

### Frontend_ReadSourceColorEntry

```c
u32 Frontend_ReadSourceColorEntry(s32 index);
```

No docblock yet.

### Frontend_WriteDestinationPixelColor

```c
void Frontend_WriteDestinationPixelColor(s32 x, s32 y, u32 color);
```

No docblock yet.

### Frontend_WriteDestinationPixelIndex

```c
void Frontend_WriteDestinationPixelIndex(s32 x, s32 y, s32 value);
```

No docblock yet.

### Frontend_WriteDestinationColorEntry

```c
void Frontend_WriteDestinationColorEntry(s32 index, u32 color);
```

No docblock yet.

### Frontend_EncodePixelColor

```c
u32 Frontend_EncodePixelColor(u32 color, s32 format);
```

No docblock yet.

### Frontend_DecodePixelColor

```c
u32 Frontend_DecodePixelColor(u32 value, s32 format);
```

No docblock yet.

### Frontend_ReadSourceHalfwordPixel

```c
void Frontend_ReadSourceHalfwordPixel(void);
```

No docblock yet.

### Frontend_ReadSourceWordPixel

```c
void Frontend_ReadSourceWordPixel(void);
```

No docblock yet.

### Frontend_ReadSourceThreeBytePixel

```c
void Frontend_ReadSourceThreeBytePixel(void);
```

No docblock yet.

### Frontend_WriteDestinationHalfwordPixel

```c
void Frontend_WriteDestinationHalfwordPixel(void);
```

No docblock yet.

### Frontend_WriteDestinationWordPixel

```c
void Frontend_WriteDestinationWordPixel(void);
```

No docblock yet.

### Frontend_WriteDestinationThreeBytePixel

```c
void Frontend_WriteDestinationThreeBytePixel(void);
```

No docblock yet.

### Frontend_ReadSourceByteIndex

```c
void Frontend_ReadSourceByteIndex(void);
```

No docblock yet.

### Frontend_ReadSourceNibbleIndex

```c
void Frontend_ReadSourceNibbleIndex(void);
```

No docblock yet.

### Frontend_UseHalfwordPixelOffset

```c
void Frontend_UseHalfwordPixelOffset(void);
```

No docblock yet.

### Frontend_UseThreeBytePixelOffset

```c
void Frontend_UseThreeBytePixelOffset(void);
```

No docblock yet.

### Frontend_UseWordPixelOffset

```c
void Frontend_UseWordPixelOffset(void);
```

No docblock yet.

### Frontend_WriteDestinationByteIndex

```c
void Frontend_WriteDestinationByteIndex(void);
```

No docblock yet.

### Frontend_WriteDestinationNibbleIndex

```c
void Frontend_WriteDestinationNibbleIndex(void);
```

No docblock yet.

---

## Related

- Uses: [resmgr_string_memory](../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
