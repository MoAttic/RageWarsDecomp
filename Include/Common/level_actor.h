#ifndef COMMON_LEVEL_ACTOR_H
#define COMMON_LEVEL_ACTOR_H
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/particle_lighting.h"
#include "Common/actor_definition.h"
#include "Common/route_cursor.h"
#include "Common/anim.h"
#include "Common/ccollisioninfo2_t.h"
struct ActorDefinitionHeader;
struct InteractionModeInfo;
typedef struct LevelActor LevelActor;

/* Set on an actor in LevelActor.flags while it is visible. */
#define ACTOR_FLAG_VISIBLE 0x80000000

/**
 * @behavior Runtime record of one actor in the level, holding kind, team, position, rotation, model and resource
 * keys, animation tracks, bounds, lighting, AI state and update callbacks.
 * @invariant The record is 0x2E8 bytes; the AI state starts at 0x170. pad181, pad274, pad2B0 and pad2C4 hold words no
 * code reads; pad2B0 and 0x2D8 are only cleared by Triggered_InitializeMotionState.
 */
struct LevelActor {
    /** Actor class. @behavior MUST select the class handlers. */
    u8 kind; /* 0x00 */
    /** Team of the actor. @behavior Also serves as its model variant. */
    s8 team; /* 0x01 */
    /** Spawn second of the actor. @behavior Also serves as its shadow model variant. */
    char spawnSecond; /* 0x02 */
    /** Texture pass. @behavior Drawing MUST honour it. */
    s8 renderPass; /* 0x03 */
    /** Object type. @behavior MUST select the model directory entry. */
    s16 modelIndex; /* 0x04 */
    /** World position. @behavior Movement MUST advance it. */
    CVector3 position0; /* 0x08 */
    union {
        /** Region the actor stands in, as a word. @behavior MAY be zero. */
        s32 model;
        /** Region the actor stands in, read as its identifier words. @behavior MAY be null. */
        u16 *modelIds;
    }; /* 0x14 */
    /** Actor definition. @behavior MUST stay resident while the actor lives. */
    struct ActorDefinitionHeader *definition; /* 0x18 */
    /** Velocity of the actor. @behavior Collision MAY change it. */
    CVector3 position1; /* 0x1C */
    /** Current motion point. @behavior Motion resets MUST clear it. */
    CVector3 motionAngles; /* 0x28 */
    /** Actor stood upon. @behavior MAY be null. */
    void *attached; /* 0x34 */
    /** Collision result flags. @behavior Each move MUST rewrite them. */
    s32 motionState; /* 0x38 */
    /** Ground material. @behavior Each move MUST rewrite it. */
    s32 motionIndex; /* 0x3C */
    /** Ground height. @behavior Each move MUST rewrite it. */
    f32 floorHeight; /* 0x40 */
    /** Ground normal. @behavior Each move MUST rewrite it. */
    CVector3 floorDirection; /* 0x44 */
    /** Model scale. @behavior Drawing MUST apply it. */
    CVector3 scale; /* 0x50 */
    /** Rotation onto the ground. @behavior MUST ease toward the ground orientation. */
    CQuatern rotation; /* 0x5C */
    /** Heading. @behavior Turning MUST change it. */
    f32 yaw; /* 0x6C */
    /** Collision height offset. @behavior Camera and sight tests MUST add it. */
    f32 eyeHeight; /* 0x70 */
    /** World matrix. @behavior Drawing MUST use it. */
    f32 transform[16]; /* 0x74 */
    /** Matrix buffer of this frame. @behavior MUST be resident while drawn. */
    void *animationMatrices; /* 0xB4 */
    /** Matrix buffer of the previous frame, as an address. @behavior MUST alternate with animationMatrices. */
    s32 alternateAnimationMatrices; /* 0xB8 */
    /** Shadow matrix. @behavior MAY be null. */
    void *shadow; /* 0xBC */
    /** Cached display list of the instance. @behavior MAY be null. */
    void *displayList; /* 0xC0 */
    /** Object information key. @behavior MUST name a resident resource once loaded. */
    s32 resource; /* 0xC4 */
    /** Animation set key. @behavior MUST name the animation data of the model. */
    s32 resourceKey; /* 0xC8 */
    /** Model directory key. @behavior MUST name the models of the object type. */
    s32 animationKey; /* 0xCC */
    /** Size of the object information. @behavior Cache requests MUST pass it. */
    s32 resourceFlags; /* 0xD0 */
    /** Size of the model directory. @behavior Cache requests MUST pass it. */
    s32 resourceAlignment; /* 0xD4 */
    /** Current model number. @behavior MUST index the model directory. */
    s32 resourceHandle; /* 0xD8 */
    /** Current model key. @behavior MUST follow the model number. */
    s32 resourceState; /* 0xDC */
    /** Current model size. @behavior Cache requests MUST pass it. */
    s32 resourceWindow; /* 0xE0 */
    /** Object type flag. @behavior MUST identify the actor to type specific code. */
    u16 type; /* 0xE4 */
    /** Number of animations. @behavior Animation selection MUST stay below it. */
    u8 animationCount; /* 0xE6 */
    /** Number of models. @behavior Model selection MUST stay below it. */
    u8 modelCount; /* 0xE7 */
    /** World space box. @behavior The visibility scan MUST test it. */
    Box bounds; /* 0xE8 */
    union {
        /** Actor flags. @behavior ACTOR_FLAG_VISIBLE MUST be set while visible. */
        s32 flags;
        /** The flags as weapon effects name them; bits 0x300000 mark a controlled player. @behavior MUST alias flags. */
        s32 weaponFlags;
    }; /* 0x100 */
    /** Frame position of the playing animation. @behavior Advancing the animation MUST move it. */
    f32 animationTime; /* 0x104 */
    /** Playing animation. @behavior MUST index the animation set. */
    s16 animation; /* 0x108 */
    /** Requested animation. @behavior The animator MUST switch to it. */
    s16 nextAnimation; /* 0x10A */
    /** Frame count of the playing animation. @behavior MUST bound the frame position. */
    u16 animationFrames; /* 0x10C */
    /** Cycle completed flag. @behavior MUST be set when a cycle ends. */
    s8 animationPending; /* 0x10E */
    /** Active flag of the track. @behavior MUST be nonzero after an animation change. */
    s8 animationChanged; /* 0x10F */
    /** Loop target frame of the playing animation. @behavior Looping MUST resume there. */
    s32 animationLoopFrame; /* 0x110 */
    /** Resident data of the playing animation. @behavior MUST stay resident while sampled. */
    void *animationResource; /* 0x114 */
    /** Animation blended from. @behavior MUST be sampled while a blend runs. */
    struct Anim previousTrack; /* 0x118 */
    union {
        /** Player that fired a projectile actor. @behavior MAY be null. */
        struct Player *projectileOwner;
        /** Duration of an animation blend. @behavior MUST be set when a blend starts. */
        s16 blendLength;
    }; /* 0x12C */
    /** Blend weight. @behavior MUST weight the two tracks. */
    f32 blendWeight; /* 0x130 */
    /** Progress of the blend. @behavior MUST advance until the blend length. */
    f32 blendProgress; /* 0x134 */
    /** First blend frame. @behavior Actor setup MUST clear it. */
    u8 blendStart; /* 0x138 */
    /** Last blend frame. @behavior Actor setup MUST clear it. */
    u8 blendFinish; /* 0x139 */
    /** Shadow opacity. @behavior Shadow drawing MUST apply it. */
    u8 shadowAlpha; /* 0x13A */
    /** Ribbons holding this actor. @behavior MUST count each attached ribbon. */
    u8 ribbonReferenceCount; /* 0x13B */
    /** Lights per frame buffer. @behavior Drawing MUST use the current buffer. */
    Shared_ParticleLighting lighting[2] __attribute__((aligned(8))); /* 0x140 */
    /** First word of the AI state. @behavior Actor state records MUST start here. */
    s32 behaviorFlags; /* 0x170 */
    union {
        /** Active state word. @behavior MUST be above zero while the actor is active. */
        s32 active;
        /** Remaining health of a player with 8 fraction bits. @behavior MUST mirror the player health. */
        s32 actorHealth;
    }; /* 0x174 */
    /** Health the actor starts with. @behavior Applying the definition MUST set it. */
    s32 startHealth; /* 0x178 */
    /** Model flags of the AI state. @behavior Damage and drawing code MAY test them. */
    s32 mask; /* 0x17C */
    /** Tranquilizer health. @behavior Applying the definition MUST set it. */
    u8 tranqHealth; /* 0x180 */
    u8 pad181;
    /** Frames left in a flinch. @behavior An impact MUST start it. */
    s8 flinchCountdown; /* 0x182 */
    /** Length of the flinch. @behavior Actor setup MUST give it a default. */
    s8 flinchTime; /* 0x183 */
    /** Skeleton nodes that flinch. @behavior A value of -1 MUST mean no node. */
    s8 flinchNode[4]; /* 0x184 */
    /** Axis the flinch turns around. @behavior An impact MUST set it. */
    CVector3 flinchAxis; /* 0x188 */
    /** Head turn. @behavior Actor setup MUST clear it. */
    f32 headTurn; /* 0x194 */
    /** Head tilt. @behavior Actor setup MUST clear it. */
    f32 headTilt; /* 0x198 */
    /** Mode table of the actor. @behavior MUST drive its states. */
    struct AiBehaviourTable *animationTable; /* 0x19C */
    union {
        /** Nonzero when a mode entry is set. @behavior Callers MUST test it before moving with contacts. */
        s32 collisionEnabled;
        /** Entry of the running mode. @behavior MAY be null. */
        struct InteractionModeInfo *modeInfo;
    }; /* 0x1A0 */
    union {
        /** Running mode. @behavior State requests MUST set it. */
        u8 aiMode;
        /** Running mode read as signed. @behavior MUST alias aiMode. */
        s8 animationMarker;
    }; /* 0x1A4 */
    /** Mode of the last frame. @behavior -1 MUST force a mode entry. */
    s8 animationState; /* 0x1A5 */
    /** Mode before a state request. @behavior A request MUST save the running mode here. */
    s8 modeBefore; /* 0x1A6 */
    /** Running action of the mode. @behavior Targeting code MAY disable targeting through it. */
    u8 action; /* 0x1A7 */
    /** Mode flags of the last frame. @behavior MUST hold the flags replaced on a mode change. */
    u32 modeLastFrameFlags; /* 0x1A8 */
    /** Flags of the running mode. @behavior MUST come from the mode entry. */
    u32 modeFlags; /* 0x1AC */
    /** Time spent in the mode. @behavior A mode change MUST reset it. */
    f32 motionThreshold; /* 0x1B0 */
    /** Time spent in the action. @behavior MUST advance with updates. */
    f32 actionTime; /* 0x1B4 */
    /** Position of the last frame. @behavior Actor setup MUST seed it from the spawn position. */
    CVector3 aimPosition; /* 0x1B8 */
    /** Desired position. @behavior Menu rendering MUST reset it with position0. */
    CVector3 referencePosition; /* 0x1C4 */
    /** Heading of the last frame. @behavior Platforms MAY keep their height here. */
    f32 yawLastFrame; /* 0x1D0 */
    /** Time spent moving. @behavior MUST advance while the actor moves. */
    f32 holdTime; /* 0x1D4 */
    union {
        /** Linked leader actor. @behavior MAY be null. */
        void *controller;
        /** Player a damage source actor links to. @behavior MAY be null. */
        struct Player *linkedPlayer;
        /** The linked record as an opaque pointer. @behavior MUST alias controller. */
        void *entity;
    }; /* 0x1D8 */
    /** Offset added to a tracked goal. @behavior Actor setup MUST clear it. */
    CVector3 targetOffset; /* 0x1DC */
    /** Actor locked onto. @behavior MAY be null. */
    struct LevelActor *targetOverride; /* 0x1E8 */
    /** Time left on the lock. @behavior A positive value MUST count down and release it. */
    f32 targetOverrideTime; /* 0x1EC */
    /** Target picked by sight. @behavior MAY be null. */
    char *lockOn; /* 0x1F0 */
    /** Region the actor stood in before its last move. @behavior Contact moves MUST record it. */
    u16 *previousModel; /* 0x1F4 */
    /** Actor the path leads to. @behavior MAY be null. */
    struct LevelActor *pathTarget; /* 0x1F8 */
    /** Heading of the path goal. @behavior Goal resolving MUST update it. */
    f32 pathYaw; /* 0x1FC */
    /** Height of the path goal. @behavior Goal resolving MUST update it. */
    f32 pathHeight; /* 0x200 */
    /** Cursor over the followed route. @behavior Player AI MUST initialize it. */
    struct RouteCursorState routeCursor; /* 0x204 */
    /** Heading at spawn. @behavior Return behaviour MUST turn toward it. */
    f32 targetHeading; /* 0x20C */
    /** Position at spawn. @behavior MUST be the base of platform motion. */
    CVector3 startPosition; /* 0x210 */
    /** Region at spawn. @behavior MAY be null. */
    void *startRegion; /* 0x21C */
    /** Position to return to. @behavior The home goal MUST aim at it. */
    CVector3 leashPosition; /* 0x220 */
    /** Region of the leash position. @behavior MAY be null. */
    void *leashRegion; /* 0x22C */
    /** Animation speed of the actor. @behavior Actor setup MUST give it 1. */
    f32 animationSpeed; /* 0x230 */
    /** Animation speed of the mode entry. @behavior A mode change MUST update it. */
    f32 modeAnimationSpeed; /* 0x234 */
    union {
        /** Animation type of the mode. @behavior Facing tests MAY read it. */
        s16 animationType;
        /** Animation type read unsigned. @behavior MUST alias animationType. */
        u16 typeId;
    }; /* 0x238 */
    /** Selected animation index. @behavior MUST follow the requested animation. */
    s8 lean; /* 0x23A */
    union {
        /** Update counter. @behavior MUST advance with updates. */
        u8 updateCount;
        /** Signed busy flag of a weapon part. @behavior MUST be nonzero while it is busy. */
        s8 busy;
    }; /* 0x23B */
    /** Readiness word of the running action. @behavior Actions MUST test it before acting. */
    s32 actionReady; /* 0x23C */
    /** Time spent in a death region. @behavior Actor setup MUST clear it. */
    f32 deathRegionTimer; /* 0x240 */
    /** Time left on fire. @behavior Actor setup MUST clear it. */
    f32 onFireTimer; /* 0x244 */
    /** World point of the attachment. @behavior Particle steering MUST aim at it. */
    CVector3 attachmentPosition; /* 0x248 */
    /** Emission direction of the attachment. @behavior MUST follow the attachment. */
    CVector3 attachmentDirection; /* 0x254 */
    /** World point of the second attachment. @behavior MUST follow the model. */
    CVector3 secondaryAttachmentPosition; /* 0x260 */
    /** Looping sound held by the actor. @behavior MUST be stopped when the state ends. */
    void *attachedLoopingSound; /* 0x26C */
    /** Alternate model selector. @behavior Effects MUST test it. */
    u8 effectMode; /* 0x270 */
    /** Severed limb bits. @behavior A value of -1 MUST mean none recorded. */
    s16 limbStatus; /* 0x272 */
    u8 pad274[4];
    /** Advance callback. @behavior The state MUST install it before updates. */
    void *advance; /* 0x278 */
    /** Draw callback. @behavior MAY be null. */
    void *update; /* 0x27C */
    /** Health decrease callback table. @behavior MUST be installed by the state. */
    void *table280; /* 0x280 */
    /** Contact callback. @behavior MAY be null. */
    void (*contactCallback)(void *, void *, struct CCollisionInfo2_t *); /* 0x284 */
    /** Particle hit callback. @behavior MAY be null. */
    void (*projectileContactCallback)(struct LevelActor *, s32 *, void *); /* 0x288 */
    /** Orientation callback. @behavior MUST rebuild the world matrix. */
    void (*controllerUpdate)(void *, void *); /* 0x28C */
    union {
        /** Special effects handler table. @behavior MUST stay valid while the actor lives. */
        void *table290;
        /** Animation count of a weapon part. @behavior MUST alias table290. */
        s32 weaponAnimationCount;
    }; /* 0x290 */
    union {
        /** Pitch of the actor. @behavior Class handlers MAY reuse the word. */
        f32 pitch;
        /** The same word as an integer. @behavior MUST alias pitch. */
        s32 pitchActive;
    }; /* 0x294 */
    /** Spin of the weapon part. @behavior The weapon MUST advance it. */
    f32 weaponSpin; /* 0x298 */
    union {
        /** Charge a weapon starts with. @behavior Fire state setup MUST set it. */
        f32 initialCharge;
        /** Shots left on a sentry turret. @behavior Zero or less MUST retire it. */
        s32 remainingCount;
    }; /* 0x29C */
    union {
        /** Charge level of the held weapon. @behavior Fire state setup MUST clear it. */
        f32 fireChargeLevel;
        /** The same word as an integer. @behavior MUST alias fireChargeLevel. */
        s32 fireChargeWord;
    }; /* 0x2A0 */
    /** Rest pitch of the weapon. @behavior The weapon MUST ease back to it. */
    f32 restPitch; /* 0x2A4 */
    /** Reset word of the weapon state. @behavior A weapon switch MUST clear it. */
    s32 weaponReset; /* 0x2A8 */
    /** Gear word of a player actor. @behavior Player code MUST keep it with the part. */
    s32 gear; /* 0x2AC */
    u8 pad2B0[4];
    /** Set when an owned effect asks for a reset. @behavior The weapon MUST consume it. */
    s32 effectResetFlag; /* 0x2B4 */
    /** Charge of the weapon. @behavior Firing MUST consume it. */
    f32 charge; /* 0x2B8 */
    /** Ammo type granted when an owned effect finishes. @behavior MUST pair with the reward amount. */
    s32 ammoRewardType; /* 0x2BC */
    /** Ammo granted when an owned effect finishes. @behavior MUST be added once. */
    s32 ammoRewardAmount; /* 0x2C0 */
    u8 pad2C4[0x2DC - 0x2C4];
    /** Timer of an opened platform. @behavior Motion setup MUST clear it. */
    s32 openTimer; /* 0x2DC */
    /** Render flags. @behavior A mode change MUST keep only the persistent bits. */
    s32 renderFlags; /* 0x2E0 */
    /** Second render flag word. @behavior Drawing MAY test it. */
    s32 flags2E4; /* 0x2E4 */
};
#endif
