#ifndef COMMON_GAMEPLAY_MOVEMENT_H
#define COMMON_GAMEPLAY_MOVEMENT_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/level_actor.h"
/* Shared records retained from origin/legacy include/shared and Player_UpdateBodyMovementAndActions_GameplayMovement.c. */

typedef struct Shared_Model Shared_Model;
/**
 * The head of a level region as body movement reads it.
 * @behavior The flags MUST select how movement treats the region.
 */
struct Shared_Model {
    /** Region set of the region. @behavior MUST select the region attributes. */
    u16 kind;
    /** Region flag bits. @behavior Movement MUST test them for the standing region. */
    u16 flags;
};


#include "Common/level_placement.h"


#include "Common/shared_scratch.h"


typedef struct Shared_StateInfo Shared_StateInfo;
/**
 * One movement state of a player: its handlers, flag word and animation.
 * @behavior Entering a state MUST run its enter handler and then load its sequence flags and animation.
 */
struct Shared_StateInfo {
    /** Entry handler. @behavior MUST run when the state is entered, unless null. */
    void (*enter)(void *, void *);
    /** Frame handler. @behavior MUST run each frame in the state, unless null. */
    void (*update)(void *, void *);
    union {
        /** Flag word of the state. @behavior Movement MAY change its bits. */
        s32 *flags;
        /** Flag word seen as the action physics it starts. @behavior MUST alias flags. */
        struct PlayerActionPhysics *physics;
    };
    /** Sequence flags of the state. @behavior MUST be loaded when the state is entered. */
    s32 sequenceFlags;
    /** Animation of the state. @behavior Zero MUST keep the current animation. */
    s32 animation;
    /** Sixth word of a table entry, not decoded. @behavior MUST keep the entry 24 bytes long. */
    s32 pad14;
};


/**
 * The death damage and second flag set of a level region, as one word.
 * @behavior The word test MUST see the second flag set in its low half.
 */
typedef union RegionDamageWord {
    /** The whole word. @behavior View turning MUST test it in one load. */
    u32 word;
    /** The two region fields. @behavior MUST follow the region attribute order. */
    struct {
        /** Damage the region deals. @behavior MUST match the region attributes. */
        u16 deathHitPoints;
        /** Second flag set. @behavior MUST match the region attributes. */
        u16 flags2;
    } fields;
} RegionDamageWord;


typedef struct Shared_PickupDef Shared_PickupDef;
/**
 * Definition of a placed warp entrance: the intelligence record head and its warp settings.
 * @behavior A player within the collision radius MUST be moved to the destination.
 */
struct Shared_PickupDef {
    /** Intelligence type. @behavior MUST select the settings layout. */
    s32 kind;
    /** Intelligence flags. @behavior Bit 2 MUST disable the entrance. */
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
    /** Warp flags. @behavior MUST match the warp entrance record. */
    s32 warpFlags;
    /** Collision radius. @behavior A player closer than this MUST warp. */
    f32 radius;
    /** Collision height. @behavior MUST match the warp entrance record. */
    f32 height;
    /** Destination id. @behavior MUST name the placement the player is moved to. */
    s32 item;
};


typedef struct Shared_Pickup Shared_Pickup;
/**
 * A placed warp entrance actor.
 * @behavior Its definition MUST be read as a warp entrance definition.
 */
struct Shared_Pickup {
    /** The level actor. @behavior Its position MUST be compared with the player. */
    LevelActor actor;
};


typedef struct Shared_Profile Shared_Profile;
/**
 * A player profile as the profile menu reads its quantity.
 * @behavior The menu MUST show the profile quantity.
 */
struct Shared_Profile {
    /** Profile bytes read through the full profile record. @behavior MUST precede the quantity. */
    u8 pad0[0x83];
    /** Selected quantity. @behavior MUST select the menu label. */
    u8 quantity;
};




/* Each version links the start of the word table. The sound occupies the low half. */
extern const s32 k_Ovldat6EncodedWords[];
/**
 * Reads the sound value of a word table entry: the low half of the encoded word, sign extended.
 * @param index Entry index in the word table.
 * @return The sound value of the entry.
 */
static inline s32 strideSound(s32 index) {
    return (s16)k_Ovldat6EncodedWords[index];
}

#include "Common/scene_frame_and_effect_updates.h"
#endif
