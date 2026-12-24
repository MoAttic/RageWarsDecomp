#ifndef MENU_H
#define MENU_H
#include "types.h"
#include "Common/callback.h"
typedef struct MenuDrawEventArgs MenuDrawEventArgs;

/**
 * Arguments of a menu draw event.
 * @behavior Draw handlers MUST place and clip their output by the position, scale, alpha and clip region held here.
 */
struct MenuDrawEventArgs {
    s32 x; /* 0x00: draw origin */
    s32 y; /* 0x04: draw origin */
    s32 flags; /* 0x08: draw flags */
    f32 xScale; /* 0x0C: horizontal scale */
    f32 yScale; /* 0x10: vertical scale */
    u8 alpha; /* 0x14: opacity, 0 to 255 */
    s32 clipLeft; /* 0x18: first visible column */
    s32 clipRight; /* 0x1C: last visible column */
    s32 clipTop; /* 0x20: first visible row */
    s32 clipBottom; /* 0x24: last visible row */
};
extern s32 Menu_RouteElementEvent(s32 value, s32 event, s32 source, s32 active, s32 amount);

extern void Menu_GetScreenDrawOrigin(s32 *leftOut, s32 *topOut);

extern u8*g_settingsPagePrimaryLocalizedLabels[1];
extern u8*g_settingsPageSecondaryLocalizedLabels;
extern s32 Model_GetModelRecordCount(s32 *record);
#endif
