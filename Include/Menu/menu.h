#ifndef MENU_MENU_H
#define MENU_MENU_H
#include "types.h"
#include "data_overlay_layouts.h"
#include "Common/menu_initializeoptionsscene.h"
struct SwizzledImageView;
struct MenuValueStepView;
extern void MarkMenuEventHandled(void);
extern s32 Menu_GetElementHandlerFlags(s32);
extern u32 Menu_GetBlockedScreenOwner(void);
s32 Menu_GetFocusedElementId(void);

#if (defined(VERSION_US_REV1))
extern char g_Frontend_AnimateSlotSelectionMenuAddress[];
#endif



extern const char g_resultPreviewNumberFormat[];

extern f32 g_trackSplineRangeScale;

extern u8 g_controllerPakFilenameAlphabet[];

extern const f32 g_pakMenuAnimationLimits[4];

/* The four menu player panel rectangles (left, top, right, bottom), one per player view. */
extern OverlayScissorRect g_menuPlayerScissorRects[4];

extern const char g_menuText[];

extern f64 Gfx_GetNormalizedCounter(void);

extern s32 Menu_ClassifyResourceRange(s32);

typedef struct InitView { char pad0[4]; u32 flags; char pad8[0xF4]; f32 x, y, z; } InitView;

extern void Menu_AdvanceTextRows(void);

s32 Menu_AnimateTabOptionsMenu(void);

extern void Menu_CommitOptionsPage(void);

s32 Menu_CreateSettingsPage(void);

s32 Menu_FinishTabOptionsTransition(void *item, s32 eventId, s32 event);

extern void Menu_SwitchToOptionsScreen(void);

extern s32 Note_DeleteNote(s32 ch, s32 index);

extern s32*g_optionsImageTransition;

extern s32 Note_IsChannelReady(s32 ch);
#endif
