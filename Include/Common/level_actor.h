#ifndef COMMON_LEVEL_ACTOR_H
#define COMMON_LEVEL_ACTOR_H
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/particle_lighting.h"
#include "Common/actor_definition.h"
#include "Common/route_cursor.h"
struct ActorDefinitionHeader;
typedef struct LevelActor LevelActor;

/**
 * @behavior Collision settings an actor moves with. Holds the collision parameter word that actor motion saves and restores.
 */
struct CollisionInfo {
    u8 reservedBytes0[8];
    FloatOrWord collisionParams; /* 0x8 */
};

/**
 * @behavior Collision resource of an actor. Holds the collision settings the actor moves with.
 */
struct ActorCollisionResource {
    u8 reservedBytes0[0xC];
    struct CollisionInfo *collisionInfo; /* 0xC */
};

/* Set on an actor in LevelActor.flags while it is visible. */
#define ACTOR_FLAG_VISIBLE 0x80000000
/**
 * @behavior Runtime record of one actor in the level, holding kind, team, position, rotation, model and resource keys, animation state, bounds, lighting, AI mode and update callbacks.
 */
struct LevelActor {
    u8 kind;
    s8 team;
    char spawnSecond;
    s8 renderPass;
    s16 modelIndex;
    u16 pad6;
    CVector3 position0;
    union { s32 model; u16 *modelIds; }; /* 0x14 */
    struct ActorDefinitionHeader *definition; /* 0x18 */
    CVector3 position1;
    CVector3 motionAngles; /* 0x28 */
    void *attached; /* 0x34 */
    s32 motionState; /* 0x38 */
    s32 motionIndex; /* 0x3C */
    f32 floorHeight; /* 0x40 */
    CVector3 floorDirection; /* 0x44 */
    CVector3 scale; /* 0x50 */
    CQuatern rotation;
    f32 yaw; /* 0x6C */
    f32 eyeHeight; /* 0x70 */
    f32 transform[16]; /* 0x74 */
    void *animationMatrices; /* animation matrix buffer */
    s32 alternateAnimationMatrices;
    void *shadow; /* 0xBC */
    void *displayList; /* 0xC0: display list of the instance */
    s32 resource; /* 0xC4 */
    s32 resourceKey; /* 0xC8 */
    s32 animationKey; /* 0xCC */
    s32 resourceFlags; /* 0xD0 */
    s32 resourceAlignment; /* 0xD4 */
    s32 resourceHandle; /* 0xD8 */
    s32 resourceState; /* 0xDC */
    s32 resourceWindow; /* 0xE0 */
    u16 type; /* 0xE4 */
    u8 stateE6;
    u8 stateE7;
    Box bounds; /* 0xE8: world-space box the visibility scan tests */
    s32 flags; /* 0x100 */
    f32 animationTime; /* 0x104 */
    s16 animation; /* 0x108 */
    s16 nextAnimation; /* 0x10A */
    u8 pad10C[2];
    s8 animationPending; /* 0x10E */
    s8 animationChanged; /* 0x10F */
    u8 pad110[8];
    s32 animationReference; /* Gastate_ResetAnimationReference */
    u8 pad11C[0x12C - 0x11C];
    /** Player that fired a projectile actor. @behavior MAY be null. */
    struct Player *projectileOwner; /* 0x12C: the player that fired a projectile actor */
    u8 pad130[0x138 - 0x130];
    u8 state138;
    u8 state139;
    u8 shadowAlpha; /* 0x13A */
    u8 ribbonReferenceCount; /* 0x13B: ribbons holding this level actor */
    u8 pad13C[4];
    Shared_ParticleLighting lighting[2]; /* 0x140 */
    s32 behaviorFlags; /* 0x170 */
    union {
        /** Active state word. @behavior MUST be above zero while the actor is active. */
        s32 active;
        /** Remaining health of a player with 8 fraction bits. @behavior MUST mirror the player health. */
        s32 actorHealth;
    }; /* 0x174 */
    u8 pad178[4];
    s32 mask;
    u8 pad180[0x1C];
    /** Animation table of a weapon part. @behavior MUST drive its states. */
    struct AiBehaviourTable *animationTable; /* 0x19C: weapon part animation table */
    union { s32 collisionEnabled; struct ActorCollisionResource *collisionResource; }; /* 0x1A0 */
    union { u8 aiMode; s8 animationMarker; };
    s8 animationState; /* 0x1A5 */
    u8 pad1A6[0xA];
    f32 motionThreshold; /* 0x1B0 */
    u8 pad1B4[4];
    CVector3 aimPosition; /* 0x1B8 */
    CVector3 referencePosition; /* 0x1C4: reset alongside position0 for menu rendering */
    u8 pad1D0[4];
    f32 holdTime; /* 0x1D4 */
    union {
        /** Linked actor. @behavior MAY be null. */
        void *controller;
        /** Player a damage source actor links to. @behavior MAY be null. */
        struct Player *linkedPlayer;
    }; /* 0x1D8 */
    u8 pad1DC[0x14];
    char *lockOn; /* 0x1F0 */
    u16 *previousModel; /* 0x1F4: the model the actor stood on before its last move */
    u8 pad1F8[0xC];
    struct RouteCursorState routeCursor; /* 0x204: Playerai_InitializeRouteCursor */
    f32 targetHeading; /* 0x20C */
    u8 pad210[0x238 - 0x210];
    union { s16 animationType; u16 typeId; }; /* +0x238: Barrel_GetFacingSide tests the active animation */
    s8 lean; /* 0x23A */
    union {
        /** Update counter. @behavior MUST advance with updates. */
        u8 updateCount;
        /** Signed busy flag of a weapon part. @behavior MUST be nonzero while it is busy. */
        s8 busy;
    }; /* 0x23B */
    s32 actionReady; /* 0x23C */
    u8 pad240[8];
    CVector3 attachmentPosition; /* 0x248: Ghot attachment world point, particle steering target */
    CVector3 attachmentDirection; /* 0x254: Ghot emission direction */
    CVector3 secondaryAttachmentPosition; /* 0x260: Ghot secondary attachment world point */
    u8 pad26C[4];
    u8 effectMode; /* 0x270 */
    u8 pad271[0xB];
    void *update; /* 0x27C */
    void *table280;
    void (*contactCallback)(void *, void *, struct CollisionInfo *); /* 0x284 */
    void (*projectileContactCallback)(struct LevelActor *, s32 *, void *); /* 0x288 */
    void (*controllerUpdate)(void *, void *); /* 0x28C */
    union {
        /** Handler table of the actor. @behavior MUST stay valid while the actor lives. */
        void *table290;
        /** Animation count of a weapon part. @behavior MUST alias table290. */
        s32 weaponAnimationCount;
    }; /* 0x290 */
    union { f32 pitch; s32 pitchActive; }; /* 0x294 */
    /** Spin of the weapon part. @behavior The weapon MUST advance it. */
    f32 weaponSpin; /* 0x298: weapon state spin */
    u8 pad29C[8];
    f32 restPitch; /* 0x2A4 */
    /** Reset word of the weapon state. @behavior A weapon switch MUST clear it. */
    s32 weaponReset; /* 0x2A8: weapon state reset word */
    s32 gear; /* player actor offset 0x594 */
    u8 pad2B0[4];
    /** Set when an owned effect asks for a reset. @behavior The weapon MUST consume it. */
    s32 effectResetFlag; /* 0x2B4: owned effect completion requests a reset */
    /** Charge of the weapon. @behavior Firing MUST consume it. */
    f32 charge; /* 0x2B8 */
    /** Ammo type granted when an owned effect finishes. @behavior MUST pair with the reward amount. */
    s32 ammoRewardType; /* 0x2BC: ammo granted when the owned effect finishes */
    /** Ammo granted when an owned effect finishes. @behavior MUST be added once. */
    s32 ammoRewardAmount; /* 0x2C0 */
    u8 pad2C4[0x2E0 - 0x2C4];
    s32 renderFlags; /* 0x2E0 */
    s32 flags2E4;
};
#endif
