#ifndef COMMON_ARCHIVE_CHUNK_IMAGES_H
#define COMMON_ARCHIVE_CHUNK_IMAGES_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/runtime_declarations.h"
typedef struct TimerFrontendUpdateImageReleaseTimers TimerFrontendUpdateImageReleaseTimers;

extern void Node_SkipResourceOperation(void);

struct ArchiveTextureEntry;
typedef struct ArchiveTextureEntry ArchiveTextureEntry;

struct TimerFrontendUpdateImageReleaseTimers;
/**
 * @behavior Timer record of the frontend image release update. Holds the owner id and the remaining delay.
 */
struct TimerFrontendUpdateImageReleaseTimers {
    /** Id of the texture that owns the timer. @behavior Release MUST act on this texture. */
    s32 owner;
    /** Remaining delay. @behavior The image MUST NOT be released while it is positive. */
    s16 delay;
};
struct ArchiveImageReleasePool;
struct _sm_texture_element;
/**
 * @behavior The texture part of the open menu resource: texture count, texture records, chroma keys and use timers.
 */
struct ArchiveImageReleasePool {
    /** Number of textures. @behavior Texture indices MUST be below it. */
    s16 count;
    /** Texture records of the resource. @behavior MUST hold count records. */
    struct _sm_texture_element *resources;
    /** Chroma key table word, which follows the texture records. @behavior It MUST keep the layout of t_resource. */
    s32 timerCount;
    /** Use timers of the textures. @behavior MUST be indexed by texture. */
    struct TimerFrontendUpdateImageReleaseTimers *timers;
};

struct TextSpriteGlyphKey;

struct UiWidget;

extern s32 Node_GetFirstResourceScreen(void);

extern s16 Node_GetTextureEntryHeight(s32 index);

struct _sm_font;
struct ArchiveFontRecord;
struct PoolFrontendReleaseActiveChunkImages;
/**
 * @behavior The font part of the open menu resource: font count, font table records and open fonts.
 */
struct PoolFrontendReleaseActiveChunkImages {
    /** Number of fonts. @behavior Font indices MUST be below it. */
    s16 count;
    /** Font table records read from the archive. @behavior Each open font MUST point into it. */
    struct ArchiveFontRecord *fontTable;
    /** Open fonts. @behavior MUST hold count fonts. */
    struct _sm_font *entries;
};
extern struct PoolFrontendReleaseActiveChunkImages g_frontendResourceFontCount;

struct Style;
/**
 * @behavior Widget style. Holds horizontal and vertical scale factors and five style values.
 */
struct Style {
    /** Horizontal scale. @behavior Offsets drawn with the style MUST be multiplied by it. */
    f32 scaleX;
    /** Vertical scale. @behavior Offsets drawn with the style MUST be multiplied by it. */
    f32 scaleY;
    /** Style values. @behavior Draw code MUST receive them unchanged. */
    s32 v[5];
};

struct UiWidget;
/**
 * @behavior A widget as the resource loader and relocation code see it: links, id, type, transform and data words.
 */
