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
    /** Halfword hit handling does not read. @behavior Hit handling MUST NOT depend on it. */
    u16 halfAfterModelIndex;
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
    /** Word hit handling does not read. @behavior Hit handling MUST NOT depend on it. */
    s32 wordBeforeResource;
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
    /** Byte hit handling does not read. @behavior Hit handling MUST NOT depend on it. */
    u8 stateAfterForced;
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
    /** Words hit handling does not read. @behavior Hit handling MUST NOT depend on them. */
    s32 wordsBeforeAnimationReference[2];
    /** Animation reference. @behavior Hit handling MUST NOT change it. */
    s32 animationReference;
    /** Words hit handling does not read. @behavior Hit handling MUST NOT depend on them. */
    s32 wordsBeforeFlaggedHitCount[4];
    /** Hits taken from flagged damage. @behavior Each flagged hit MUST raise it. */
    s16 flaggedHitCount; /* 0x12C */
    /** Halfword hit handling does not read. @behavior Hit handling MUST NOT depend on it. */
    s16 halfAfterFlaggedHitCount;
    /** Word hit handling does not read. @behavior Hit handling MUST NOT depend on it. */
    s32 wordBeforeFlaggedHitLimit;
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
 * An actor definition as breakable setup reads it.
 * @behavior Setup MUST take flags, trigger value and health from it.
 */
typedef struct BreakableDefinition {
    /** Common definition words before the flags. @behavior Setup MUST NOT depend on them. */
    s32 wordsBeforeFlags[5];
    /** Definition flags. @behavior Setup MUST test them before enabling behaviour. */
    s32 flags; /* 0x14 */
    /** Words setup does not read. @behavior Setup MUST NOT depend on them. */
    s32 wordsBeforeTriggerValue[2];
    /** Result of the kind 10 state callback. @behavior The callback MUST return it. */
    s16 triggerValue; /* 0x20 */
    /** Halfwords setup does not read. @behavior Setup MUST NOT depend on them. */
    s16 halvesBeforeHealth[3];
    /** Starting health. @behavior Zero MUST leave the actor indestructible. */
    s16 health; /* 0x28 */
} BreakableDefinition;
#endif
