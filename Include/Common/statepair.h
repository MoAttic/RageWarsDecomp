#ifndef COMMON_STATEPAIR_H
#define COMMON_STATEPAIR_H
#include "types.h"
#include "Common/selectionscreenstate.h"
#include "menu.h"
#include "Common/menu_screen_elements.h"

struct StatePair;
struct MenuSliderWidget;
extern struct StatePair g_frontendTimerState;

extern int g_frontendTransitionCountdown;

/**
 * A slider widget seen by the list input handlers.
 * @behavior Holds the entry widgets that the handlers dim and the step mode that a held control sets.
 */
struct CommandListMenu {
    struct Widget widget; /* 0x00: tree links; the child list holds the entries */
    s32 linkedScreen; /* 0x3C: screen the default select action opens when widget flag 0x10 is set, 0 for none */
    MenuElementHandler handler; /* 0x40: the widget's own event handler, or 0 */
    struct MenuSliderWidget *bar; /* 0x44: slider bar */
    s32 length; /* 0x48: bar length */
    s32 count; /* 0x4C: number of items */
    s32 item; /* 0x50: selected item */
    s32 mode; /* 0x54: 0 steps down, 1 steps up, 2 is idle */
};


struct Widget;
void Tsmos_ScaleWidgetTree(struct Widget *, struct Widget *);

extern void Stage_StartConfiguredMatch(void);
#endif
