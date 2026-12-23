#ifndef MENU_ITEMS_PLAYER_LAYOUTS_H
#define MENU_ITEMS_PLAYER_LAYOUTS_H
#include "types.h"

/**
 * Partial view of a descriptor whose text list sits at offset 0x10.
 * @behavior Gives the partner status item the strings it shows.
 */
typedef struct {
    char pad0[0x10];
    char **text;
} PartnerStatusDescriptor;
/**
 * Partial view of a partner status item whose descriptor sits at offset 0x18.
 * @behavior Lets the partner status menu reach the descriptor of an item.
 */
typedef struct {
    char pad0[0x18];
    PartnerStatusDescriptor *field;
} PartnerStatusItem;
/**
 * Partial view of the partner status menu whose player pointer sits at offset 0x1C.
 * @behavior Gives the partner status handlers the player whose partner is shown.
 */
typedef struct {
    char pad0[0x1C];
    Player *player;
} PartnerStatusMenuContext;
#endif
