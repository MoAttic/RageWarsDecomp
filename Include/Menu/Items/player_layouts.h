#ifndef MENU_ITEMS_PLAYER_LAYOUTS_H
#define MENU_ITEMS_PLAYER_LAYOUTS_H
#include "types.h"

typedef struct {
    char pad0[0x10];
    char **text;
} PartnerStatusDescriptor;
typedef struct {
    char pad0[0x18];
    PartnerStatusDescriptor *field;
} PartnerStatusItem;
typedef struct {
    char pad0[0x1C];
    Player *player;
} PartnerStatusMenuContext;
#endif
