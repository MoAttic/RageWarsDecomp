#ifndef FRONTEND_PLAYER_MENU_RECORDS_H
#define FRONTEND_PLAYER_MENU_RECORDS_H
#include "types.h"
#include "Common/level_actor.h"
#include "Common/vector.h"

/**
 * Fade widget that a menu screen keeps as its parent menu, in fade widget layout.
 * @behavior Screens MUST align their list to the height of the listed widget.
 */
struct MenuFrontendUpdatePlayModeMenu {
    /** Parent in the widget tree. @behavior MUST NOT be null once inserted. */
    struct MenuWidget *parent;
    /** Next widget under the parent. @behavior MAY be null. */
    struct MenuWidget *sibling;
    /** First child widget. @behavior MUST be null for a fade widget. */
    struct MenuWidget *child;
    /** Resource id of the widget. @behavior MUST select the fade class. */
    s16 resource;
    /** Widget class. @behavior MUST select the fade handlers. */
    u16 kind;
    /** Opacity of the widget. @behavior SHOULD follow the fade. */
    u8 alpha;
    /** Widget state flags. @behavior MUST be kept in step with visibility. */
    u16 flags;
    /** Horizontal position. @behavior Layout MAY move it. */
    s16 x;
    /** Vertical position. @behavior Layout MAY move it. */
    s16 y;
    /** Width in pixels. @behavior Layout MAY read it. */
    s16 width;
    /** Height in pixels. @behavior Layout MAY read it. */
    s16 height;
    /** Horizontal draw offset of the widget header. @behavior Drawing MUST add it. */
    s16 offsetX;
    /** Vertical draw offset of the widget header. @behavior Drawing MUST add it. */
    s16 offsetY;
    /** Horizontal fade progress. @behavior The fade handler MUST step it while running. */
    f32 progressX;
    /** Vertical fade progress. @behavior The fade handler MUST step it while running. */
    f32 progressY;
    /** Scale switch of the widget header. @behavior Zero MUST draw at natural size. */
    s32 scaled;
    /** Corner colours. @behavior The fade handler MAY recolour them. */
    u32 colours[4];
    /** Screen the default select action opens. @behavior A value of 0 MUST mean none. */
    s32 linkedScreen;
    /** The widget's own event handler. @behavior It MAY be null. */
    s32 (*handler)(void *element, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
    /** Frame widget the menu fades in. @behavior Screens MUST read its height to place their list. */
    struct MenuWidget *list;
};

/**
 * Initialization status of one controller: id, team and slot.
 * @behavior Controller startup MUST fill all members of a reported controller.
 */
struct ControllerInitStatusBytes {
    /** Device type id. @behavior MUST identify the attached device. */
    u16 id;
    /** Status byte stored for the team. @behavior SHOULD be read only after a successful probe. */
    u8 team;
    /** Error or slot byte. @behavior MUST be zero when the probe succeeded. */
    u8 slot;
};

typedef struct ControllerInitStatusBytes ControllerInitStatusBytes;

/**
 * One 0x70 byte character row seen from its unlock key.
 * @behavior Unlock lookups MUST compare the key and MUST step by the row size.
 */
struct FrontendKeySlotEntry {
    /** Achievement key that unlocks the character. @behavior MUST be unique among the seventeen rows. */
    s32 key;
    /** Portrait image id. @behavior Result and selection rows MUST show it. */
    s32 portrait;
    /** Preview model scale for each player panel. @behavior MUST be indexed by player. */
    f32 scale[4];
    /** Preview camera distance for each player panel. @behavior MUST be indexed by player. */
    f32 distance[4];
    /** Preview model position for each player panel. @behavior MUST be indexed by player. */
    CVector3 position[4];
    /** Preview light for each player panel. @behavior MUST be indexed by player. */
    s32 light[4];
    /** Name of the character. @behavior Readers MUST treat it as a terminated string. */
    const char *name;
    /** Character key leading the following row. @behavior Key lookups MAY read it through their own symbol. */
    s32 nextCharacterKey;
};

/**
 * A 400 byte stride over the saved player profiles.
 * @behavior Indexing MUST step by one whole profile.
 */
struct PlayerRecord {
    /** Profile bytes from the addressed member onward. @behavior Bit tests MUST stay inside the profile bit fields. */
    char data[400];
};

typedef struct PlayerRecord PlayerRecord;

/**
 * Head of a player profile up to its control mode.
 * @behavior The profile menu MUST choose its label from the mode.
 */
struct RecordCMenuProfileUpdateProfileModeLabel {
    /** Totals cleared each round. @behavior MUST be reset when a round starts. */
    s16 roundTotals[6];
    /** Per round counters. @behavior MUST be reset when a round starts. */
    s16 roundCounts[4][8];
    /** Owned flag for each weapon. @behavior MUST be nonzero for an owned weapon. */
    u8 weapons[22];
    /** Level at which each item is equipped. @behavior MUST match the owned weapons. */
    u8 loadoutLevels[22];
    /** First navigation reset flag. @behavior MAY request a navigation reset on load. */
    u8 loadFlagFirst;
    /** Horizontal look sensitivity. @behavior View updates MUST apply it. */
    u8 yawSensitivity;
    /** Stick sensitivity. @behavior Input building MUST apply it. */
    u8 sensitivity;
    /** Control mode. @behavior MUST select one of the profile mode labels. */
    s8 mode;
};

/**
 * Head of a player record up to its profile pointer.
 * @behavior The profile menu MUST read the profile through this player.
 */
struct OwnerCMenuProfileUpdateProfileModeLabel {
    /** The two actor parts of the player. @behavior MUST lead the player record. */
    LevelActor actorParts[2];
    /** Actor state of the player. @behavior MAY be ignored by the menu. */
    s32 actorState;
    /** Player slot. @behavior MUST index the player tables. */
    s32 slot;
    /** Profile of the player. @behavior MUST NOT be null while the menu is open. */
    struct RecordCMenuProfileUpdateProfileModeLabel *record;
};
typedef struct OwnerCMenuProfileUpdateProfileModeLabel OwnerCMenuProfileUpdateProfileModeLabel;

#endif
