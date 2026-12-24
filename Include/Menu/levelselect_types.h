#ifndef MENU_LEVELSELECT_TYPES_H
#define MENU_LEVELSELECT_TYPES_H
#include "types.h"
#include "Menu/built_menu.h"

/**
 * The head of the live level select menu block, up to its entry pointer.
 * @behavior Level select setup MUST reach the level selection row, entry 18, through this layout.
 */
typedef struct LevelSelectOwner {
    /** Index of the selected entry. @behavior Level select setup MUST NOT change it. */
    s16 selected;
    /** Vertical offset of the menu. @behavior Level select setup MUST NOT change it. */
    s16 y;
    /** Menu kind. @behavior Level select setup MUST NOT change it. */
    s16 kind;
    /** Allocation handle of the block. @behavior Level select setup MUST NOT release it. */
    void **allocation;
    /** Entries of the menu. @behavior MUST hold at least 19 entries. */
    MenuBuildEntry *entries;
} LevelSelectOwner;

#endif
