#ifndef RENDER_PLAYER_CONTROLLER_RESET_VIEWS_H
#define RENDER_PLAYER_CONTROLLER_RESET_VIEWS_H
#include "types.h"
struct RouteCursorState;
extern void Playerai_InitializeRouteCursor(struct RouteCursorState *cursorState, s32 initialState, void *position);
#include "types.h"
struct RouteCursorState;

#include "Common/graphics_matrix_and_vector_math.h"
#include "Engine/scene.h"
#include "types.h"
#include "Common/small_records.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"

struct CMatrix4;

struct PlayerMarkerPrismView;
/**
 * Player fields of the marker prism.
 * @behavior Controller reset reads the marker and writes the view and marker matrices through this layout.
 */
struct PlayerMarkerPrismView {
    char pad0[0x1214];
    s32 marker;
    char pad1218[0x147C - 0x1218];
    s32 second;
    char pad1480[0x1500 - 0x1480];
    UnitMtx views[2];
    UnitMtx markers[2];
};

extern float g_playerInitialAimScale;

struct RouteCursorState;
typedef struct RouteCursorState RouteCursorState;

extern float g_playerHeightScalePair_us;

extern float g_playerAnimatedSpriteScaleYZ;

struct Cursor;
/**
 * Animation cursor.
 * @behavior Animation code reads the state, clip, frame and previous frame of the cursor from this record.
 */
struct Cursor {
    s8 state;
    u8 clip;
    s16 frame;
    s16 previous;
};

extern float g_playerInitialMotionScale;

struct Cursor;
typedef struct Cursor Cursor;

struct RouteCursorState;
#include "Common/route_cursor.h"
#include "Particle/particle_updatesystem.h"

struct PlayerMarkerPrismView;
typedef struct PlayerMarkerPrismView PlayerMarkerPrismView;

/**
 * Compact animation state of a player.
 * @behavior Animation code reads the state, active flag, cursor, flags and clip from this record.
 */
typedef struct CompactAnimationState {
    s32 state;
    s32 active;
    u8 reserved8[4];
    s16 cursor;
    u8 flags;
    u8 reservedF[3];
    s8 clip;
    u8 reserved13;
} CompactAnimationState;

/**
 * Sprite driven by an animation.
 * @behavior Animation code reads the model, matrices, scale, pitch, yaw, position and active flag of the sprite from this record.
 */
typedef struct AnimationSprite {
    u8 reserved0[8];
    s32 model;
    u8 reservedC[4];
    u8 matrices[2][0x40];
    f32 scaleX, scaleY, scaleZ;
    f32 pitch, yaw;
    u8 reservedA4[4];
    CVector3 position;
    s32 active;
} AnimationSprite;


#include "Ai/Player/playerai_findtransientplayer.h"
extern s32 g_teamScores[];

struct Player;
s32 Playerai_SelectCharacterSound(struct Player *, s32);
void Playerai_ResetDamageTimers(s32);

extern void Geometry_SetPrimitiveAlphaOverride(s32 enabled, s32 alpha);

#endif
