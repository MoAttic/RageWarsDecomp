#ifndef ENGINE_EVENTS_LAYOUTS_H
#define ENGINE_EVENTS_LAYOUTS_H
#include <Pr/gbi.h>
#include "types.h"
#include "Common/vector.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/model_instance.h"

/**
 * Definition of an actor as the damage code reads it.
 *
 * @behavior Lets the damage rules choose by the kind of the actor definition.
 */
typedef struct DamageDefinition {
    /** Definition kind. @behavior Kinds 1, 4, 7 and 11 MAY take damage from another team. */
    s32 kind; /* +0x00 */
} DamageDefinition;

/**
 * Playback state of one actor animation, named after the original CGameAnimateState record.
 *
 * @behavior Holds what an actor needs to play or blend one animation.
 */
typedef struct ActorAnimateState {
    /** Current frame. @behavior MUST advance while the state is active. */
    f32 frame; /* +0x00 */
    /** Animation that plays. @behavior MUST follow desiredAnimation once a blend ends. */
    s16 animation; /* +0x04 */
    /** Animation asked for. @behavior A new value MUST start a blend. */
    s16 desiredAnimation; /* +0x06 */
    /** Number of frames. @behavior MUST bound the frame. */
    s16 frameCount; /* +0x08 */
    /** Set when a loop finishes. @behavior Readers MAY test it once per frame. */
    s8 cycleCompleted; /* +0x0A */
    /** Set while the state plays. @behavior An inactive state MUST NOT advance. */
    s8 active; /* +0x0B */
    /** Frame to loop back to. @behavior MUST be applied when the animation loops. */
    s32 loopTo; /* +0x0C */
    /** Cached animation data. @behavior MAY be null before it loads. */
    void *animationData; /* +0x10 */
} ActorAnimateState;

/**
 * Behaviour state of an actor, from offset 0x170 to 0x1D8, named after the original CAI record.
 *
 * @behavior Holds the health, mode and movement targets that the AI and hit code share.
 */
typedef struct ActorIntelligence {
    /** Behaviour flag word. @behavior A landed hit MUST set bit 0x8000 on a player target. */
    u32 flags; /* +0x00 */
    /** Remaining health. @behavior Damage MUST lower it. */
    s32 health; /* +0x04 */
    /** Health at spawn. @behavior Healing MUST NOT raise health above it by default. */
    s32 startHealth; /* +0x08 */
    /** Model flag word of the actor definition. @behavior MUST follow the loaded model. */
    u32 modelFlags; /* +0x0C */
    /** Remaining tranquilizer health. @behavior MUST fall when a tranquilizing hit lands. */
    u8 tranquilizerHealth; /* +0x10 */
    /** Padding byte of the original AI record. @readers none. @behavior Callers MUST NOT rely on it. */
    u8 pad; /* +0x11 */
    /** Frames left of a flinch cooldown. @behavior MUST count down before the next flinch. */
    s8 flinchCountdown; /* +0x12 */
    /** Frames of the current flinch. @behavior MUST count down while flinching. */
    s8 flinchTime; /* +0x13 */
    /** Skeleton nodes that flinch. @behavior MUST name up to four nodes, one per byte. */
    s32 flinchNodes; /* +0x14: four node bytes */
    /** Axis of the flinch. @behavior MUST be a unit vector while flinching. */
    CVector3 flinchAxis; /* +0x18 */
    /** Head turn angle. @behavior Head tracking MUST set it. */
    f32 headTurn; /* +0x24 */
    /** Head tilt angle. @behavior Head tracking MUST set it. */
    f32 headTilt; /* +0x28 */
    /** Table of AI modes. @behavior MAY be null for an actor without AI. */
    void *modeTable; /* +0x2C */
    /** Current AI mode record. @behavior MUST follow mode. */
    void *modeInfo; /* +0x30 */
    /** Current AI mode. @behavior Mode changes MUST go through the mode table. */
    s8 mode; /* +0x34 */
    /** AI mode of the last frame. @behavior MUST be copied before mode changes. */
    s8 modeLastFrame; /* +0x35 */
    /** AI mode before the current one. @behavior MUST be kept for a return. */
    s8 modeBefore; /* +0x36 */
    /** Action of the current mode. @behavior MUST belong to the mode. */
    s8 action; /* +0x37 */
    /** Flags of the last mode. @behavior MUST be copied before the flags change. */
    u32 modeLastFrameFlags; /* +0x38 */
    /** Effect flag word of the current mode. @behavior Bits 0x4000 and 0x2000 MUST select the camera shake strength. */
    u32 modeFlags; /* +0x3C */
    /** Seconds spent in the mode. @behavior MUST reset when the mode changes. */
    f32 modeTime; /* +0x40 */
    /** Seconds spent in the action. @behavior MUST reset when the action changes. */
    f32 actionTime; /* +0x44 */
    /** Position on the last frame. @behavior MUST be stored before a move. */
    CVector3 positionLastFrame; /* +0x48 */
    /** Position the actor wants to reach. @behavior Path code MUST steer toward it. */
    CVector3 desiredPosition; /* +0x54 */
    /** Heading on the last frame. @behavior MUST be stored before a turn. */
    f32 rotationYLastFrame; /* +0x60 */
    /** Seconds spent moving. @behavior MUST reset when the actor stops. */
    f32 moveTime; /* +0x64 */
} ActorIntelligence;

