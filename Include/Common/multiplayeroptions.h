#ifndef COMMON_MULTIPLAYEROPTIONS_H
#define COMMON_MULTIPLAYEROPTIONS_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/vector4f.h"
#include "Common/resident_event_handler.h"
#include "Ai/player_updateplayercamera.h"

extern float g_movementHealthRegenerationSpeedScale;

typedef struct MovementDescriptor MovementDescriptor;

extern float g_playerDebugThrowHeadingOffset;

extern float g_playerFlyVerticalSpeedDecay;

/**
 * Movement tuning of one movement mode.
 * @behavior Thrust updates read the acceleration, limit, decay, strafe and boost values and play boostSoundId.
 */
struct SharedMovement {
    /** Forward acceleration. */
    f32 acceleration;
    /** Forward speed limit. */
    f32 speedLimit;
    /** Forward speed decay. */
    f32 speedDecay;
    /** Strafe acceleration on foot, boost speed in flight. */
    f32 strafeAccelerationOrBoostSpeed;
    /** Strafe limit on foot, boost decay in flight. */
    f32 strafeLimitOrBoostDecay;
    /** Strafe decay on foot, lift acceleration in flight. */
    f32 strafeDecayOrLiftAcceleration;
    /** Boost speed on foot, lift limit in flight. */
    f32 boostSpeedOrLiftLimit;
    /** Boost decay on foot, lift impulse in flight. */
    f32 boostDecayOrLiftImpulse;
    char pad20[0x2];
    /** Sound played by a boost or a stroke. */
    s16 boostSoundId;
};

/**
 * Movement tuning read by the climb and swim states.
 * @behavior Those states play movement.boostSoundId as their stroke sound.
 */
struct Tuning {
    /** The tuning values, laid out as a movement record. */
    struct SharedMovement movement;
};

extern float g_playerFlyNegativeYawPeriod;

#include "Common/actor_definition.h"
/**
 * Actor definition that carries a health word.
 * @behavior Health setup reads health when the definition kind has a 32 bit value.
 */
typedef struct ActorHealthDefinition {
    /** Common definition header. */
    ActorDefinitionHeader header;
    /** Starting health. */
    s32 health;
} ActorHealthDefinition;
/**
 * Pickup definition that carries a health half word.
 * @behavior Health setup reads health when the definition kind has a 16 bit value.
 */
typedef struct PickupHealthActorDefinition {
    /** Common definition header. */
    ActorDefinitionHeader header;
    /** Health value of the pickup. */
    s16 health;
} PickupHealthActorDefinition;
/**
 * Character definition as read by movement and pickup setup.
 * @behavior Movement reads speed; actor setup reads the two levels.
 */
struct MovementDescriptor {
    /** Header and health of the definition. */
    ActorHealthDefinition body;
    /** Movement speed stored in the definition. */
    f32 speed;
    u8 pad24[0x20];
    /** Secondary level of the actor. */
    u8 secondaryLevel;
    /** Level of the actor. */
    u8 level;
};

typedef struct SharedMovement SharedMovement;

extern float g_playerFlyYawInputScale;

typedef struct Tuning Tuning;

extern float g_playerFlyStrafeSpeedDecay;

extern float g_playerFlyPositiveYawPeriod;

extern float g_playerFlyLeftSpeedScale;

extern float g_movementHealthRegenerationSpeedThreshold;

extern float g_playerFlyForwardSpeedDecay;

extern float g_playerFlyRightSpeedScale;

extern float g_playerFlyPitchInputScale;

extern float g_playerFlyRiseAcceleration;

extern float g_playerDebugThrowDistance;

extern float g_hudPlayerMarkerHorizontalOffsets[];

extern float g_playerFlyReverseSpeedScale;

extern float g_playerFlyStrafeAcceleration;

extern float g_playerFlyForwardSpeedScale;

extern float g_playerFlyFallAcceleration;

#include "Weapons/aim_types.h"

extern const f32 g_playerAimSpringAcceleration;
extern const f32 g_playerAimSpringDamping;

/**
 * Leading part of a weapon information record.
 * @behavior Aim assist reads the cone angle of the selected weapon.
 */
typedef struct DraftAimWeapon {
    char pad0[0x1C];
    /** Aim assist cone angle in degrees, 0 for none. */
    f32 angle;
} DraftAimWeapon;
extern f32 Playerai_GetObjectOwnerHeight(void *);

/* Player records as the externally declared display and camera prototypes name them. */
typedef struct PlayerWeaponsUpdatePlayerCamera PlayerWeaponsUpdatePlayerCamera;
typedef struct BodyWeaponsUpdatePlayerCamera BodyWeaponsUpdatePlayerCamera;
typedef struct Shared_HudPlayer Shared_HudPlayer;

/**
 * Words the heads up display keeps in the player record beyond those the record names.
 * @behavior Player_DrawHeadsUpDisplay advances the icon frames and stores the drawn width of each ticker name here.
 */
typedef struct HudTickerWords {
    u8 pad0[0x11D0];
    /** Frame of the capture icon. */
    s32 squadFrame;
    /** Frame of the frag tag icon. */
    s32 countFrame;
    u8 pad11D8[0x1314 - 0x11D8];
    /** Drawn width of each name in the ticker. */
    s32 nameWidths[8];
} HudTickerWords;
extern f32 g_playerHeavyThrowShakeStrength;
extern f32 g_playerLightThrowShakeStrength;
struct GameplayCamera;
extern void Gsky_StartScaledShake(struct GameplayCamera *obj, f32 a, f32 b, f32 c, f32 scale, s32 value, struct CVector3_t pos);

extern s32 Frontend_GetScreenMode(void);
extern s32 Playerai_GetSelectedAmmoIcon(void *);
extern void OnScreen_StartMoverScript(void *,s32 *);
extern void OnScreen_DrawSpriteNumber(s32,f32,f32,f32,f32,s32,s32,s32);
extern s32 g_playerAmmoCounterAMoverScript[];
extern s32 g_playerAmmoCounterBMoverScript[];
extern s32 g_playerAmmoCounterCMoverScriptStandard[];
extern s32 g_playerAmmoCounterCMoverScriptAlternate[];
#endif
