#ifndef COMMON_NAME_H
#define COMMON_NAME_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/pak_player_panel.h"
#include "Common/sharedplayer.h"
#include "Achieve/weapon_unlock_records.h"
#include "Common/runtime_declarations.h"
#include "Common/packed_callback_symbols.h"
/* PAL menu text tables select the current language; constant and table bases follow each cartridge. */
#if defined(VERSION_EU)
#elif defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define MENU_LANGUAGE g_languageIndex
#else
#define MENU_LANGUAGE 0
#endif

struct MenuWidget;
struct ResourceSmpFlickerCreateFlickerWidget;
struct Name;
/**
 * @behavior Holds one saved name entry with two flag bytes, a 20 byte code string and the display text.
 */
struct Name {
    /** Flag bytes of the entry. @behavior MUST be kept with the entry. */
    u8 flags[2];
    /** Code string of the entry. @behavior MUST be zero terminated. */
    u8 code[20];
    /** Display text of the entry. @behavior MUST be zero terminated. */
    u8 text[0x46 - 0x16];
};

struct PakDisplayName;
typedef struct PakDisplayName PakDisplayName;

struct PakDisplayName;
/**
 * @behavior Holds a pak profile name as a 60 byte text string followed by its short code bytes.
 */
struct PakDisplayName {
    /** Name text. @behavior The list MUST show it. */
    char text[60];
    /** Short code of the name. @behavior The list MUST keep it with the name. */
    char code[70 - 0x3C];
};

struct Name;
typedef struct Name Name;

/**
 * @behavior Holds one pak note line of the note list: its label, the note name and its size text.
 */
typedef struct PakNoteText {
    /** Line shown in the list. @behavior MUST be formatted from name and size. */
    char label[40];
    /** Name of the note. @behavior MUST be zero terminated. */
    char name[20];
    /** Page count as text. @behavior MUST parse as a decimal number. */
    char size[10];
} PakNoteText;
struct PakProfilePanelState;
/**
 * The pak profile panel of one player: menu state, profile records, note and name lists and the name entry cursor.
 * @behavior Each player MUST drive only its own panel.
 */
struct PakProfilePanelState {
    /** Current panel state. @behavior Input handling MUST dispatch on it. */
    s32 state;
    /** Sub state inside the current state. @behavior Transitions MUST reset it. */
    s32 sub;
    /** State entered after the current one. @behavior A pending message MUST move to it when dismissed. */
    s32 next;
    union {
        /** Panel widget as an address word. @behavior MUST name the same widget as menuWidget. */
        s32 menu;
        /** Root widget of the panel. @behavior Resource lookups MUST search below it. */
        struct MenuWidget *menuWidget;
    };
    /** Sprite widget of the panel. @behavior Panel drawing MUST show it. */
    struct MenuWidget *sprite;
    /** State the cancel input returns to. @behavior Cancelling MUST enter it. */
    s32 back;
    union {
        /** The four profile records as raw bytes. @behavior Record copies MUST move 400 bytes. */
        char slots[4][400];
        /** The four profile records. @behavior MUST be indexed by record slot. */
        Profile records[4];
    };
    union {
        /** Note names shown in the scrolling list. @behavior MUST be indexed by note number. */
        PakDisplayName displayNames[15];
        /** Text lines of the note list. @behavior MUST be indexed by note number. */
        PakNoteText noteTexts[16];
    };
    /** The three note screen total texts: entry 1 the used total, entry 2 the free total. @behavior Screen setup MUST clear all three. */
    char totalTexts[3][10];
    /** Note selected in the list. @behavior Deletion MUST act on it. */
    s32 slot;
    /** First note shown in the list. @behavior The selection MUST stay within three lines of it. */
    s32 scroll;
    /** Labels of the three visible note lines. @behavior MUST show the notes from scroll on. */
    struct MenuWidget *labels[3];
    union {
        /** Profile record chosen on the panel. @behavior MUST index records. */
        s32 chosen;
        /** The chosen record under its selection name. @behavior MUST index records. */
        s32 choice;
    };
    /** State of each record slot. @behavior 1 MUST mark a used record and 2 one that cannot be chosen. */
    s32 used[4];
    union {
        /** Slot widgets as address words. @behavior MUST name the same widgets as nodes. */
        s32 notes[4];
        /** Row widgets of the four record slots. @behavior MUST be indexed by record slot. */
        struct MenuWidget *nodes[4];
    };
    /* No function reads or writes these bytes by name. */
    char padB10[0xB28 - 0xB10];
    /** Controller port of the pak. @behavior Pak access MUST use it. */
    s32 port;
    /** Record slot being written. @behavior Saving MUST use it. */
    s32 record;
    /** Nonzero marks the panel that started a linked transfer. @behavior Transfer input MUST depend on it. */
    s32 host;
    /** Characters of the name being entered. @behavior Entry MUST edit them at the cursor. */
    InventorySlot name[8];
    /** Character the name entry is on. @behavior MUST index name. */
    s32 nameCursor;
    /** Phase of the name entry blink. @behavior Entry input MUST restart it. */
    s32 namePhase;
    /** Ticks spent in the current blink phase. @behavior Entry input MUST reset it. */
    s32 nameTimer;
    /** Finished name as text. @behavior The label MUST show it. */
    char nameText[0xB64 - 0xB50];
    /** Time word of the profile being created. @behavior Saving MUST store it on the record. */
    s32 profile;
};

