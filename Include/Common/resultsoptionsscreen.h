#ifndef COMMON_RESULTSOPTIONSSCREEN_H
#define COMMON_RESULTSOPTIONSSCREEN_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"

struct ResourceSmpFlickerCreateFlickerWidget;

struct ResultsOptionsScreen;
struct MenuWidget;
/**
 * The results options screen, with its preview panels, sliding side panels, cursor, text buffers and banner state.
 * @behavior Holds everything the trial catalogue screen animates and edits between its creation and release.
 */
struct ResultsOptionsScreen {
    /** Resource of the background image. @behavior The five image fields MUST be laid out as MenuImageState. */
    s32 imageResource; /* +0x000 */
    /** Colour of the background image. @behavior MUST be set through the image functions. */
    s32 imageColor[3]; /* +0x004 */
    /** Transition step of the image. @behavior MUST advance the image transition. */
    s32 imageStep; /* +0x010 */
    /** Transition frame of the image. @behavior MUST be read through the image functions. */
    s32 imageFrame; /* +0x014 */
    /** Transition state of the image. @behavior MUST be read through the image functions. */
    s32 imageState; /* +0x018 */
    /** Model preview of each viewport, 8-byte aligned. @behavior Each entry MUST hold one ModelPreview. */
    char panels[2][0x4A8] __attribute__((aligned(8))); /* +0x020 */
    union { /* +0x970 */
        /** Root widget of the screen. @behavior Widget lookups MUST start here. */
        struct MenuWidget *root;
        /** The root widget seen as an opaque parent. @behavior MUST alias root. */
        void *parent;
    };
    /** Overlay node of the screen. @behavior MUST be released with the screen. */
    void *nodes; /* +0x974 */
    /** Left side panel. @behavior MUST slide with leftStep. */
    struct MenuWidget *leftPanel; /* +0x978 */
    /** Slide step of the left panel. @behavior MUST be applied once per slide frame. */
    s32 leftStep; /* +0x97C */
    /** Right side panel. @behavior MUST slide with rightStep. */
    struct MenuWidget *rightPanel; /* +0x980 */
    /** Slide step of the right panel. @behavior MUST be applied once per slide frame. */
    s32 rightStep; /* +0x984 */
    /** State of the screen. @behavior The animation handler MUST select its work by this value. */
    s32 state; /* +0x988 */
    /** Frames left in the slide. @behavior MUST reach zero before the state advances. */
    s32 slideFrames; /* +0x98C */
    /** Flicker widget. @behavior MUST be released with the screen. */
    void *resource; /* +0x990 */
    /** Focused menu item. @behavior MUST follow the menu focus. */
    struct MenuWidget *focusItem; /* +0x994 */
    /** Owner widget of the focused item. @behavior MUST be kept with the focus. */
    struct MenuWidget *owner; /* +0x998 */
    /** Extra menu widget of the screen. @behavior MUST be looked up from the root. */
    struct MenuWidget *item155; /* +0x99C */
    /** Heading text of the screen. @behavior MUST be shown by the heading widget. */
    char heading[50]; /* +0x9A0 */
    /** Best time text. @behavior MUST be shown by the time widget. */
    char time[50]; /* +0x9D2 */
    /** Name text. @behavior MUST be shown by the name widget. */
    char text[64]; /* +0xA04 */
    /** Selected trial. @behavior MUST index the trial catalogue. */
    s32 selection; /* +0xA44 */
    /** Widget of the selected trial. @behavior MUST follow selection. */
    struct MenuWidget *window; /* +0xA48 */
    /** Nonzero in the modes that preview a character. @behavior The character preview MUST only show when set. */
    s32 modeFlag; /* +0xA4C */
    /** Cursor widget. @behavior MUST be drawn at the selection. */
    struct MenuWidget *item; /* +0xA50 */
    /** Pulse clock of the cursor. @behavior MUST advance each frame. */
    s32 clock; /* +0xA54 */
    /** Nonzero once the controller state was activated. @behavior The screen MUST activate it only once. */
    s32 controllerStateActivated; /* +0xA58 */
    /** Player that drives the screen. @behavior Input of other players MUST NOT move the selection. */
    s32 player; /* +0xA5C */
    /** Shadow of the banner. @behavior MUST fade with the banner. */
    struct MenuWidget *bannerShadow; /* +0xA60 */
    /** Banner widget. @behavior MUST fade with its shadow. */
    struct MenuWidget *banner; /* +0xA64 */
    /** Nonzero while the banner fades out. @behavior MUST be cleared when the fade ends. */
    s32 blinking; /* +0xA68 */
    /** Frames counted before the voice line. @behavior The voice line MUST wait for it. */
    s32 frames; /* +0xA6C */
    /** Frames counted before the fade. @behavior A value of -1 MUST stop the count. */
    s32 blinkDelay; /* +0xA70 */
    /** One bit per owned trial. @behavior MUST be read bit by bit. */
    u8 owned[5]; /* +0xA74 */
    /** One bit per trial waiting to unlock. @behavior MUST only hold trials not yet owned. */
    u8 pending[5]; /* +0xA79 */
};

