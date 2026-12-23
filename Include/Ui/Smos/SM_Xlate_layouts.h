#ifndef UI_SMOS_SM_XLATE_LAYOUTS_H
#define UI_SMOS_SM_XLATE_LAYOUTS_H
#include "types.h"

/**
 * Header of one screen definition in the menu resource archive.
 * @behavior Holds the owner id, flags, loaded resource and default focus of a screen, which the screen manager reads when it switches to that screen.
 */
struct Shared_MenuDefinition {
    u32 unknown00[3];
    s16 ownerId;
    u16 reservedWord;
    u16 reservedWord1;
    u16 flags;
    u32 reservedElements[11];
    s32 loadedResource;
    Shared_MenuDefinition *defaultFocus;
};
#endif
