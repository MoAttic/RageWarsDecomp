#ifndef FRONTEND_FRONTEND_H
#define FRONTEND_FRONTEND_H
#include "Common/model_preview_transform.h"
#include "types.h"
#include "Common/small_records.h"
#include "Common/channel_set.h"
#include "Common/packed_callback_symbols.h"
#include "Common/active.h"
struct MenuModelItem;
struct Tree;
struct Scroll;

struct GlyphBuffer;
struct MenuWidget;
struct StateFlags;
struct FrontendTextureTimerEntry;
struct Header;
typedef struct MenuWidget MenuWidget;
typedef struct StateFlags StateFlags;
typedef struct GlyphBuffer GlyphBuffer;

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
 * @behavior Holds a widget's tree links, resource id, kind, flags, bounds, scale, four links, default action, handler and the cell grid used by grid widgets, which screen layout and input code read and update.
 */
struct MenuWidget {
    /** Parent widget. @behavior MAY be null for a screen root. */
    struct MenuWidget *parent; /* +0x00 */
    /** Next sibling. @behavior MAY be null. */
    struct MenuWidget *sibling; /* +0x04 */
    /** First child. @behavior MAY be null. */
    struct MenuWidget *child; /* +0x08 */
    /** Resource id of the widget. @behavior Lookups MUST match it. */
    s16 resource; /* +0x0C */
    /** Widget type. @behavior Event and draw handlers MUST be selected by it. */
    u16 kind; /* +0x0E */
    /** Opacity of the widget, 0 to 255. @behavior Drawing MUST apply it. */
    u8 alpha; /* +0x10 */
    /** Widget flags. @behavior Visibility, selection and link rebasing MUST be read from them. */
    u16 flags; /* +0x12 */
    union {
        /** Horizontal position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
        s16 x;
        /** Unsigned view of x. @behavior MUST alias x. */
        u16 unsignedX;
    }; /* +0x14 */
    union {
        /** Vertical position inside the parent, in pixels. @behavior Layout MUST add the parent position. */
        s16 y;
        /** Unsigned view of y. @behavior MUST alias y. */
        u16 unsignedY;
    }; /* +0x16 */
    union {
        /** Width of the bounds in pixels. @behavior Bounds MUST use it. */
        s16 width;
        /** Short name of width. @behavior MUST alias width. */
        s16 w;
    }; /* +0x18 */
    /** Height of the bounds in pixels. @behavior Bounds MUST use it. */
    s16 height; /* +0x1A */
    /** Horizontal draw offset. @behavior Drawing MUST add it. */
    s16 offsetX; /* +0x1C */
    /** Vertical draw offset. @behavior Drawing MUST add it. */
    s16 offsetY; /* +0x1E */
    /** Horizontal draw scale. @behavior Children MUST inherit it. */
    f32 scaleX; /* +0x20 */
    /** Vertical draw scale. @behavior Children MUST inherit it. */
    f32 scaleY; /* +0x24 */
    /** Scale switch word. @behavior Nonzero MUST apply the scale. */
    s32 scaled; /* +0x28 */
    /** First link word, the value of a value widget. @behavior Widgets flagged 0x10 MUST treat it as a rebasable link. */
    s32 value; /* +0x2C */
    /** Second link word. @behavior Widgets flagged 0x10 MUST treat it as a rebasable link. */
    struct MenuWidget *next; /* +0x30 */
    union {
        /** Third link word. @behavior Widgets flagged 0x10 MUST treat it as a rebasable link. */
        s32 thirdLink;
        /** String table id of a text row. @behavior MUST name an archive string. */
        s32 stringTableIndex;
    }; /* +0x34 */
    union {
        /** Fourth link, the string a label shows. @behavior Text drawing MUST read it. */
        void *text;
        /** Word view of the fourth link used by image widgets. @behavior MUST alias text. */
        s32 image;
        /** Word view of the fourth link. @behavior MUST alias text. */
        s32 word38;
        /** Key record a key row stands for. @behavior MUST alias text. */
        struct Key *selectedKey;
    }; /* +0x38 */
    /** Screen the default select action opens. @behavior Zero MUST mean none. */
    s32 linkedScreen; /* +0x3C */
    /** Event handler of the widget itself. @behavior MAY be null. */
    s32 (*handler)(void *, s32, s32, s32, s32); /* +0x40 */
    union {
        /** Cell records of a grid widget. @behavior MAY be null. */
        void *cells;
        /** Overlay node seen through the same word. @behavior MUST alias cells. */
        struct NodeMenuCreateOverlayNode *overlay;
    }; /* +0x44 */
    /** Visible columns of the grid. @behavior Scrolling MUST keep the selection inside them. */
    u8 cellWidth; /* +0x48 */
    /** Visible rows of the grid. @behavior Scrolling MUST keep the selection inside them. */
    u8 cellHeight; /* +0x49 */
    /** Column count of the grid. @behavior The selected column MUST stay below it. */
    u8 columnCount; /* +0x4A */
    /** Row count of the grid. @behavior The selected row MUST stay below it. */
    u8 rowCount; /* +0x4B */
    /** Selected column. @behavior Input handling MUST move it. */
    u8 selectedColumn; /* +0x4C */
    /** Selected row. @behavior Input handling MUST move it. */
    u8 selectedRow; /* +0x4D */
    /** First visible column. @behavior Clamping MUST scroll it to the selection. */
    u8 initialColumn; /* +0x4E */
    /** First visible row. @behavior Clamping MUST scroll it to the selection. */
    u8 initialRow; /* +0x4F */
    /** Lowest selectable column. @behavior The cursor MUST NOT go below it. */
    u8 minimumColumn; /* +0x50 */
    /** Lowest selectable row. @behavior The cursor MUST NOT go below it. */
    u8 minimumRow; /* +0x51 */
};

/**
 * A pair of halfwords holding a state value and its flags.
 * @behavior Carries a state value with its flag bits for frontend screens that test or set them together.
 */
struct StateFlags {
    /** State value. @behavior Screens MUST read it together with flags. */
    u16 value;
    /** Flag bits of the value. @behavior Screens MUST read them together with value. */
    u16 flags;
};

/**
 * Use record of one cached menu texture or font, holding its id and whether it is retained.
 * @behavior Lets the resource cache decide when an unused texture or font can be released.
 */
struct FrontendTextureTimerEntry {
    /** Id held by the entry. @behavior -1 MUST mean unused. */
    s32 id;
    /** Frames the entry stays retained. @behavior Eviction MUST skip the entry while it is nonzero. */
    s16 retained;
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
