#ifndef ENGINE_EVENTS_LAYOUTS_H
#define ENGINE_EVENTS_LAYOUTS_H
#include "types.h"
#include "Common/vector.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/gameplay_camera.h"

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
 * Actor or effect as the damage code reads it.
 *
 * @behavior Views a level actor or particle through the fields that the damage rules test.
 */
typedef struct DamageActor {
    /** Actor category. @behavior 1 MUST mean a player and 2 an effect with an owner. */
    u8 category; /* +0x000 */
    /** Team byte of the level actor record. @behavior The damage rules MUST NOT compare it; they compare team. */
    s8 levelTeam; /* +0x001 */
    /** Second spawn byte of the level actor record. @behavior The damage code MUST leave it unchanged. */
    char spawnSecond; /* +0x002 */
    /** Render pass of the level actor record. @behavior The damage code MUST leave it unchanged. */
    s8 renderPass; /* +0x003 */
    /** Effect kind. @behavior Kind 20 MUST NOT hurt a definition kind 1 victim on team 202. */
    u16 kind; /* +0x004 */
    /** World position. @behavior MUST hold the current position of the actor. */
    CVector3 position; /* +0x008 */
    /** Model word of the level actor record. @behavior The damage code MUST leave it unchanged. */
    s32 model; /* +0x014 */
    /** Definition of the actor. @behavior MUST NOT be null for an actor that takes part in damage. */
    DamageDefinition *definition; /* +0x018 */
    char pad1C[0xC8]; /* +0x01C */
    /** Team or type identifier. @behavior Actors with equal values MUST NOT hurt each other outside local play. */
    u16 team; /* +0x0E4 */
    /** Entry count of section 1 of the animation pack. @behavior MUST be set when the animation resources load. */
    u8 animationSectionCount; /* +0x0E6 */
    /** Count word of the animation model index resource. @behavior MUST be set when that resource loads. */
    u8 animationModelCount; /* +0x0E7 */
    /** World-space bounding box. @behavior The visibility scan MUST test this box. */
    Box bounds; /* +0x0E8 */
    /** Actor flag word. @behavior Bits 0x300000 MUST mark a player actor and 0x310000 a damageable one. */
    u32 flags; /* +0x100 */
    char pad104[0x14]; /* +0x104 */
    /** Property word of an effect. @behavior Bit 0x40 MUST stop the effect from hurting its owner. */
    u32 *properties; /* +0x118 */
    char pad11C[0x10]; /* +0x11C */
    /** Owner of an effect. @behavior MAY be null; a player owner MUST pass the team rules. */
    struct DamageActor *owner; /* +0x12C */
    char pad130[0xA8]; /* +0x130 */
    /** Player that controls the actor. @behavior MUST be set for a player actor. */
    struct ReactionPlayer *player; /* +0x1D8 */
} DamageActor;

/**
 * Player as the hit reaction reads it.
 *
 * @behavior Gives the reaction the camera to shake and the sound base of the hit player.
 */
typedef struct ReactionPlayer {
    char pad000[0x5DC]; /* +0x000 */
    /** Camera that follows the player. @behavior MAY be null; a null camera MUST skip the view effects. */
    GameplayCamera *camera; /* +0x5DC */
    char pad5E0[0xB8]; /* +0x5E0 */
    /** Sound id base of the player's character. @behavior Hit clips MUST add their offset to it. */
    s32 sound; /* +0x698 */
} ReactionPlayer;

/**
 * Actor as the hit reaction reads it.
 *
 * @behavior Views a level actor through the fields that the knockback and feedback code uses.
 */
typedef struct ReactionActor {
    /** Actor category. @behavior 1 MUST mean a player. */
    u8 category; /* +0x000 */
    /** Team byte of the level actor record. @behavior The reaction MUST leave it unchanged. */
    s8 levelTeam; /* +0x001 */
    /** Second spawn byte of the level actor record. @behavior The reaction MUST leave it unchanged. */
    char spawnSecond; /* +0x002 */
    /** Render pass of the level actor record. @behavior The reaction MUST leave it unchanged. */
    s8 renderPass; /* +0x003 */
    /** Model index of the level actor record. @behavior The reaction MUST leave it unchanged. */
    s16 modelIndex; /* +0x004 */
    /** World position. @behavior The turn toward the dealer MUST aim at this point. */
    CVector3 position; /* +0x008 */
    /** Model word of the level actor record. @behavior The reaction MUST leave it unchanged. */
    s32 model; /* +0x014 */
    /** Definition of the actor. @behavior Kinds 1 and 11 MUST receive the impulse. */
    DamageDefinition *definition; /* +0x018 */
    /** Velocity of the actor. @behavior A landed hit MUST add the impulse to it. */
    CVector3 velocity; /* +0x01C */
    /** Motion angles of the level actor record. @behavior The reaction MUST leave them unchanged. */
    CVector3 motionAngles; /* +0x028 */
    /** Actor the record is attached to. @behavior MAY be null. */
    void *attached; /* +0x034 */
    /** Motion state of the level actor record. @behavior The reaction MUST leave it unchanged. */
    s32 motionState; /* +0x038 */
    /** Motion index of the level actor record. @behavior The reaction MUST leave it unchanged. */
    s32 motionIndex; /* +0x03C */
    /** Height of the floor below the actor. @behavior The reaction MUST leave it unchanged. */
    f32 floorHeight; /* +0x040 */
    /** Direction of the floor below the actor. @behavior The reaction MUST leave it unchanged. */
    CVector3 floorDirection; /* +0x044 */
    /** Scale of the actor. @behavior The reaction MUST leave it unchanged. */
    CVector3 scale; /* +0x050 */
    /** Orientation of the actor. @behavior The reaction MUST leave it unchanged. */
    CQuatern rotation; /* +0x05C */
    /** Heading of the actor. @behavior Turning toward the dealer MUST add to it. */
    f32 turn; /* +0x06C */
    char pad70[0x90]; /* +0x070 */
    /** Actor flag word. @behavior Bits 0x300000 MUST mark a player actor. */
    u32 flags; /* +0x100 */
    char pad104[0x6C]; /* +0x104 */
    /** Event flag word. @behavior A landed hit MUST set bit 0x8000 on a player target. */
    u32 eventFlags; /* +0x170 */
    char pad174[0x38]; /* +0x174 */
    /** Effect flag word. @behavior Bits 0x4000 and 0x2000 MUST select the camera shake strength. */
    u32 effectFlags; /* +0x1AC */
    char pad1B0[0x28]; /* +0x1B0 */
    /** Player that controls the actor. @behavior MUST be set for a player actor. */
    ReactionPlayer *player; /* +0x1D8 */
} ReactionActor;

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
