#ifndef FRONTEND_IMAGE_H
#define FRONTEND_IMAGE_H
#include "Common/format.h"
#include "Common/runtime_declarations.h"
#include "Frontend/layout.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct Config;
struct Format;
struct OwnedImage;

extern int Frontend_HasOwnedImagePalette(void *object);
extern void Frontend_GetPixelFormatDescriptor(s32 index, struct Format *out);
extern s32 Frontend_GetOwnedImagePixels(s32 *record);
extern s32 Frontend_GetOwnedImagePalette(s32 *record);
extern u8 Frontend_OwnsImagePixels(u8 *record);
extern u8 Frontend_OwnsImagePalette(u8 *record);
extern s32 Frontend_HasImageFormatMaskComponent(u8 *);
extern void Frontend_ConfigureOwnedImage(struct Config *out, int type, short x, short y, int a, int b, int enable1, int d, int e, int enable2, int f, int g, int last);
extern s16 Frontend_GetOwnedImageRowCount(s16 *record);
extern s16 Frontend_GetOwnedImageHeight(s16 *record);
extern s32 Frontend_GetImageBitsPerPixel(u8 *record);
extern u8 Frontend_GetOwnedImageFormat(u8 *record);
extern s16 Frontend_GetOwnedImageStride(s16 *record);
extern s16 Frontend_GetOwnedImagePaletteCount(s16 *record);
extern u32 Frontend_ConvertPixelFormat(u32 value, s32 from, s32 to);
extern s16 Frontend_GetOwnedImageWidth(s16 *record);
extern s32 Frontend_CopyOwnedImage(struct OwnedImage*dst, struct OwnedImage*src);
void Frontend_ClearOwnedImage(int value);
void Frontend_ReleaseOwnedImageBuffers(struct OwnedImage *res);
extern s32 Frontend_GetImagePixelType(const void *imageRecord);
extern int Frontend_GetImagePaletteByteCount(int *value);
extern int Frontend_GetImagePixelByteCount(int *value);
s32 Frontend_FindPixelFormat(Format *format);
void Frontend_ConfigureImageConversion(ImageDescriptor *destination, ImageDescriptor *source);
int Frontend_ReturnImageZero(void);
u32 Frontend_ReadSourcePixelColor(s32 x, s32 y);
s32 Frontend_ReadSourcePixelIndex(s32 x, s32 y);
u32 Frontend_ReadSourceColorEntry(s32 index);
void Frontend_WriteDestinationPixelColor(s32 x, s32 y, u32 color);
void Frontend_WriteDestinationPixelIndex(s32 x, s32 y, s32 value);
void Frontend_WriteDestinationColorEntry(s32 index, u32 color);
u32 Frontend_EncodePixelColor(u32 color, s32 format);
u32 Frontend_DecodePixelColor(u32 value, s32 format);
void Frontend_ReadSourceHalfwordPixel(void);
void Frontend_ReadSourceWordPixel(void);
void Frontend_ReadSourceThreeBytePixel(void);
void Frontend_WriteDestinationHalfwordPixel(void);
void Frontend_WriteDestinationWordPixel(void);
void Frontend_WriteDestinationThreeBytePixel(void);
void Frontend_ReadSourceByteIndex(void);
void Frontend_ReadSourceNibbleIndex(void);
void Frontend_UseHalfwordPixelOffset(void);
void Frontend_UseThreeBytePixelOffset(void);
void Frontend_UseWordPixelOffset(void);
void Frontend_WriteDestinationByteIndex(void);
void Frontend_WriteDestinationNibbleIndex(void);

#endif