struct UiWidget {
    /** Parent link word. @behavior Relocation MUST rebase it, or clear it on an empty type 2 widget. */
    s32 name;
    /** Next sibling. @behavior MAY be null. */
    struct UiWidget *next;
    /** First child. @behavior MAY be null. */
    struct UiWidget *children;
    /** Resource id of the widget. @behavior Lookups MUST match it. */
    s16 id;
    /** Widget type. @behavior Relocation MUST treat the data words by it. */
    u16 type;
    /** Opacity of the widget, 0 to 255. @behavior Drawing MUST apply it. */
    u8 alpha;
    /** Widget flags. @behavior Bit 0x10 MUST mark data words that hold addresses. */
    u16 flags;
    /** Horizontal position inside the parent. @behavior Layout MUST add the parent position. */
    s16 x;
    /** Vertical position inside the parent. @behavior Layout MUST add the parent position. */
    s16 y;
    /** Width of the bounds. @behavior Bounds MUST use it. */
    s16 width;
    /** Height of the bounds. @behavior Bounds MUST use it. */
    s16 height;
    /** Horizontal draw offset. @behavior Drawing MUST add it. */
    s16 offsetX;
    /** Vertical draw offset. @behavior Drawing MUST add it. */
    s16 offsetY;
    /** Horizontal draw scale. @behavior Children MUST inherit it. */
    f32 scaleX;
    /** Vertical draw scale. @behavior Children MUST inherit it. */
    f32 scaleY;
    /** Scale switch word of the widget record. @behavior It MUST keep the layout of struct Widget. */
    s32 scaled;
    /** Data words of the widget, by type. @behavior Flag 0x10 MUST make nonzero words relocatable addresses. */
    s32 words[4];
    /** Screen the default select action opens. @behavior Zero MUST mean none. */
    s32 linkedScreen;
    /** Event handler of the widget itself. @behavior MAY be null. */
    void *handler;
    /** Per type word after the common record. @behavior Type 2 widgets MUST hold an address or zero here. */
    s32 extra;
};

extern s16 Node_GetResourceScreenCount(void);

struct ArchiveTextureEntry;
/**
 * @behavior Texture entry of an archive. Holds the image handle, flags, bit depth, width, height, palette count and pixel and palette offsets.
 */
struct ArchiveTextureEntry {
    /** Image handle of the loaded texture. @behavior MUST be used only while the loaded flag is set. */
    s32 imageHandle;
    /** Load state bits. @behavior Bit 0 MUST be set while the image is loaded. */
    s32 flags;
    /** Pixel depth: 4, 8, 16, 24 or 32. @behavior Row stride MUST be computed from it. */
    s16 bitsPerPixel;
    /** Width in pixels. @behavior MUST match the pixel data. */
    s16 width;
    /** Height in pixels. @behavior MUST match the pixel data. */
    s16 height;
    /** Palette entry count. @behavior Zero MUST mean no palette. */
    s16 paletteCount;
    /** Texture option bits of the archive record. @behavior MUST keep the archive layout. */
    u16 textureFlags;
    /** Texture page of the archive record. @behavior MUST keep the archive layout. */
    s16 texturePage;
    /** Offset of the pixels in the texture data. @behavior Loading MUST seek from the texture data start. */
    s32 pixelOffset;
    /** Offset of the palette in the texture data. @behavior Loading MUST seek from the texture data start. */
    s32 paletteOffset;
};

struct UiWidget;
typedef struct UiWidget UiWidget;

struct FileHeader;
typedef struct FileHeader FileHeader;

/**
 * @behavior The open menu resource seen from its file name onward: name, open flag, file header, texture count and texture records.
 */
struct FileHeader {
    /** File name of the resource archive. @behavior Stream opens MUST use it. */
    char name[512];
    /** Nonzero once the resource is set up. @behavior It MUST keep the layout of t_resource. */
    s32 init;
    /** The 21 words of the archive file header, laid out as t_res_header. @behavior Table offsets MUST be taken from them. */
    s32 headerWords[21];
    /** Number of textures. @behavior Texture indices MUST be below it. */
    s16 textureCount;
    /** Texture records of the resource. @behavior MUST hold textureCount records. */
    struct ArchiveTextureEntry *textureEntries;
};

struct Pair2C;

extern s16 Node_GetTextureEntryWidth(s32 index);

struct Style;
typedef struct Style Style;

struct ArchiveImageReleasePool;
typedef struct ArchiveImageReleasePool ArchiveImageReleasePool;

struct FrontendTextureTimerEntry;

struct PoolFrontendReleaseActiveChunkImages;
typedef struct PoolFrontendReleaseActiveChunkImages PoolFrontendReleaseActiveChunkImages;

struct UiWidget;

extern s32 Node_GetTextureChromaKey(s32 index);

struct ArchiveFontRecord;
struct FrontendTextureTimerEntry;
#endif
