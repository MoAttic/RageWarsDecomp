#ifndef FRONTEND_EQUIP_H
#define FRONTEND_EQUIP_H
#include "Pr/ultratypes.h"
#include "types.h"

extern void Equip_LoadEquipmentSelections(s32);
extern void Equip_ShowEquipChoice(s32, s32, s32);
extern void Equip_MoveEquipmentColumn(s32, s32);
extern void Equip_CycleEquipmentChoice(s32, s32);
extern void Equip_ActivateEquipmentPanel(int);
extern void Equip_ApplySelectedPlayerLoadouts(void);
s32 Frontend_ConfirmEquipmentSelection(void *element, void *eventId, s32 event);

#endif
