#ifndef AI_PLAYER_UPDATEPLAYERCAMERA_H
#define AI_PLAYER_UPDATEPLAYERCAMERA_H
#include "types.h"
#include "Common/small_records.h"
#include "Common/vector.h"

struct Desc;
/**
 * The intelligence block of a player character definition.
 * @behavior Computer players read their skill, comfort ranges, weapon lists, body size and ammo caps from it.
 */
typedef struct PlayerIntelligence {
    s32 flags; /**< Intelligence flags. */
    s32 startHealth; /**< Health at spawn. */
    f32 speedScaler; /**< Movement speed scale. */
    f32 jumpScaler; /**< Jump scale. */
    f32 healHealth; /**< Health regained. */
    f32 aggressiveness; /**< Aggressiveness. */
    f32 accuracy; /**< Aim accuracy. */
    f32 awareness; /**< Awareness. */
    f32 evasiveness; /**< Evasiveness. */
    f32 seekKillZone; /**< Tendency to seek kill zones. */
    f32 avoidDeathZone; /**< Tendency to avoid death zones. */
    f32 closeAttackComfort; /**< Weight of the close attack. */
    f32 mediumAttackComfort; /**< Weight of the medium attack. */
    f32 farAttackComfort; /**< Weight of the far attack. */
    u32 weaponList[8]; /**< Preferred weapons. */
    f32 weaponAccuracy[8]; /**< Accuracy per weapon group. */
    u32 weaponCloseList[8]; /**< Weapons for close range. */
    u32 weaponMediumList[8]; /**< Weapons for medium range. */
    u32 weaponFarList[8]; /**< Weapons for far range. */
    f32 collisionRadius; /**< Collision radius. */
    f32 collisionWallRadius; /**< Collision radius against walls. */
    f32 collisionHeight; /**< Collision height. */
    f32 collisionDeadHeight; /**< Collision height when dead. */
    CVector3 scale; /**< Model scale. */
    s32 ammoMax[32]; /**< Largest ammo count per ammo slot. */
} PlayerIntelligence;
/**
 * A character definition: the common intelligence header followed by the player block.
 * @behavior Ammo limits of a character come from intelligence.ammoMax.
 */
struct Desc {
    s32 type; /**< Actor kind. */
    u32 flags; /**< Actor flags. */
    f32 lodDistanceSquared; /**< Squared level of detail distance. */
    u16 id; /**< Definition id. */
    u8 model; /**< First model. */
    u8 secondModel; /**< Second model. */
    u8 shadowModel; /**< First shadow model. */
    u8 secondShadowModel; /**< Second shadow model. */
    u8 texture; /**< Texture. */
    PlayerIntelligence intelligence; /**< Player intelligence. */
};
typedef struct Desc Desc;

#include "types.h"
struct ModelBlend;
struct Player;
struct Player;
struct ViewTuning;
extern void Player_UpdateBodyMovementAndActions(struct Player *player);
extern void Player_UpdateViewAngles(struct Player *player, struct Player *body, struct ViewTuning *tuning);
extern s32 Player_TryEnterHitReactionState(void *player, void *bodyActor);
extern s32 Player_TryThrowSelectedActor(void *playerObject, void *positionObject, s32 *stateFlags);
extern void Player_UpdateMovementSpeedFactor(void *actorView, void *bodyActor, struct ModelBlend *ground);
#endif
