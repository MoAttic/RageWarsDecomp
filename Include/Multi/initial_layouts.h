#ifndef MULTI_INITIAL_LAYOUTS_H
#define MULTI_INITIAL_LAYOUTS_H
#include "types.h"
#include "Menu/built_menu.h"

#if (defined(VERSION_EU) || defined(VERSION_EU_X))

/**
 * Game over menu whose second entry is hidden by the timer reset.
 * @behavior The reset MUST clear only the highlight bit of that entry.
 */
typedef struct HolderMultiResetPlayerGameOverTimer {
    struct MenuBuildState menu; /* entries[1].flags is changed */
} HolderMultiResetPlayerGameOverTimer;
#endif
#endif
