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
    u8 flags[2];
    u8 code[20];
    u8 text[0x46 - 0x16];
};

struct PakDisplayName;
typedef struct PakDisplayName PakDisplayName;

struct PakDisplayName;
/**
 * @behavior Holds a pak profile name as a 60 byte text string followed by its short code bytes.
 */
struct PakDisplayName {
    char text[60];
    char code[70 - 0x3C];
};

struct Name;
typedef struct Name Name;

/**
 * @behavior Holds one pak note line of the note list: its label, the note name and its size text.
 */
typedef struct PakNoteText {
    char label[40];
    char name[20];
    char size[10];
} PakNoteText;
struct PakProfilePanelState;
/**
 * @behavior Holds the per player pak profile panel: menu state, four profile records, note and name lists, and name entry cursor.
 */
struct PakProfilePanelState {
    s32 state;
    s32 sub;
    s32 next;
    union { s32 menu; struct MenuWidget *menuWidget; };
    struct MenuWidget *sprite; /* 0x10 */
    s32 back;
    union {
        char slots[4][400];
        Profile records[4];
    };
    union {
        struct { char pad658[0x67E - 0x658]; Name names[15]; };
        PakDisplayName displayNames[15];
        PakNoteText noteTexts[16];
    };
    union {
        u8 codes[3][0xA]; /* 0xAB8 */
        struct {
            char code0[10];
            char usedText[10];
            char freeText[10];
        };
    };
    char padAD6[0xAD8 - 0xAD6];
    s32 slot;
    union {
        char padADC[0xAEC - 0xADC];
        struct { s32 scroll; struct MenuWidget *labels[3]; };
    };
    union {
        s32 chosen;
        s32 choice;
    };
    s32 used[4];
    union { s32 notes[4]; struct MenuWidget *nodes[4]; };
    char padB10[0xB28 - 0xB10];
    s32 port;
    s32 record;
    s32 host;
    InventorySlot name[8]; /* 0xB34 */
    s32 nameCursor; /* 0xB44 */
    s32 namePhase; /* 0xB48 */
    s32 nameTimer; /* 0xB4C */
    char nameText[0xB64 - 0xB50]; /* 0xB50 */
    s32 profile;
};

struct PakProfilePanelState;
typedef struct PakProfilePanelState PakProfilePanelState;

struct PakMenuController;
/**
 * @behavior Holds one pak transfer link: a player's record slot picked as a copy source and its state.
 */
typedef struct PakMenuLink {
    s32 player;
    s32 entry;
    s32 state;
} PakMenuLink;
/**
 * @behavior Holds the 0x648 byte save packet: four profile records, the chosen profile and a checksum over the records.
 */
typedef struct PakSavePacket {
    Profile saved[4];
    s32 savedProfile; /* 0x640 */
    u32 checksum; /* 0x644 */
} PakSavePacket;
/**
 * @behavior Holds the pak and name-entry menu block in Scene memory that g_pakProfileScreenState points to.
 */
struct PakMenuController {
    union {
        s32 windowAddress;
        void *window;
    };
    union {
        s32 root;
        void *list;
    };
    union {
        u8 menu[0x4C - 0x8]; /* 0x08: the menu panel, passed by address */
        struct {
            char pad8[0x24 - 0x8];
            void *music; /* 0x24 */
            struct MenuWidget *title; /* 0x28 */
            s32 selected[4]; /* 0x2C */
            struct MenuWidget *top; /* 0x3C */
            s32 topStep;
            struct MenuWidget *bottom;
            s32 bottomStep; /* 0x48 */
        };
    };
    s32 ready; /* 0x4C */
    s32 timer; /* 0x50 */
    s32 phase; /* 0x54 */
    PakProfilePanelState players[4]; /* 0x58 */
    PakMenuLink links[4]; /* 0x2DF8 */
    PakSavePacket packet; /* 0x2E28 */
    s32 focus; /* 0x3470 */
};

struct Char;
/**
 * @behavior Holds a single text character followed by one padding byte.
 */
struct Char {
    char c;
    char pad;
};

struct Char;


struct RecordPAKInterfaceReassignLocalProfiles;
/**
 * @behavior Views a 400 byte profile record and exposes its owner byte, which the pak interface rewrites when local profiles are reassigned.
 */
struct RecordPAKInterfaceReassignLocalProfiles {
    char pad0[0xD];
    s8 owner;
    char padE[400 - 0xE];
};


struct RecordPAKInterfaceReassignLocalProfiles;

extern char *g_pakProfileGameNames[];

struct Shared_Item;
struct WidgetLabelTextView;
/**
 * @behavior Represents one linked list menu item with a label widget, flags and a pointer to the next item.
 */
struct Shared_Item {
    char pad0[0x8];
    struct WidgetLabelTextView * label;
    char padC[0x6];
    u16 flags;
    char pad14[0x24];
    struct Shared_Item *next;
};





struct MatchSetupGlobals;
/**
 * @behavior Holds the match setup globals, exposing an array of eight list screen records that track per slot status.
 */
struct MatchSetupGlobals {
    char pad0[0xD0];
    ListScreenRecord status[8];
};





struct PakMenuController;
typedef struct PakMenuController PakMenuController;


struct MatchSetupGlobals;
typedef struct MatchSetupGlobals MatchSetupGlobals;



struct Blk;
typedef struct Blk Blk;

struct PakPanelSelectionView;
/**
 * @behavior Views a pak panel and exposes its selection state, entry count, phase and timer.
 */
struct PakPanelSelectionView {
    char pad0[0x58];
    s32 state;
    char pad5C[0xB9C - 0x5C];
    s32 count;
    s32 phase;
    s32 timer;
};


struct Shared_Item;
typedef struct Shared_Item Shared_Item;

struct SmpOverlaySlotsView;


struct ItemFrontendRelabelSlotRows;
struct WidgetLabelTextView;
/**
 * @behavior Views one frontend item slot row and exposes the label widget that is relabeled.
 */
struct ItemFrontendRelabelSlotRows {
    char pad[0x8];
    struct WidgetLabelTextView *label;
};




struct Blk;
/**
 * @behavior Views the pak note screen block and exposes its panel state, selected note, note scroll offset and name entry phase and timer.
 */
struct Blk {
    char p0[4];
    s32 reservedWord4;
    char p1[36];
    s32 animationClock;
    char p2[40];
    s32 panelState;
    char p3[2772];
    s32 selectedNote;
    s32 noteScrollOffset;
    struct ResourceSmpFlickerCreateFlickerWidget *noteLabel;
    char p4[100];
    s32 nameEntryPhase;
    s32 nameEntryTimer;
};





struct Triple;

#endif
