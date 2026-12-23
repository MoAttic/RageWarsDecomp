#ifndef MULTI_PLAYER_SLOTS_H
#define MULTI_PLAYER_SLOTS_H
#include "types.h"

struct PlayerSlotTable;
/* The four 2920-byte multiplayer slot records the Ovldat10 overlay code walks; only the state word is read here.
   The state names are read off how the counting functions treat them (0 unused, 14 staged, 17 released). */
enum {
    PLAYER_SLOT_EMPTY = 0,
    PLAYER_SLOT_STAGED = 14,
    PLAYER_SLOT_RELEASED = 17
};

/**
 * One player slot of the setup screens.
 * @behavior Setup code reads the state of a slot through this layout.
 */
typedef struct PlayerSlot {
    u8 head[0x58];
    s32 state;
    u8 tail[0xB68 - 0x5C];
} PlayerSlot;

/**
 * Table of the four player slots.
 * @behavior Setup code walks the four player slots through this table.
 */
typedef struct PlayerSlotTable {
    PlayerSlot slots[4];
} PlayerSlotTable;

extern struct PlayerSlotTable *g_playerSlotTable;
#endif
