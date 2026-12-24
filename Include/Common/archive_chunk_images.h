#ifndef COMMON_ARCHIVE_CHUNK_IMAGES_H
#define COMMON_ARCHIVE_CHUNK_IMAGES_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/runtime_declarations.h"
typedef struct TimerFrontendUpdateImageReleaseTimers TimerFrontendUpdateImageReleaseTimers;
typedef struct ResourceFrontendUpdateImageReleaseTimers ResourceFrontendUpdateImageReleaseTimers;
typedef struct ArchiveOwnedImageEntry ArchiveOwnedImageEntry;


extern void Node_SkipResourceOperation(void);

struct ArchiveTextureEntry;
typedef struct ArchiveTextureEntry ArchiveTextureEntry;


struct ArchiveOwnedImageSlot;
/**
 * @behavior Image slot that records its owner. Holds the owner id, a flag half word and 32 bytes of slot data.
 */
struct ArchiveOwnedImageSlot {
    char pad0[4];
    s32 owner;
    u16 flags;
    char padA[2];
    char data[32];
};




struct ResourceFrontendUpdateImageReleaseTimers;
/**
 * @behavior Resource record visited by the frontend image release timer update. Holds a data pointer and a flag word.
 */
struct ResourceFrontendUpdateImageReleaseTimers {
    void *data;
    s32 flags;
    char pad8[0x14];
};
struct TimerFrontendUpdateImageReleaseTimers;
/**
 * @behavior Timer record of the frontend image release update. Holds the owner id and the remaining delay.
 */
struct TimerFrontendUpdateImageReleaseTimers {
    s32 owner;
    s16 delay;
};
struct ArchiveImageReleasePool;
struct ResourceFrontendUpdateImageReleaseTimers;
struct TimerFrontendUpdateImageReleaseTimers;
/**
 * @behavior Pool of pending image releases. Holds a resource array with its count and a timer array with its count.
 */
struct ArchiveImageReleasePool {
    s16 count;
    struct ResourceFrontendUpdateImageReleaseTimers *resources;
    s32 timerCount;
    struct TimerFrontendUpdateImageReleaseTimers *timers;
};

struct TextSpriteGlyphKey;






struct UiWidget;

extern s32 Node_GetFirstResourceScreen(void);


struct ButtonWidget;
typedef struct ButtonWidget ButtonWidget;






extern s16 Node_GetTextureEntryHeight(s32 index);

struct ArchiveOwnedImageEntry;
struct ArchiveOwnedImageSlot;
/**
 * @behavior Entry of loaded images with owned slots. Holds an active flag, 96 image buffers, the slot page array, the font record pointer and a reference count.
 */
struct ArchiveOwnedImageEntry {
    s32 active;
    char pad4[0x300];
    void *buffers[96];
    struct ArchiveOwnedImageSlot **pages;
    char pad488[4];
    struct ArchiveFontRecord *def;
    unsigned char refCount;
    char pad491[0xB];
};
struct ArchiveOwnedImageEntry;
struct PoolFrontendReleaseActiveChunkImages;
/**
 * @behavior Pool of active image entries released by the frontend. Holds the entry count and the entry array pointer.
 */
struct PoolFrontendReleaseActiveChunkImages {
    s16 count;
    char pad2[6];
    struct ArchiveOwnedImageEntry *entries;
};
extern struct PoolFrontendReleaseActiveChunkImages g_frontendResourceFontCount;

struct Style;
/**
 * @behavior Widget style. Holds horizontal and vertical scale factors and five style values.
 */
struct Style {
    f32 scaleX;
    f32 scaleY;
    s32 v[5];
};

struct UiWidget;
/**
 * @behavior Node of the user interface widget tree. Holds the name, sibling and child links, type, flags and four value words.
 */
struct UiWidget {
    s32 name;
    struct UiWidget *next;
    struct UiWidget *children;
    char padC[2];
    u16 type;
    char pad10[2];
    u16 flags;
    char pad14[0x18];
    s32 words[4];
    char pad3C[8];
    s32 extra;
};

extern s16 Node_GetResourceScreenCount(void);

struct FileHeader;
typedef struct FileHeader FileHeader;

struct ArchiveTextureEntry;
/**
 * @behavior Texture entry of an archive. Holds the image handle, flags, bit depth, width, height, palette count and pixel and palette offsets.
 */
struct ArchiveTextureEntry {
    s32 imageHandle;
    s32 flags;
    s16 bitsPerPixel;
    s16 width;
    s16 height;
    s16 paletteCount;
    s32 reservedWord;
    s32 pixelOffset;
    s32 paletteOffset;
};

struct ArchiveTextureEntry;
struct FileHeader;
/**
 * @behavior Header of an archive file. Exposes the texture entry array pointer at offset 0x25C.
 */
struct FileHeader {
    char pad0[0x25C];
    struct ArchiveTextureEntry *textureEntries;
};

struct UiWidget;
typedef struct UiWidget UiWidget;

struct Pair2C;
/**
 * @behavior View of a record exposing two consecutive bytes at offset 0x2C.
 */
struct Pair2C {
    char pad[0x2C];
    u8 first;
    u8 second;
};

struct Pair2C;

extern s16 Node_GetTextureEntryWidth(s32 index);



struct ArchiveOwnedImageSlot;
typedef struct ArchiveOwnedImageSlot ArchiveOwnedImageSlot;

struct Style;
typedef struct Style Style;



struct ArchiveImageReleasePool;
typedef struct ArchiveImageReleasePool ArchiveImageReleasePool;

struct Pair14;
struct ButtonWidget;
/**
 * @behavior Button widget. Holds pointers to the normal, highlighted and pressed image pairs at offset 0x2C.
 */
struct ButtonWidget {
    char pad0[0x2C];
    struct Pair14 *normal;
    struct Pair14 *highlighted;
    struct Pair14 *pressed;
};

struct FrontendTextureTimerEntry;

struct PoolFrontendReleaseActiveChunkImages;
typedef struct PoolFrontendReleaseActiveChunkImages PoolFrontendReleaseActiveChunkImages;


struct UiWidget;

extern s32 Node_GetTextureChromaKey(s32 index);

struct ArchiveOwnedImageSlot;
struct ArchiveFontRecord;
struct FrontendTextureTimerEntry;
#endif
