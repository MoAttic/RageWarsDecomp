#ifndef AI_PLAYER_LAYOUTS_H
#define AI_PLAYER_LAYOUTS_H
#include "types.h"
#include "Common/vector.h"

/**
 * A color of a level region.
 * @behavior Each channel runs from 0 to 255.
 */
typedef struct RegionColor {
    u8 r; /**< Red. */
    u8 g; /**< Green. */
    u8 b; /**< Blue. */
    u8 a; /**< Alpha. */
} RegionColor;

/**
 * The attributes of a level region, as the level data stores them.
 * @behavior A jump pad travel moves the player toward jumpPadEnd along an arc of jumpPadHeight over jumpPadTime.
 */
struct RegionSet {
    RegionColor fogColor; /**< Fog color. */
    RegionColor waterColor; /**< Water color. */
    s32 fogStart; /**< Fog start distance. */
    s32 waterStart; /**< Underwater fog start distance. */
    f32 farClip; /**< Far clip distance. */
    f32 fieldOfView; /**< Field of view. */
    f32 waterFarClip; /**< Underwater far clip distance. */
    f32 waterFieldOfView; /**< Underwater field of view. */
    f32 waterElevation; /**< Height of the water surface. */
    f32 blendLength; /**< Time to blend into the region. */
    f32 deathTimeDelay; /**< Delay before the region kills. */
    f32 cameraVertEyeOffset; /**< Camera eye height offset. */
    f32 cameraMovementScaler; /**< Camera movement scale. */
    CVector3 jumpPadEnd; /**< Position a jump pad throws the player to. */
    f32 jumpPadHeight; /**< Height of the jump arc. */
    s32 flags; /**< Region flags. */
    u16 warpId; /**< Warp the region leads to. */
    u16 pressurePlateSoundNumber; /**< Sound of a pressure plate. */
    u16 saveCheckpointId; /**< Checkpoint the region saves. */
    u16 pressureId; /**< Pressure event id. */
    u16 deathHitPoints; /**< Damage the region deals. */
    u16 flags2; /**< Second flag set. */
    u16 flags3; /**< Third flag set. */
    u16 skyLayers; /**< Sky layers shown. */
    u8 groundMaterial; /**< Ground material. */
    u8 wallMaterial; /**< Wall material. */
    u8 musicId; /**< Music of the region. */
    u8 ambientSounds; /**< Ambient sound set. */
    u8 mapColor; /**< Color on the map. */
    u8 currentStrength; /**< Water current strength. */
    u8 jumpPadTime; /**< Jump pad flight time in 15 tick units. */
    s8 currentDirectionX; /**< Water current x. */
    s8 currentDirectionY; /**< Water current y. */
    s8 currentDirectionZ; /**< Water current z. */
    u16 weatherId; /**< Weather of the region. */
};
#endif
