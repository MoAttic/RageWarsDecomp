#ifndef COMMON_SESSION_STATE_H
#define COMMON_SESSION_STATE_H
#include "types.h"
#include "Common/shared_gameslot.h"

struct CMenu_t;
/**
 * The open menus of one owner: an intrusive list of menu nodes and the slot the next menu takes.
 * @behavior Head of the on-screen menu list, with its link offsets, live node count and list rotation.
 */
typedef struct MessageList {
    /** Newest menu of the list. @behavior Null when the list is empty. */
    struct CMenu_t *head;
    /** Oldest menu of the list. @behavior Drawing starts here. */
    struct CMenu_t *tail;
    /** Byte offset of the previous link inside a node. @behavior Set when the list is initialized. */
    s32 prevOffset;
    /** Byte offset of the next link inside a node. @behavior Set when the list is initialized. */
    s32 nextOffset;
    /** Number of linked menus. @behavior Zero while no menu is open. */
    s32 flag;
    /** Slot given to the next menu. @behavior Cycles from 0 to 3 as menus are added. */
    s16 rotation;
} MessageList;

struct GameSessionState;
typedef struct GameSessionState GameSessionState;
/**
 * The fallback camera message list, the globals up to the game settings and the settings record, as one run of memory.
 * @behavior Game session record that combines the message list, session settings and match rules at their measured offsets.
 */
struct GameSessionState {
    /** Menus owned by the session. @behavior The round clock waits while any menu is open. */
    MessageList messages;
    char pad18[0xCAC - 0x18];
    /** Start of the game settings record. @behavior MUST sit at the game settings address. */
    Shared_Game settings;
};
#endif
