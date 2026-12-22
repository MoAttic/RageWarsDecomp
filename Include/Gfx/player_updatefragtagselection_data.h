#ifndef GFX_PLAYER_UPDATEFRAGTAGSELECTION_DATA_H
#define GFX_PLAYER_UPDATEFRAGTAGSELECTION_DATA_H
#include "types.h"
#include "Common/mtx.h"
#include "Common/runtime_declarations.h"
struct Player1680 {
    char pad0[0x5DC];
    struct GameplayCamera *mount;
    char pad5E0[0x1640 - 0x5E0];
    CMatrix4 views[1];
};

extern void Rect_DrawGradientRectangle(f32 x, f32 y, s32 z, f32 width, f32 height, s32 c0, s32 c1, s32 c2, s32 c3);
#endif
