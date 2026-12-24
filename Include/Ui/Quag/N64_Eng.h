#ifndef UI_QUAG_N64_ENG_H
#define UI_QUAG_N64_ENG_H
#include "types.h"
#include "Common/record.h"
#include "Menu/gfx.h"
#include "menu.h"
#include "Common/menu_screen_elements.h"

/**
 * A numeric menu widget seen by its hold repeat handlers.
 * @behavior Holds the children that the command handlers dim or highlight, the value range and the repeat state that a held control steps.
 */
typedef struct CommandListController {
    struct Widget widget; /* 0x00: tree links; the child list holds the command entries */
    s32 linkedScreen; /* 0x3C: screen the default select action opens when widget flag 0x10 is set, 0 for none */
    MenuElementHandler handler; /* 0x40: the widget's own event handler, or 0 */
    struct RecordN64EngCreateNumericWidget *childWidget; /* 0x44: widget that shows the value */
    s32 repeatCount; /* 0x48: ticks the control has been held */
    s32 maximumValue; /* 0x4C: largest value */
    s32 minimumValue; /* 0x50: smallest value */
    s32 wrapEnabled; /* 0x54: non-zero wraps past either end */
    s32 value; /* 0x58: current value */
    s32 stepState; /* 0x5C: 0 steps down, 1 steps up, 2 is idle */
} CommandListController;
extern u32 g_numericWidgetClipLeft;
extern u32 g_numericWidgetClipTop;
extern u32 g_numericWidgetClipRight;
extern u32 g_numericWidgetClipBottom;
extern void N64Eng_SetClipBounds(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
/* Elapsed game time in seconds; callers must preserve the floating return ABI. */
extern f64 N64Eng_GetTimeSeconds(void);

extern void N64Eng_RenderNoop(void);
extern void N64Eng_ResetRenderState(void);

extern void N64Eng_AdvanceFrameCounter(void);
extern void N64Eng_RegisterNumericWidgetClass(void);



extern s32 N64Eng_DispatchNumericWidgetEvent(struct Tree *widget, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
extern void N64Eng_DecrementNumericWidget(void *widget);
void N64Eng_GetClipBounds(s32 *leftOut, s32 *topOut, s32 *rightOut, s32 *bottomOut);
#endif