struct Ovldat10EncodedWordsBlock14RestLayout;


struct PlayerSettingsOptionRow;
/**
 * The portrait record of one character, 0x70 bytes, with its preview placement for each of four players.
 * @behavior Gives a preview its portrait image and each player its scale, distance, position and light values.
 */
struct PlayerSettingsOptionRow {
    /** Portrait image id of the character. @behavior Result and selection rows MUST show it. */
    s32 portrait; /* +0x00 */
    /** Preview scale per player. @behavior MUST be indexed by player. */
    f32 scale[4]; /* +0x04 */
    /** Preview yaw angle per player. @behavior MUST be passed as the preview angle. */
    f32 distance[4]; /* +0x14 */
    /** Preview position per player. @behavior MUST be indexed by player. */
    CVector3 position[4]; /* +0x24 */
    /** Preview pitch per player. @behavior MUST be passed as the preview pitch. */
    s32 light[4]; /* +0x54 */
    /** Name of the character. @behavior Readers MUST treat it as a terminated string. */
    const char *name; /* +0x64 */
    /** Character key leading the following row. @behavior Key lookups MAY read it through their own symbol. */
    s32 nextCharacterKey; /* +0x68 */
    /** Unlock key of the following row. @behavior Unlock lookups MAY read it through their own symbol. */
    s32 nextUnlockKey; /* +0x6C */
};










struct ResultsOptionsScreen;


struct ResourceSmpFlickerCreateFlickerWidget;






struct Pair;
/**
 * Two 32-bit values followed by a third word that reads as one id or as two halfwords.
 * @behavior Carries a keyed value pair whose third word callers MAY read whole or by half.
 */
struct Pair {
    /** First value of the pair. @behavior MUST be kept with the third word. */
    s32 a; /* +0x0 */
    /** Second value of the pair. @behavior MUST be kept with the third word. */
    s32 b; /* +0x4 */
    /** Third word of the record. @behavior Callers MAY read it whole or by half. */
    union {
        /** Third word read whole. @behavior MUST alias half. */
        s32 id;
        /** Third word read as two halfwords. @behavior MUST alias id. */
        struct {
            /** Upper halfword of the third word. @behavior MUST alias the upper half of id. */
            u16 high;
            /** Lower halfword of the third word. @behavior MUST alias the lower half of id. */
            u16 low;
        } half;
    } c; /* +0x8 */
};




struct ResourceSmpFlickerCreateFlickerWidget;


struct MenuMarker;

struct MenuWidget;


struct ResultsOptionEntry;
/**
 * One 28 byte node of the trial catalogue, with its widget id and stage selection.
 * @behavior Maps a catalogue cursor position to its widget and to the stage it selects.
 */
struct ResultsOptionEntry {
    /** Resource id of the node widget. @behavior The cursor MUST find its widget by it. */
    s32 id; /* +0x00 */
    /** First value of the stage selection. @behavior MUST be copied when the node is selected. */
    s32 first; /* +0x04 */
    /** Second value of the stage selection. @behavior MUST be copied when the node is selected. */
    s32 second; /* +0x08 */
    /** Node the cursor moves to on a right input. @behavior A value of -1 MUST mean no neighbor. */
    s32 right; /* +0x0C */
    /** Node the cursor moves to on a left input. @behavior A value of -1 MUST mean no neighbor. */
    s32 left; /* +0x10 */
    /** Node the cursor moves to on an up input. @behavior A value of -1 MUST mean no neighbor. */
    s32 above; /* +0x14 */
    /** Node the cursor moves to on a down input. @behavior A value of -1 MUST mean no neighbor. */
    s32 below; /* +0x18 */
};

/* The 36 unlock nodes of the trial catalogue, one 28-byte entry each. */
extern struct ResultsOptionEntry g_trialCatalogueStages[36];



struct TableFrontendMarkLinkedTrialsAvailable;
/**
 * The head of a stage preset copy, seen as the record flag and the trials that finishing this one unlocks.
 * @behavior Tells which trials become available when a trial is finished.
 */
struct TableFrontendMarkLinkedTrialsAvailable {
    /** Record flag of the stage preset copy. @behavior Trial unlocking MUST NOT read it. */
    u8 recorded; /* +0x0 */
    /** First follow-up trial number. @behavior A value above zero MUST be marked pending unless owned. */
    u8 first; /* +0x1 */
    /** Trials unlocked together with it. @behavior Only trials not yet owned MUST be marked. */
    u8 items[3]; /* +0x2 */
};


struct ResultsOptionsScreen;
typedef struct ResultsOptionsScreen ResultsOptionsScreen;


struct Ovldat10EncodedWordsBlock14RestLayout;

#endif