/**
 * Actor or effect as the damage and hit reaction code reads it.
 *
 * @behavior Views a level actor or particle through the fields that the damage rules and feedback code use.
 * @note A particle shares only the header and flags; properties and owner are its own at those offsets.
 */
typedef struct DamageActor {
    /** Actor category. @behavior 1 MUST mean a player and 2 an effect with an owner. */
    u8 category; /* +0x000 */
    /** Model number. @behavior The damage rules MUST NOT compare it; they compare team. */
    s8 modelNumber; /* +0x001 */
    /** Shadow model number. @behavior The damage code MUST leave it unchanged. */
    s8 shadowModelNumber; /* +0x002 */
    /** Texture number. @behavior The damage code MUST leave it unchanged. */
    s8 textureNumber; /* +0x003 */
    /** Effect kind. @behavior Kind 20 MUST NOT hurt a definition kind 1 victim on team 202. */
    u16 kind; /* +0x004 */
    /** World position. @behavior A turn toward the dealer MUST aim at this point. */
    CVector3 position; /* +0x008 */
    /** Collision region that holds the actor. @behavior MAY be null. */
    void *currentRegion; /* +0x014 */
    /** Definition of the actor. @behavior MUST NOT be null for an actor that takes part in damage. */
    DamageDefinition *definition; /* +0x018 */
    /** Motion and resource block. @behavior Knockback MUST change its velocity and heading. */
    ActorInstanceBody body; /* +0x01C */
    /** Team or type identifier. @behavior Actors with equal values MUST NOT hurt each other outside local play. */
    u16 team; /* +0x0E4 */
    /** Number of animations. @behavior MUST be set when the animation resources load. */
    u8 animationCount; /* +0x0E6 */
    /** Number of models. @behavior MUST be set when the model index loads. */
    u8 modelCount; /* +0x0E7 */
    /** World-space bounding box. @behavior The visibility scan MUST test this box. */
    Box bounds; /* +0x0E8 */
    /** Actor flag word. @behavior Bits 0x300000 MUST mark a player actor and 0x310000 a damageable one. */
    u32 flags; /* +0x100 */
    /** Playing animation. @behavior The animation update MUST advance it. */
    ActorAnimateState currentAnimation; /* +0x104 */
    /** Property word of an effect, the first frame of the blend animation of a level actor.
     *  @behavior Bit 0x40 MUST stop an effect from hurting its owner. */
    u32 *properties; /* +0x118 */
    /** Blend animation numbers of a level actor. @behavior The damage code MUST leave them unchanged. */
    s16 blendAnimation;
    /** Animation the blend moves to. @behavior The damage code MUST leave it unchanged. */
    s16 blendDesiredAnimation;
    /** Frames of the blend animation. @behavior The damage code MUST leave it unchanged. */
    s16 blendFrameCount; /* +0x120 */
    /** Loop flag of the blend animation. @behavior The damage code MUST leave it unchanged. */
    s8 blendCycleCompleted; /* +0x122 */
    /** Set while the blend plays. @behavior The damage code MUST leave it unchanged. */
    s8 blendActive; /* +0x123 */
    /** Loop frame of the blend animation. @behavior The damage code MUST leave it unchanged. */
    s32 blendLoopTo; /* +0x124 */
    /** Data of the blend animation. @behavior MAY be null. */
    void *blendAnimationData; /* +0x128 */
    /** Owner of an effect, the blend length of a level actor. @behavior MAY be null; a player owner MUST pass the
     *  team rules. */
    struct DamageActor *owner; /* +0x12C */
    /** Weight of the blend. @behavior MUST run from 0 to 1. */
    f32 blender; /* +0x130 */
    /** Position of the blend. @behavior MUST advance while blending. */
    f32 blendPosition; /* +0x134 */
    /** Frame the blend starts at. @behavior MUST be set when a blend starts. */
    u8 blendStart; /* +0x138 */
    /** Frame the blend ends at. @behavior MUST be set when a blend starts. */
    u8 blendFinish; /* +0x139 */
    /** Shadow opacity. @behavior Drawing MUST scale the shadow by it. */
    u8 shadowAlpha; /* +0x13A */
    /** Ribbons that hold this actor. @behavior A retired actor MUST wait until it reaches 0. */
    u8 activeRibbons; /* +0x13B */
    /** Double-buffered lights. @behavior The buffer in use MUST follow the lighting buffer index. */
    Lights1 lights[2]; /* +0x140 */
    /** Behaviour state. @behavior The hit code MUST read and set its flags. */
    ActorIntelligence intelligence; /* +0x170 */
    /** Player that controls the actor. @behavior MUST be set for a player actor. */
    struct Player *player; /* +0x1D8 */
} DamageActor;

/**
 * Impulse scale of a radial push.
 *
 * @behavior Passes the signed impulse byte of a damage packet as one word.
 */
typedef union PushScale {
    /** Impulse byte. @behavior The push MUST read the scale through this member. */
    s8 value;
    /** Bytes of the packet word that carries the impulse. @behavior It MUST give the union a size of four bytes.
     *  @readers Events_ComputeRadialImpulse */
    u8 packetBytes[4];
} PushScale;
#endif
