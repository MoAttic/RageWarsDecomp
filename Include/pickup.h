#ifndef PICKUP_H
#define PICKUP_H
#include "Common/actorrec.h"
#include "types.h"
#include "Common/response.h"
#include "Common/pickup_entry_tables.h"
struct Selection;
struct SelectionNavAppendDirectionalRouteStage;

extern int Pickup_HandleItemUpdate(void);

extern s32 Pickup_ToggleEffectAndFlash(struct Player *actorView);
#endif
