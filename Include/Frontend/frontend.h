#ifndef FRONTEND_FRONTEND_H
#define FRONTEND_FRONTEND_H
#include "Common/model_preview_transform.h"
#include "types.h"
#include "Common/small_records.h"
#include "Common/packed_callback_symbols.h"
#include "Common/active.h"
struct MenuModelItem;
struct Tree;
struct Scroll;
struct MenuValueStepView;

struct Pool;
struct FrontendArchiveHandleView;
struct FieldRow;
struct GlyphBuffer;
struct PreviewRotationView;
struct MenuWidget;
struct TextSpriteGlyphKey;
struct StateFlags;
struct StateFrontendUpdateOptionsPageExit;
struct ListScreenRecord;
struct ProfileWeaponRowEntry;
struct FrontendTextureTimerEntry;
struct Label;
struct RecordFrontendSetPreviewModel;
struct Header;
struct Pair14;
struct List;
struct Status;
struct HudStatusShared_Settings;
struct HudStatusShared_MatchRules;
typedef struct FieldRow FieldRow;
typedef struct MenuWidget MenuWidget;
typedef struct StateFlags StateFlags;
typedef struct HudStatusShared_MatchRules HudStatusShared_MatchRules;
typedef struct ListScreenRecord ListScreenRecord;
typedef struct GlyphBuffer GlyphBuffer;
typedef struct TextSpriteGlyphKey TextSpriteGlyphKey;
typedef struct FrontendArchiveHandleView FrontendArchiveHandleView;
typedef struct Header Header;
typedef struct HudStatusShared_Settings HudStatusShared_Settings;

/**
 * Resource node pool: word 0 is the free-node count, word 0x11 the frame stamp;
 * the cache record g_resourceRecencyList sits 0xBCC bytes below.
 * @behavior Tracks how many resource nodes are free and the use counter that stamps recently used nodes, which the resource cache reads when it picks a node to reuse.
 */
struct Pool {
    s32 count;
    char pad[0x40];
    s32 useCounter;
};

/**
 * Partial view of a frontend object whose only named field is the archive handle at offset 0x2C.
 * @behavior Lets frontend code read the open archive handle stored in a larger screen object.
 */
struct FrontendArchiveHandleView {
    char pad0[0x2C];
    int archiveHandle;
};

/**
 * One 12 byte row of a frontend table that leads with a value word.
 * @behavior Gives frontend code access to the leading value of each row in a field table.
 */
struct FieldRow {
    s32 value;
    char pad[8];
};

/**
 * Font records contain a four-byte header and 147 eight-byte glyph records.
 * @behavior Describes one glyph of a font, where its bitmap data sits and its width, height, physical width and baseline offset for text layout.
 */
typedef struct sm_font_char {
    u32 DataOffset;
    s8 width;
    s8 height;
    s8 PhysicalWidth;
    s8 BaselineOffset;
} sm_font_char;

/**
 * A font glyph table: a header word followed by 147 glyph records.
 * @behavior Holds the glyph records of a loaded font, which text drawing indexes to find each character's size and bitmap offset.
 */
struct GlyphBuffer {
    u32 header;
    sm_font_char glyphs[147];
};



/**
 * A menu widget node in the sibling and child tree of a frontend screen.
 * @behavior Holds a widget's tree links, resource id, kind, flags, position, size, alpha and value, plus the cell grid fields used by grid widgets, which screen layout and input code read and update.
 */
struct MenuWidget {
    char pad0[4];
    struct MenuWidget *sibling;
    struct MenuWidget *child;
    s16 resource;
    u16 kind;
    u8 alpha;
    char pad11[0x1];
    u16 flags;
    union { s16 x; u16 unsignedX; };
    union { s16 y; u16 unsignedY; };
    union { s16 width; s16 w; };
    s16 height;
    char pad1C[0x2C - 0x1C];
    s32 value;
    struct MenuWidget *next;
    s32 reservedWord;
    union { void *text; s32 image; s32 word38; };
    char pad3C[0x8];
    void *cells;
    u8 cellWidth;
    u8 cellHeight;
    u8 columnCount;
    u8 rowCount;
    u8 selectedColumn;
    u8 selectedRow;
    u8 initialColumn;
    u8 initialRow;
    u8 minimumColumn;
    u8 minimumRow;
};

/**
 * Partial view of a text sprite whose only named field is the glyph key at offset 0x14.
 * @behavior Lets the text renderer read the glyph key of a queued sprite.
 */
struct TextSpriteGlyphKey {
    char pad[0x14];
    u16 value;
};

/**
 * A pair of halfwords holding a state value and its flags.
 * @behavior Carries a state value with its flag bits for frontend screens that test or set them together.
 */
struct StateFlags {
    u16 value;
    u16 flags;
};

/**
 * State record of the options page whose menu pointer sits at offset 0 and exit value at offset 0x20.
 * @behavior Gives the options page update access to its menu and the value that decides how it exits.
 */
struct StateFrontendUpdateOptionsPageExit {
    void *menu;
    char pad4[0x20 - 4];
    s32 value;
};

/**
 * One player slot record of a list screen, 0x96 bytes with the active flag at 0x78 and the controller, character, costume and bot flag after it.
 * @behavior Describes who occupies a player slot on the roster screens, so they can show the slot's controller, selected character and costume and whether it is a bot.
 */
