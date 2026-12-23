#ifndef MENU_LEVELSELECT_TYPES_H
#define MENU_LEVELSELECT_TYPES_H
#include "types.h"

struct LevelSelectDescriptor;
/**
 * Partial view of a level select descriptor whose flag word sits at offset 0x2D8.
 * @behavior Tells the level select screen how a level entry is flagged.
 */
typedef struct LevelSelectDescriptor {
    u8 reservedPrefix[0x2D8];
    u32 flags;
} LevelSelectDescriptor;

/**
 * Partial view of the level select owner whose descriptor pointer sits at offset 0xC.
 * @behavior Lets the level select code reach the descriptor of the level on show.
 */
typedef struct LevelSelectOwner {
    u32 reservedPrefix[3];
    struct LevelSelectDescriptor *descriptor;
} LevelSelectOwner;

#endif
