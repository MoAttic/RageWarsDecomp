#ifndef UI_TSMOS_TSMOS_ACTIVATECONTROLLERSTATE_H
#define UI_TSMOS_TSMOS_ACTIVATECONTROLLERSTATE_H
#include "Pr/ultratypes.h"
#include "types.h"

extern void Tsmos_DeactivateControllerState(void);
void Tsmos_ActivateControllerState(void);
extern s32 Tsmos_IsFrontendActive(void);
extern void Tsmos_SetMenuModelFlag(s32 enabled);
extern int Tsmos_GetMenuModelFlag(void);

#endif
