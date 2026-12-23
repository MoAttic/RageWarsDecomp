#ifndef FRONTEND_ARCHIVEDATA_H
#define FRONTEND_ARCHIVEDATA_H
#include "Frontend/frontend.h"
#include "Common/texture.h"
#include "types.h"
#include "Common/active.h"
#include "Common/menu_screen_elements.h"
#include "Common/runtime_declarations.h"
#include "Frontend/layout.h"
#include "Frontend/results_player_panels.h"
#include "Common/menu_options_and_results.h"
#include "Common/pak_player_panel.h"
#include "Common/archive_chunk_images.h"
#include "Common/name.h"
#include "Common/resultsoptionsscreen.h"
struct ArchiveFontRecord;
struct ArchiveMapEntry;
struct ArchiveTextIndexEntry;
struct _sm_font;
struct t_char;
struct t_resource;
/* Records of the menu resource archive as they sit in memory after the archive header is read. */
/**
 * One entry of the resource map (g_frontendResourceScreens, 12 bytes): the entry's offset in the archive data
 * and size, and the buffer it was loaded into (0 while not loaded).
 * @behavior Locates one screen resource inside the menu archive and tracks the buffer holding it once the resource loader has read it in.
 */
typedef struct ArchiveMapEntry {
    s32 offset;
    s32 size;
    void *data;
} ArchiveMapEntry;
/**
 * One entry of the text index (the section table of the string archive, 8 bytes): where the
 * section of NUL-separated strings starts, relative to the archive base, and how many strings it holds.
 * @behavior Describes the string section of one language, so a text lookup knows where that language's strings begin and how many exist.
 */
typedef struct ArchiveTextIndexEntry {
    s32 start;
    s32 count;
} ArchiveTextIndexEntry;
/**
   One font record of the archive (32 bytes, read at ROM header word 2; three fonts): the glyph cell
   width, the count of bitmaps, and where the font's 0x60 glyph records and the bitmap sizes sit. The
   halfwords at 0xA, 0xC and 0x10 (spacing, line height) are read by Node_GetFontVerticalOffset, Node_GetFontLineHeight and
   Node_GetFontLetterSpacing; bytes 0..7, 0x12 and the word at 0x1C have no reader.
 * @behavior Gives the font metrics that text layout reads for one archive font, and where its glyph records and bitmap sizes sit.
 */
typedef struct ArchiveFontRecord {
    u8 header[8];
    s16 glyphWidth;
    s16 verticalOffset;
    s16 lineHeight;
    s16 bitmapCount;
    s16 letterSpacing;
    s16 reservedAfterSpacing;
    s32 glyphTableOffset;
    s32 bitmapSizesOffset;
    s32 reservedTrailer;
} ArchiveFontRecord;
/* Records of the menu resource file (original names from the debug type catalog). */
/**
 * One texture of the resource's texture table (28 bytes).
 * @behavior Describes one menu texture, its pixel format, size and where its image and palette data sit in the archive, plus the video memory image it was loaded into.
 */
typedef struct _sm_texture_element {
    struct OwnedImage *VramAddr;
    u32 SMFlags;
    s16 BitsPerPixel;
    s16 Width;
    s16 Height;
    s16 NClutColors;
    u16 Flags;
    s16 TPage;
    s32 ImageOffset;
    s32 ClutOffset;
} _sm_texture_element;

/* One glyph of a font (8 bytes). */

/**
 * One cached glyph image (44 bytes).
 * @behavior Holds a rendered glyph image of an open font together with its use timer, so the font can reuse or evict it.
 */
typedef struct t_char {
    s32 unusedGlyphWord;
    s32 CharTimer;
    u16 SMFlags;
    struct OwnedImage Vram;
} t_char;

/**
 * One open font (0x49C bytes): its 96 glyphs, their cached images per clut and its font table entry.
 * @behavior Represents a font that the menu resource has opened, giving text drawing the glyph records, glyph bitmaps and cached images it needs.
 */
typedef struct _sm_font {
    s32 Active;
    sm_font_char CharInfo[96];
    u8 *CharBits[96];
    struct t_char **Char;
    u8 **Clut;
    struct ArchiveFontRecord *TableEntry;
    u8 NumInUse;
    struct FrontendTextureTimerEntry FontTimer;
} _sm_font;

/**
 * The resource file header (0x54 bytes): where each table sits in the file and how long it is.
 * @behavior Gives the offset and length of every table in the menu resource file, which the resource loader reads once when it opens the archive.
 */
typedef struct t_res_header {
    s32 TextureTable;
    s32 TextureTableLen;
    s32 FontTable;
    s32 FontTableLen;
    s32 FontClutTable;
    s32 FontClutTableLen;
    s32 FontData;
    s32 FontDataLen;
    s32 LanguageTable;
    s32 LanguageTableLen;
    s32 StringTable;
    s32 StringTableLen;
    s32 ScreenTable;
    s32 ScreenTableLen;
    s32 ScreenData;
    s32 ScreenDataLen;
    s32 TextureData;
    s32 TextureDataLen;
    s32 CharData;
    s32 CharDataLen;
    s32 FirstScreen;
} t_res_header;

/**
 * The open menu resource (g_frontendResourceState, 0x2A8 bytes).
 * @behavior Holds the state of the open menu resource file, its header, textures, fonts, languages, strings and screens, and the reference counts that decide when a screen can be freed.
 */
typedef struct t_resource {
    s32 In;
    char Name[512];
    s32 Init;
    t_res_header Header;
    s16 NTextures;
    struct _sm_texture_element *Texture;
    u32 *ChromaKey;
    struct FrontendTextureTimerEntry *TexTimer;
    struct OwnedImage *VramPool;
    s16 NFonts;
    struct ArchiveFontRecord *FontTable;
    struct _sm_font *Font;
    s16 NLanguages;
    struct ArchiveTextIndexEntry *LangTable;
    s32 CurrentLanguage;
    char *StringBuffer;
    char **StringTable;
    s16 NScreens;
    struct ArchiveMapEntry *Screen;
    struct ArchiveMapEntry *ScreenOriginal;
    s16 *ScreenFlags;
    s16 *RefCount;
    s32 NeverFreeResources;
} t_resource;

extern struct t_resource g_frontendResourceState;

extern void Equip_LoadEquipmentSelections(s32);

extern void Frontend_AccumulatePlayerStatistics(void);

extern s32 Frontend_CheckOwnedProfileIds(s32 player);

extern void Frontend_SetPlayerProfileLink(s32 first, s32 second, s32 index);

extern s32 Join_GetJoinRequestRank(void);

extern void Node_ReleaseChunkImages(s32 index);

extern int PAKInterface_FindReadyTransferPlayer(void);

extern void PAKInterface_SetScreenPhase(s32 value);

extern void PAKInterface_UpdatePlayerPanelAnimations(s32 event);

/* The pak and name-entry menu block, allocated from Scene memory while the menu runs. */
extern struct PakMenuController *g_pakProfileScreenState;

extern int Results_GetWeaponIconValue(int id);

extern void Results_LoadTrialCompletionFlags(void);

extern void Results_MarkLinkedTrialsAvailable(void *);

extern void Results_UpdateResultsHeading(void);
#endif
