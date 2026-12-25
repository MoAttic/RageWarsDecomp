#ifndef COMMON_BREAKABLE_HITS_H
#define COMMON_BREAKABLE_HITS_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
struct Trigger;


struct ModelBlend;

extern float k_breakableDamageScale;


struct BreakableHitContext;
/**
 * The level actor as hit handling reads it, with its team ids and hit counters.
 * @behavior Hit handling MUST destroy the actor once a hit limit is passed.
 */
struct BreakableHitContext {
    /** Actor kind. @behavior Hit handling MUST NOT change it. */
    u8 kind;
    /** Actor team. @behavior Hit handling MUST NOT change it. */
    s8 team;
    /** Second spawn selector. @behavior Hit handling MUST NOT change it. */
    char spawnSecond;
    /** Render pass. @behavior Hit handling MUST NOT change it. */
    s8 renderPass;
    /** Model index. @behavior Hit handling MUST NOT change it. */
    s16 modelIndex;
    /** World position. @behavior Hit effects MUST spawn here. */
    CVector3 position; /* 0x8 */
    /** Model word. @behavior Hit handling MUST NOT change it. */
    s32 model;
    /** Actor definition. @behavior Its flags MUST select the hit rule. */
    char *descriptor; /* 0x18 */
    /** Second position. @behavior Hit handling MUST NOT change it. */
    CVector3 secondPosition;
    /** Motion angles. @behavior Hit handling MUST NOT change it. */
    CVector3 motionAngles;
    /** Attached object. @behavior Hit handling MUST NOT change it. */
    void *attached;
    /** Motion state word. @behavior Hit handling MUST NOT change it. */
    s32 motionState;
    /** Motion index. @behavior Hit handling MUST NOT change it. */
    s32 motionIndex;
    /** Floor height. @behavior Hit handling MUST NOT change it. */
    f32 floorHeight;
    /** Floor direction. @behavior Hit handling MUST NOT change it. */
    CVector3 floorDirection;
    /** Model scale. @behavior Hit handling MUST NOT change it. */
    CVector3 scale;
    /** Rotation. @behavior Hit handling MUST NOT change it. */
    CQuatern rotation;
    /** Heading. @behavior Hit handling MUST NOT change it. */
    f32 yaw;
    /** Eye height. @behavior Hit handling MUST NOT change it. */
    f32 eyeHeight;
    /** World transform. @behavior Hit handling MUST NOT change it. */
    f32 transform[16];
    /** Animation matrices. @behavior Hit handling MUST NOT change it. */
    void *animationMatrices;
    /** Alternate matrix word. @behavior Hit handling MUST NOT change it. */
    s32 alternateAnimationMatrices;
    /** Shadow object. @behavior Hit handling MUST NOT change it. */
    void *shadow;
    u8 padBeforeResource[4];
    /** Model resource. @behavior Hit handling MUST NOT change it. */
    s32 resource;
    /** Resource key. @behavior Hit handling MUST NOT change it. */
    s32 resourceKey;
    /** Animation key. @behavior Hit handling MUST NOT change it. */
    s32 animationKey;
    /** Resource flags. @behavior Hit handling MUST NOT change it. */
    s32 resourceFlags;
    /** Resource alignment. @behavior Hit handling MUST NOT change it. */
    s32 resourceAlignment;
    /** Resource handle. @behavior Hit handling MUST NOT change it. */
    s32 resourceHandle;
    /** Resource state. @behavior Hit handling MUST NOT change it. */
    s32 resourceState;
    /** Resource window. @behavior Hit handling MUST NOT change it. */
    s32 resourceWindow;
    /** Actor type. @behavior Hit handling MUST NOT change it. */
    u16 type;
    /** Forced destruction flag. @behavior A value of 1 MUST destroy the actor on any hit. */
    s8 forced; /* 0xE6 */
    /** World bounds. @behavior Hit handling MUST NOT change it. */
    Box bounds;
    /** Actor flags. @behavior Hit rules MUST test them before destroying. */
    s32 flags; /* 0x100 */
    /** Scaled hit count that destroys the actor. @behavior Damage past it MUST destroy the actor. */
    f32 hitLimit; /* 0x104 */
    /** First team allowed to damage. @behavior Damage from other teams MUST be tested against it. */
    s16 teamIdFirst; /* 0x108 */
    /** Second team allowed to damage. @behavior Damage from other teams MUST be tested against it. */
    s16 teamIdSecond; /* 0x10A */
    /** Hits taken. @behavior Each counted hit MUST raise it. */
    s16 hitCount; /* 0x10C */
    /** Animation pending byte. @behavior Hit handling MUST NOT change it. */
    s8 animationPending;
    /** Animation changed byte. @behavior Hit handling MUST NOT change it. */
    s8 animationChanged;
    u8 padBeforeAnimationReference[8];
    /** Animation reference. @behavior Hit handling MUST NOT change it. */
    s32 animationReference;
    u8 padBeforeFlaggedHitCount[0x10];
    /** Hits taken from flagged damage. @behavior Each flagged hit MUST raise it. */
    s16 flaggedHitCount; /* 0x12C */
    u8 padBeforeFlaggedHitLimit[6];
    /** Flagged hit count that destroys the actor. @behavior Flagged damage past it MUST destroy the actor. */
    f32 flaggedHitLimit; /* 0x134 */
};


struct ActorMotionState;

struct Dest;


struct ActorMotionState;
struct LevelActor;

extern float k_actionMotionThreshold;


struct ActorMotionState;

struct BreakableHitContext;
typedef struct BreakableHitContext BreakableHitContext;


struct LevelActor;


struct ActionFadeInput;
struct Lookup;

/**
 * The leading words of an intelligence record, ahead of its type settings.
 * @behavior The type settings MUST follow at the next word boundary.
 */
typedef struct IntelligenceHead {
    /** Intelligence type. @behavior MUST select the settings layout. */
    s32 kind;
    /** Intelligence flags. @behavior MUST match the intelligence record. */
    s32 flags;
    /** Squared level of detail distance. @behavior MUST match the intelligence record. */
    f32 lodDistanceSquared;
    /** Definition id. @behavior MUST match the intelligence record. */
    s16 id;
    /** Model. @behavior MUST match the intelligence record. */
    u8 model;
    /** Second model. @behavior MUST match the intelligence record. */
    u8 secondModel;
    /** Shadow model. @behavior MUST match the intelligence record. */
    u8 shadowModel;
    /** Second shadow model. @behavior MUST match the intelligence record. */
    u8 secondShadowModel;
    /** Texture. @behavior MUST match the intelligence record. */
    u8 texture;
} IntelligenceHead;

/**
 * Definition of an action actor: the intelligence record head and its action settings.
 * @behavior Setup MUST take the flags and the idle and go animations from it.
 */
typedef struct BreakableDefinition {
    /** Intelligence record head. @behavior MUST precede the type settings. */
    IntelligenceHead head;
    /** Action flags. @behavior Setup MUST test them before enabling behaviour. */
    s32 flags;
    /** Collision radius. @behavior MUST match the action record. */
    f32 radius;
    /** Collision height. @behavior MUST match the action record. */
    f32 height;
    /** Idle animation. @behavior The kind 10 state callback MUST return it. */
    s16 idleAnimation;
    /** Idle model. @behavior MUST match the action record. */
    u8 idleModel;
    /** Idle texture. @behavior MUST match the action record. */
    u8 idleTexture;
    /** Distance that starts the action. @behavior MUST match the action record. */
    f32 autoGoRadius;
    /** Active animation. @behavior Zero MUST leave the actor indestructible. */
    s16 goAnimation;
} BreakableDefinition;
#endif
