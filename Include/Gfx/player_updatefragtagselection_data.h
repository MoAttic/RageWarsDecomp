#ifndef GFX_PLAYER_UPDATEFRAGTAGSELECTION_DATA_H
#define GFX_PLAYER_UPDATEFRAGTAGSELECTION_DATA_H
#include "types.h"
#include "Common/mtx.h"
#include "Common/runtime_declarations.h"
#include "Common/aiprofile.h"
#include "Menu/gfx.h"
typedef struct Player1680 Player1680;
/**
 * A player record with the per view matrices at its tail laid over it.
 * @behavior Eye marker code reads the camera through player and writes the view matrix of the current buffer.
 */
struct Player1680 {
    union {
        struct Player player; /**< The player record. */
        struct {
            u8 pad0[0x1640];
            CMatrix4 views[1]; /**< Fixed point view matrices, one per display buffer. */
        };
    };
};

#endif
