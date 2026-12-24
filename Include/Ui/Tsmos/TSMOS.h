#ifndef UI_TSMOS_TSMOS_H
#define UI_TSMOS_TSMOS_H
#include "types.h"
typedef struct StatePair StatePair;
extern u8 g_Level_GetScreenEventTableAddress[];
extern char s_frontendResourceArchiveNameEuX[];

/**
 * A pair of frontend state words.
 * @behavior Groups two related frontend state values so they are stored and passed together.
 */
struct StatePair {
    f32 value;
    s32 state;
};

extern void Tsmos_RequestFrontendShutdown(void);
extern void Tsmos_ScaleCurrentScreen(void);

extern void Tsmos_ShutdownFrontend(void);
extern void InitFrontendMenus(void);
extern void Tsmos_InitializeEuropeanFrontend(void);
#endif