struct PakProfilePanelState;
typedef struct PakProfilePanelState PakProfilePanelState;

struct PakMenuController;
/**
 * @behavior Holds one pak transfer link: a player's record slot picked as a copy source and its state.
 */
typedef struct PakMenuLink {
    /** Player that picked the source. @behavior -1 MUST mark a free link. */
    s32 player;
    /** Record slot picked. @behavior MUST index the records. */
    s32 entry;
    /** State of the link. @behavior Nonzero MUST mark a pending copy. */
    s32 state;
} PakMenuLink;
/**
 * @behavior Holds the 0x648 byte save packet: four profile records, the chosen profile and a checksum over the records.
 */
typedef struct PakSavePacket {
    /** The four records. @behavior MUST be covered by the checksum. */
    Profile saved[4];
    /** Profile chosen when saving. @behavior Loading MUST restore it. */
    s32 savedProfile;
    /** Checksum of the records. @behavior Loading MUST verify it. */
    u32 checksum;
} PakSavePacket;
/**
 * @behavior Holds the pak and name-entry menu block in Scene memory that g_pakProfileScreenState points to.
 */
struct PakMenuController {
    union {
        /** Screen root as an address word. @behavior MUST name the same widget as window. */
        s32 windowAddress;
        /** Root widget of the screen. @behavior Widget lookups MUST search below it. */
        void *window;
    };
    union {
        /** Slot overlay as an address word. @behavior MUST name the same node as list. */
        s32 root;
        /** Slot overlay node of the screen. @behavior Player focus MUST be read from it. */
        void *list;
    };
    /** The seven words of the menu panel image, laid out as MenuImageState. @behavior The menu image functions MUST own their values. */
    s32 menu[7];
    /** Flicker widget of the screen. @behavior The closing flicker MUST finish before the screen leaves. */
    void *music;
    /** Title widget. @behavior Setup MUST look it up. */
    struct MenuWidget *title;
    /** Selection of each player. @behavior MUST be indexed by player. */
    s32 selected[4];
    /** Widget that slides in from the left. @behavior Transitions MUST move it by topStep. */
    struct MenuWidget *top;
    /** Pixels the top widget moves each tick. @behavior MUST be a quarter of its width. */
    s32 topStep;
    /** Widget that slides in at the bottom. @behavior Transitions MUST move it by bottomStep. */
    struct MenuWidget *bottom;
    /** Pixels the bottom widget moves each tick. @behavior MUST match the four tick slide. */
    s32 bottomStep;
    /** Nonzero once the screen was set up. @behavior Setup MUST set it. */
    s32 ready;
    /** Ticks left in the current transition. @behavior The phase MUST advance when it reaches 0. */
    s32 timer;
    /** Phase of the screen. @behavior Update code MUST dispatch on it. */
    s32 phase;
    /** Panels of the four players. @behavior MUST be indexed by player. */
    PakProfilePanelState players[4];
    /** Pending transfer links. @behavior A player of -1 MUST mark a free link. */
    PakMenuLink links[4];
    /** Data written to a pak. @behavior The checksum MUST cover the records. */
    PakSavePacket packet;
    /** Player that holds the focus of the screen. @behavior Shared input MUST follow it. */
    s32 focus;
};

extern char *g_pakProfileGameNames[];

struct Shared_Item;
struct MenuWidget;
/**
 * A name entry letter widget: the widget header, three navigation links and the next letter.
 * @behavior Letters MUST be read from the label child in next link order.
 */
struct Shared_Item {
    /** Parent widget. @behavior MAY be null at the root. */
    struct Shared_Item *parent;
    /** Next sibling. @behavior MAY be null. */
    struct Shared_Item *sibling;
    /** First child, the label of the letter. @behavior Its text MUST hold the letter. */
    struct MenuWidget *label;
    /** Resource id of the widget. @behavior Lookups MUST match it. */
    s16 id;
    /** Widget type. @behavior Handlers MUST be selected by it. */
    u16 kind;
    /** Opacity of the widget. @behavior Drawing MUST apply it. */
    u8 alpha;
    /** Widget flags. @behavior Bit 0x10 MUST mark an enterable letter. */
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
    /** First three navigation links. @behavior Focus movement MUST follow them. */
    void *links[3];
    /** Fourth navigation link, the next letter. @behavior MAY be null after the last letter. */
    struct Shared_Item *next;
};

struct PakMenuController;
typedef struct PakMenuController PakMenuController;

struct Shared_Item;
typedef struct Shared_Item Shared_Item;

struct ItemFrontendRelabelSlotRows;
struct MenuWidget;
/**
 * One frontend slot row widget and its label child.
 * @behavior Relabelling MUST change the label text only.
 */
struct ItemFrontendRelabelSlotRows {
    /** Parent widget. @behavior MAY be null at the root. */
    void *parent;
    /** Next sibling. @behavior MAY be null. */
    void *sibling;
    /** First child, the label of the row. @behavior MUST NOT be null. */
    struct MenuWidget *label;
};

struct Triple;

#endif