struct ListScreenRecord {
    char pad0[0x78];
    u8 active;
    char pad79[6];
    u8 m_nController; /* +0x7F */
    s8 m_nCharacter; /* +0x80 */
    u8 variant; /* +0x81: selected costume */
    char pad82[0xF];
    u8 m_IsBot;
    char pad92[0x4];
};

/**
 * One 28 byte row of the profile weapon table that leads with a value word.
 * @behavior Gives the profile screen access to the leading value of each weapon row.
 */
struct ProfileWeaponRowEntry {
    s32 value;
    char pad[28 - 4];
};

/**
 * Use record of one cached menu texture or font, holding its id and whether it is retained.
 * @behavior Lets the resource cache decide when an unused texture or font can be released.
 */
struct FrontendTextureTimerEntry {
    s32 id;
    s16 retained;
    s16 unused;
};

/**
 * Partial view of a label widget whose only named field is the text pointer at offset 0x38.
 * @behavior Lets frontend code read or replace the string a label widget shows.
 */
struct Label {
    char pad0[0x38];
    char *text;
};
typedef struct Label Label;

/**
 * Partial view of a preview owner with a count at offset 0 and a model handle at offset 0x34.
 * @behavior Lets the preview setup read how many previews are present and store the handle of the model it loaded.
 */
struct RecordFrontendSetPreviewModel {
    s32 count;
    char pad4[0x34 - 4];
    s32 handle;
};

/**
 * An opaque 204 byte header block.
 * @behavior Reserves the bytes of a header that frontend code copies or passes around as one unit.
 */
struct Header {
    u8 data[204];
};

/**
 * The match rule block of the shared settings, holding the time limit, hud visibility, team and squad scores, count rule, squads and markers.
 * @behavior Tells the hud and results screens which rules the current match runs under and the scores kept for teams and squads.
 */
struct HudStatusShared_MatchRules {
    char pad0[0x14];
    f32 timeLimit; /* +0x14 */
    char pad18[8];
    s32 hideHud;
    s32 teams;
    char pad28[0x4];
    s32 teamScores[5];
    s32 squadScores[5];
    s32 countRule;
    char pad58[0x20];
    s32 squads;
    char pad7C[0x1C];
    s32 markers;
};

/**
 * Partial view of a record holding two halfwords at offset 0x14.
 * @behavior Lets frontend code read the first and second halfword of that pair.
 */
struct Pair14 {
    char pad[0x14];
    s16 first;
    s16 second;
};

/**
 * Partial view of a list widget that holds its visible size, maximum, cursor, scroll and minimum positions from offset 0x48.
 * @behavior Gives menu input code the cursor and scroll state of a list, so it can move the selection within its visible window.
 */
struct List {
    char pad0[0x48];
    u8 visibleX;
    u8 visibleY;
    u8 maxX;
    u8 maxY;
    u8 cursorX;
    u8 cursorY;
    u8 scrollX;
    u8 scrollY;
    u8 minX;
    u8 minY;
};

/**
 * Partial view of a 150 byte player slot status with the active flag at 0x78, the kind at 0x80 and the pending clear flag at 0x91.
 * @behavior Tells frontend code whether a player slot is active, what kind it is and whether it is waiting to be cleared.
 */
struct Status {
    char pad0[0x78];
    u8 active;
    char pad79[0x80 - 0x79];
    s8 kind;
    char pad81[0x91 - 0x81];
    u8 pendingClear;
    char pad92[150 - 0x92];
};

/**
 * The shared match settings: flags, selection, hud state, the eight player roster, language, match rules and the human won result.
 * @behavior Carries the settings chosen on the frontend screens into the match and the outcome back out, and the hud and results screens read it.
 */
struct HudStatusShared_Settings {
    s32 flags;
    s32 selection;
    char pad8[0x5];
    u8 trialKind;
    char padE[0x8];
    u8 hudFade;
    char pad17[0x6];
    u8 hudShown;
    char pad1E[0xB2];
    ListScreenRecord roster[8];
    char pad580[0x1];
    u8 language;
    char pad582[0x32];
    s32 state;
    char pad5B8[0x20];
    HudStatusShared_MatchRules rules;
    char pad674[0xC];
    s32 humanWon;
};

int Frontend_ClearEuxLoadingHints(void);
s32 Frontend_ClearLoadingHints(void);

extern int Menu_DestroyEuxOptionsAndReloadLanguage(void);

extern s32 Frontend_ActivateResultsAction(void);

extern void Frontend_AwardMatchAchievements(s32 player, s32 *awarded);

extern s32 Frontend_FindProfileOwner(s32 id, s32 kind);

extern void Frontend_OpenGameplayFrontend(void);


extern void Node_ReleaseReferencedBuffer(s32 bufferId);

extern void Node_InsertWidgetBefore(struct Tree *node, struct Tree *added);

extern s32 Random_ChooseRandomCharacter(void);

extern void Random_SetupRandomTeams(void);

extern void Stage_PlaceStageOpponents(void);

extern s32 Random_AddStageOpponent(u8 *);

extern unsigned int VideoModeIds[3][8];
#endif
