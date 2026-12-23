#ifndef MENU_MENU_H
#define MENU_MENU_H
#include "types.h"
#include "data_overlay_layouts.h"
#include "Common/menu_initializeoptionsscene.h"
#include "Menu/Pak/note.h"
#include "Menu/extraoptions.h"
#include "Menu/gfx.h"
#include "Menu/identifier.h"
struct SwizzledImageView;
struct MenuValueStepView;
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



/**
 * Partial view of a menu being initialized with its flag word at offset 4 and a position at 0xFC.
 * @behavior Lets menu initialization read the flags and the starting position of a menu.
 */
typedef struct InitView { char pad0[4]; u32 flags; char pad8[0xF4]; f32 x, y, z; } InitView;


s32 Menu_AnimateTabOptionsMenu(void);

extern void Menu_CommitOptionsPage(void);

s32 Menu_CreateSettingsPage(void);

s32 Menu_FinishTabOptionsTransition(void *item, s32 eventId, s32 event);

extern void Menu_SwitchToOptionsScreen(void);


extern s32*g_optionsImageTransition;

#endif
