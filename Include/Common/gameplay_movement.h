#ifndef COMMON_GAMEPLAY_MOVEMENT_H
#define COMMON_GAMEPLAY_MOVEMENT_H
#include "types.h"
#include "Common/sharedplayer.h"
/* Shared records retained from origin/legacy include/shared and Player_UpdateBodyMovementAndActions_GameplayMovement.c. */

typedef struct Shared_Model Shared_Model;
/**
 * @behavior Minimal model record exposing the flag half word that body movement reads.
 */
struct Shared_Model {
    u16 reservedWord; /* +0x0: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    u16 flags; /* +0x2: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
};


#include "Common/level_placement.h"


#include "Common/shared_scratch.h"


typedef struct Shared_StateInfo Shared_StateInfo;
/**
 * @behavior Movement state descriptor holding the update callback and the pointer to the flag word of that state.
 */
struct Shared_StateInfo {
    s32 reservedWord; /* +0x0: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    void (*update)(void *, void *); /* +0x4: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    s32 * flags; /* +0x8: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    s32 pad0C[3]; /* +0xC: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
};


typedef struct Shared_Surface Shared_Surface;
/**
 * @behavior Partial view of a surface the player stands on, exposing its timer, flags, item, sound and secondary flags.
 */
struct Shared_Surface {
    char pad0[0x28];
    f32 timer; /* +0x28: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    char pad2C[0x18];
    s32 flags; /* +0x44: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    char pad48[0x4];
    u16 item; /* +0x4C: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    u16 pad4E; /* +0x4E: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    u16 sound; /* +0x50: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    u16 flags52; /* 0x52 */
};


typedef struct Shared_PickupDef Shared_PickupDef;
/**
 * @behavior Pickup definition holding the flags, pickup radius and item identifier shared by all pickups of one kind.
 */
struct Shared_PickupDef {
    s32 pad0; /* +0x0: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    s32 flags; /* +0x4: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    char pad8[0x10];
    f32 radius; /* +0x18: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    s32 pad1C; /* +0x1C: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    s32 item; /* +0x20: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
};


typedef struct Shared_Pickup Shared_Pickup;
/**
 * @behavior Placed pickup instance holding its world position and a pointer to its pickup definition.
 */
struct Shared_Pickup {
    char pad0[0x8];
    CVector3 pos; /* +0x8: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    s32 pad14; /* +0x14: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    struct Shared_PickupDef * def; /* +0x18: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
};


typedef struct Shared_CharInfo Shared_CharInfo;
/**
 * @behavior Character table entry holding the sound identifier, ammo count and the signed or unsigned next index.
 */
struct Shared_CharInfo {
    s32 pad0; /* +0x0: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    u16 sound; /* +0x4: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    s16 pad6; /* +0x6: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    s16 ammo; /* +0x8: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    s16 padA; /* +0xA: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    union {
        struct {
            s16 next_s; /* +0xC: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
        } viewC_0;
        struct {
            u16 next_u; /* +0xC: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
        } viewC_1;
    } viewsC;
    char padE[0x2];
};


typedef struct Shared_Floor Shared_Floor;
/**
 * @behavior Partial view of a floor record that exposes the floor height at its y field.
 */
struct Shared_Floor {
    char pad0[0xE8];
    f32 y; /* +0xE8: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
};


typedef struct Shared_Profile Shared_Profile;
/**
 * @behavior Partial view of a player profile, exposing team, controller flag, quantity, remote flag and counts.
 */
struct Shared_Profile {
    char pad0[0x81];
    u8 team; /* +0x81: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    u8 controllerFlag; /* 0x82 */
    u8 quantity; /* 0x83: menu player quantity */
    char pad84[0xB];
    u8 remote; /* +0x8F: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    char pad90[0x4];
    u8 counts; /* +0x94: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
};


typedef struct Shared_Hud Shared_Hud;
/**
 * @behavior Partial view of a player HUD record, exposing the score and bonus values.
 */
struct Shared_Hud {
    char pad0[0x120];
    s32 score; /* +0x120: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    u16 pad124; /* +0x124: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
    u16 bonus; /* +0x126: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
};


typedef struct Shared_Shadow Shared_Shadow;
/**
 * @behavior Partial view of a shadow record that exposes its world position.
 */
struct Shared_Shadow {
    char pad0[0x8];
    CVector3 pos; /* +0x8: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
};


typedef struct Shared_Voice Shared_Voice;
/**
 * @behavior Partial view of a voice record that exposes the sound bank index.
 */
struct Shared_Voice {
    char pad0[0x10];
    s32 bank; /* +0x10: src/Player_UpdateBodyMovementAndActions_GameplayMovement.c */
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
