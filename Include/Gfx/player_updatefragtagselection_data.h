#ifndef GFX_PLAYER_UPDATEFRAGTAGSELECTION_DATA_H
#define GFX_PLAYER_UPDATEFRAGTAGSELECTION_DATA_H
#include "types.h"
#include "Common/mtx.h"
#include "Common/runtime_declarations.h"
#include "Menu/gfx.h"
typedef struct Player1680 Player1680;
/**
 * Player fields used by the frag tag selection.
 * @behavior The frag tag selection reads the camera mount and the view matrices through this layout.
 */
struct Player1680 {
    char pad0[0x5DC];
    struct GameplayCamera *mount;
    char pad5E0[0x1640 - 0x5E0];
    CMatrix4 views[1];
};

#endif
