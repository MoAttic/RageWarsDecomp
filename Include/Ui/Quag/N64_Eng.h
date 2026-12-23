#ifndef UI_QUAG_N64_ENG_H
#define UI_QUAG_N64_ENG_H
#include "types.h"
#include "Common/record.h"
#include "Menu/gfx.h"

/**
 * Controller state of a command list menu.
 * @behavior Holds the hold repeat state and progress counter that the linked command handlers reset and step while a list entry is held.
 */
typedef struct CommandListController {
    u8 padding000[8];
    struct LinkedCommandEntry *entries; /* 0x08 */
    u8 padding00C[0x3C];
    s32 progress; /* 0x48 */
    u8 padding04C[0x10];
    s32 state; /* 0x5C */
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
