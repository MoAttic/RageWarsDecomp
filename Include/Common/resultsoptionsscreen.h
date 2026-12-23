#ifndef COMMON_RESULTSOPTIONSSCREEN_H
#define COMMON_RESULTSOPTIONSSCREEN_H
#include "Frontend/frontend.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"

struct ResourceSmpFlickerCreateFlickerWidget;

struct ResultsOptionsScreen;
struct WidgetLabelTextView;
/**
 * @behavior State of the results options screen that holds its two sliding panels, focus item, heading and time text and banner blink timers.
 */
struct ResultsOptionsScreen {
    char pad0[0x20];
    char panels[2][0x4A8];
    union { struct MenuWidget *root; void *parent; };
    void *nodes;
    struct MenuWidget *leftPanel;
    s32 leftStep;
    struct MenuWidget *rightPanel;
    s32 rightStep;
    s32 state;
    s32 slideFrames;
    void *resource;
    struct MenuWidget *focusItem;
    struct WidgetLabelTextView *owner;
    struct MenuWidget *item155;
    char heading[50]; /* +0x9A0: heading text of the results options header */
    char time[50]; /* +0x9D2: best time text */
    char text[64];
    s32 selection;
    struct MenuWidget *window;
    s32 modeFlag;
    struct MenuWidget *item;
    s32 clock;
    s32 wordA58;
    s32 player;
    struct MenuWidget *bannerShadow;
    struct MenuWidget *banner;
    s32 blinking;
    s32 frames;
    s32 blinkDelay;
    u8 owned[5];
    u8 pending[5];
};

struct ProfileWeaponOwnedView;
/**
 * @behavior Partial view of a profile that exposes the owned weapon flags byte at offset 0x11C.
 */
struct ProfileWeaponOwnedView {
    char pad0[0x11C];
    u8 owned;
};


struct PlayerSettingsOptionRow;
/**
 * @behavior Row of the player settings options that stores a portrait image id and per-slot scale, distance, position and light values.
 */
struct PlayerSettingsOptionRow {
    s32 portrait; /* character portrait image id shown in result and selection rows */
    f32 scale[4];
    f32 distance[4];
    CVector3 position[4];
    s32 light[4];
    char pad64[0x70 - 0x64];
};









struct ResultsPreviewProfile;
/**
 * @behavior Partial profile view for the results preview that exposes the single, versus, three and four player flag arrays of five bytes each.
 */
struct ResultsPreviewProfile {
    char pad0[0x7E];
    u8 single[5];
    u8 versus[5];
    u8 three[5];
    u8 four[5];
    char pad92[0x190 - 0x92];
};

struct ResultsOptionsScreen;


struct ResourceSmpFlickerCreateFlickerWidget;






struct Pair;
/**
 * @behavior Record of two 32-bit values followed by a third word that can be read as one id or as a high and low halfword pair.
 */
struct Pair {
    s32 a;
    s32 b;
    union {
        s32 id;
        struct {
            u16 high;
            u16 low;
        } half;
    } c;
};



struct EntryFrontendRefreshTrialCharacterPreview;
/**
 * @behavior Per-trial status entry of the frontend whose kind byte decides which character preview the refresh shows.
 */
struct EntryFrontendRefreshTrialCharacterPreview {
    char pad[0x80];
    s8 kind;
    char tail[21];
};

struct EntryFrontendRefreshTrialCharacterPreview;
struct GameSettingsModeStatusView;
/**
 * @behavior Partial game settings view that exposes the mode byte and an array of eight trial status entries.
 */
struct GameSettingsModeStatusView {
    char pad0[0xD];
    u8 mode;
    char padE[0xD0 - 0xE];
    struct EntryFrontendRefreshTrialCharacterPreview status[8];
};


struct ResourceSmpFlickerCreateFlickerWidget;


struct MenuMarker;

struct WidgetLabelTextView;


struct ResultsOptionEntry;
/**
 * @behavior One 28-byte unlock node of the trial catalogue that stores an id and two linked values.
 */
struct ResultsOptionEntry {
    s32 id;
    s32 first;
    s32 second;
    char pad[28 - 12];
};

/* The 36 unlock nodes of the trial catalogue, one 28-byte entry each. */
extern struct ResultsOptionEntry g_trialCatalogueStages[36];


struct WidgetFlagsView;

struct TableFrontendMarkLinkedTrialsAvailable;
/**
 * @behavior Link table row that lists the first trial and up to three follow-up trials that become available together.
 */
struct TableFrontendMarkLinkedTrialsAvailable {
    u8 pad0;
    u8 first;
    u8 items[3];
};


struct ResultsOptionsScreen;
typedef struct ResultsOptionsScreen ResultsOptionsScreen;


struct RecordFrontendFillTrialPresetWeaponRows;
/**
 * @behavior Trial preset record whose eight halfword items supply the weapon rows that the frontend fills in.
 */
struct RecordFrontendFillTrialPresetWeaponRows {
    char pad0[6];
    u16 items[8];
};

struct ProfileWeaponOwnedView;
typedef struct ProfileWeaponOwnedView ProfileWeaponOwnedView;

struct RecordFrontendFillTrialPresetWeaponRows;
typedef struct RecordFrontendFillTrialPresetWeaponRows RecordFrontendFillTrialPresetWeaponRows;
#endif
