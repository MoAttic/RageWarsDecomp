#ifndef MULTI_INITIAL_LAYOUTS_H
#define MULTI_INITIAL_LAYOUTS_H
#include "types.h"
#include "Menu/built_menu.h"

#if (defined(VERSION_EU) || defined(VERSION_EU_X))
/**
 * Holder of the game over timer owner.
 * @behavior The timer reset reaches its owner through this layout.
 */
typedef struct HolderMultiResetPlayerGameOverTimer {
    struct MenuBuildState menu;
} HolderMultiResetPlayerGameOverTimer;
#endif
#endif
