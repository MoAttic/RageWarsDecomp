#ifndef DATA_OVERLAYS_DEBUG_CONSTANTS_H
#define DATA_OVERLAYS_DEBUG_CONSTANTS_H
#include "types.h"

#if defined(VERSION_US_REV1)
extern char g_dirBlueLabelText[16];
#endif
#if defined(VERSION_US_REV1)
extern char s_shadowsText[24];
#endif
#if defined(VERSION_US_REV1)
extern char s_thirdPersonDebugText[24];
#endif

extern unsigned char g_debuglinkTextBytes[];

extern char addrLow_Triggered_SelectMotionSound[];

extern char addrLow_Weapon_InitializeChargeAndLoopSound[];

extern char addrLow_Weapon_PlayStartupCue80C[];

extern char g_Gsky_FloorSurfaceNoOpAddress[];

extern u8 g_backdropTextLines[1092];

extern void * k_weaponResourceBehaviorPointers[];
#endif
