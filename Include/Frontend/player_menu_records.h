#ifndef FRONTEND_PLAYER_MENU_RECORDS_H
#define FRONTEND_PLAYER_MENU_RECORDS_H
#include "types.h"

/**
 * Partial view of the play mode menu whose list widget pointer sits at offset 0x44.
 * @behavior Gives the play mode update access to the list widget it highlights.
 */
struct MenuFrontendUpdatePlayModeMenu {
    char pad[0x44];
    struct MenuWidget *list;
};

/**
 * Partial view of a controller record whose port number sits at offset 4.
 * @behavior Lets the player menus read which controller port a record belongs to.
 */
struct ControllerPortView {
    u8 pad0[4];
    s8 controllerPort;
};
typedef struct ControllerPortView ControllerPortView;

/**
 * Four bytes of controller initialization status holding an id, a team and a slot.
 * @behavior Reports which id, team and slot a controller took when the player menus initialized it.
 */
struct ControllerInitStatusBytes {
    u16 id;
    u8 team;
    u8 slot;
};

typedef struct ControllerInitStatusBytes ControllerInitStatusBytes;

/**
 * One 0x70 byte key unlock entry that leads with its key value.
 * @behavior Lets the unlock screen read the key id of each entry in the key table.
 */
struct FrontendKeySlotEntry {
    s32 key;
    char pad[0x70 - 4];
};

/**
 * Partial view of a 0x96 byte player slot whose active flag sits at offset 0x78.
 * @behavior Lets the slot counter tell which player slots are in use.
 */
struct PlayerFrontendCountOpenPlayerSlots {
    char pad0[0x78];
    u8 active;
    char pad79[0x96 - 0x79];
};

/**
 * One saved player profile of 400 bytes.
 * @behavior Holds a player profile as one block that the profile menus copy to and from the controller pak.
 */
struct PlayerRecord {
    char data[400];
};

typedef struct PlayerRecord PlayerRecord;

/**
 * Partial view of a profile record whose mode byte sits at offset 0x7B.
 * @behavior Lets the profile menu read the mode that decides which label it shows.
 */
struct RecordCMenuProfileUpdateProfileModeLabel {
    char pad[0x7B];
    s8 mode;
};

/**
 * Partial view of the profile menu whose profile record pointer sits at offset 0x5D8.
 * @behavior Gives the label update access to the profile record the menu currently shows.
 */
struct OwnerCMenuProfileUpdateProfileModeLabel {
    char pad[0x5D8];
    struct RecordCMenuProfileUpdateProfileModeLabel *record;
};
typedef struct OwnerCMenuProfileUpdateProfileModeLabel OwnerCMenuProfileUpdateProfileModeLabel;

#endif
