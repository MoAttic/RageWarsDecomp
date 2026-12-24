#ifndef MATH_SHARED_WIDGETIDE_H
#define MATH_SHARED_WIDGETIDE_H
/* Phase1 source candidate; contract holds and immutable inputs in per-function JSON. */
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/menu_screen_elements.h"
/**
 * The head of a widget, up to its kind.
 * @behavior Lets the draw dispatcher read the kind of a widget, which selects the registered draw handler.
 */
struct Shared_WidgetIdE {
    struct Shared_WidgetIdE *parent; /* 0x00: enclosing widget */
    struct Shared_WidgetIdE *next; /* 0x04: next sibling */
    struct Shared_WidgetIdE *child; /* 0x08: first child */
    s16 id; /* 0x0C: resource id */
    u16 kind; /* 0x0E: widget class that handlers register for */
};

/**
 * Looks up the draw handler registered for a widget id among the 64 screen manager handler entries.
 * @param id Widget id to find.
 * @return The draw handler, or 0 when no entry has the id.
 * @behavior Returns the draw handler of the first screen manager entry whose id matches.
 */
static inline WidgetCallback Menu_FindKindDrawHandler(s32 id) {
    struct MenuHandlerEntry *h = g_screenManager->handlers;
    s32 i;

    for (i = 0; i < 64; i++, h++) {
        if (h->id == id) {
            return (WidgetCallback)h->draw_handler;
        }
    }
    return 0;
}

/* Finds the widget's handler by identifier and, if present, calls it with the widget and the by-value event arguments. */
#endif
