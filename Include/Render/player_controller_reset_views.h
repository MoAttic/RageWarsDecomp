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
#include "Common/actor_definition.h"
#include "Common/mtx.h"

struct CMatrix4;

extern float g_playerInitialAimScale;

struct RouteCursorState;

extern float g_playerHeightScalePair_us;

extern float g_playerAnimatedSpriteScaleYZ;

struct Cursor;
/**
 * Animation cursor.
 * @behavior Animation code reads the state, clip, frame and previous frame of the cursor from this record.
 */
struct Cursor {
    s8 state; /**< Cursor state. */
    u8 clip; /**< Clip being played. */
    s16 frame; /**< Current frame. */
    s16 previous; /**< Frame before the last advance. */
};

extern float g_playerInitialMotionScale;

struct Cursor;
typedef struct Cursor Cursor;

struct RouteCursorState;
#include "Common/route_cursor.h"
#include "Engine/particle.h"

/**
 * An actor definition header being reset to its defaults.
 * @behavior Initialization zeroes the kind, character and first selector, opens the gate and sets the send selector to -1.
 */
typedef struct CompactAnimationState {
    ActorDefinitionHeader definition; /**< The header being reset. */
} CompactAnimationState;

/**
 * Sprite driven by an animation.
 * @behavior Animation code reads the model, matrices, scale, pitch, yaw, position and active flag from this
 * record, which lies over a player's HUD effect block.
 */
typedef struct AnimationSprite {
    s32 slot; /**< Effect slot. */
    s32 owner; /**< Effect owner. */
    s32 model; /**< Model to draw; 0 draws nothing. */
    Mtx matrices[2]; /**< Fixed point transforms, one per display buffer. */
    f32 scaleX; /**< Scale x. */
    f32 scaleY; /**< Scale y. */
    f32 scaleZ; /**< Scale z. */
    f32 pitch; /**< Pitch angle. */
    f32 yaw; /**< Yaw angle. */
    s32 phase; /**< Effect phase. */
    CVector3 position; /**< Position. */
    s32 active; /**< Nonzero while shown. */
} AnimationSprite;


#include "Ai/Player/playerai_findtransientplayer.h"
extern s32 g_teamScores[];

struct Player;
s32 Playerai_SelectCharacterSound(struct Player *, s32);
void Playerai_ResetDamageTimers(s32);

extern void Geometry_SetPrimitiveAlphaOverride(s32 enabled, s32 alpha);

#endif
