#ifndef COMMON_ARCHIVE_CHUNK_IMAGES_H
#define COMMON_ARCHIVE_CHUNK_IMAGES_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/runtime_declarations.h"
struct ArchiveChunkImageSlot;
/**
 * @behavior Image slot of an archive chunk. Holds a flag half word and 32 bytes of slot data.
 */
struct ArchiveChunkImageSlot {
    char pad0[8];
    u16 flags;
    char padA[2];
    char data[32];
};

struct ArchiveChunkImageEntry;
struct ArchiveChunkImageSlot;
/**
 * @behavior Entry of loaded chunk images. Holds an active flag, 96 image buffers, the slot page array and the font record pointer.
 */
struct ArchiveChunkImageEntry {
    s32 active;
    char pad4[0x300];
    void *buffers[96];
    struct ArchiveChunkImageSlot **ns;
    char pad488[4];
    struct ArchiveFontRecord *def;
    char pad490[0xC];
};
struct ArchiveChunkImageEntry;
struct PoolFrontendReleaseChunkImages;
/**
 * @behavior Pool of chunk image entries released by the frontend. Holds the entry count and the entry array pointer.
 */
struct PoolFrontendReleaseChunkImages {
    s16 count;
    char pad2[6];
    struct ArchiveChunkImageEntry *entries;
};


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






struct WidgetRecordValueQuadView;
/**
 * @behavior View of a widget record exposing four 32 bit values at offset 0x2C.
 */
struct WidgetRecordValueQuadView {
    char pad[0x2C];
    s32 values[4];
};

extern s32 Node_GetFirstResourceScreen(void);

struct PoolFrontendReleaseChunkImages;
typedef struct PoolFrontendReleaseChunkImages PoolFrontendReleaseChunkImages;

struct ButtonWidget;
typedef struct ButtonWidget ButtonWidget;



struct ArchiveChunkImageSlot;
typedef struct ArchiveChunkImageSlot ArchiveChunkImageSlot;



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

struct FileState;
struct ArchiveTextureDataEntryView;
struct FrontendTextureTimerEntry;
struct ChunkFrontendEvictExpiredImages;
/**
 * @behavior State of an open archive file. Holds the stream handle, texture data offset, texture entries, timer resources, the image pool anchor and the chunk list.
 */
struct FileState {
    s32 streamHandle;
    char pad4[0x244];
    s32 textureDataOffset;
    char pad24C[0x10];
    s16 count;
    struct ArchiveTextureDataEntryView *entries;
    char pad264[4];
    struct FrontendTextureTimerEntry *resources;
    char imagePoolAnchor[4]; /* g_frontendResourceImagePool is addressed here. */
    s16 chunkCount;
    char pad272[6];
    struct ChunkFrontendEvictExpiredImages *chunks;
    char pad27C[0x28];
    s32 locked;
};

struct PoolFrontendReleaseActiveChunkImages;
typedef struct PoolFrontendReleaseActiveChunkImages PoolFrontendReleaseActiveChunkImages;

struct FileState;
typedef struct FileState FileState;

struct WidgetRecordValueQuadView;

extern s32 Node_GetTextureChromaKey(s32 index);

struct ChunkFrontendEvictExpiredImages;
struct ArchiveOwnedImageSlot;
struct ArchiveFontRecord;
/**
 * @behavior Chunk record checked when the frontend evicts expired images. Holds the active pointer, the slot page array, the font header and a live flag.
 */
struct ChunkFrontendEvictExpiredImages {
    void *active;
    char pad4[0x480];
    struct ArchiveOwnedImageSlot **slots;
    char pad488[4];
    struct ArchiveFontRecord *header;
    u8 live;
    char pad491[0xB];
};
struct ChunkFrontendEvictExpiredImages;
struct ArchiveTextureDataEntryView;
struct FrontendTextureTimerEntry;
#endif
