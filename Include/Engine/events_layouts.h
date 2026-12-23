#ifndef ENGINE_EVENTS_LAYOUTS_H
#define ENGINE_EVENTS_LAYOUTS_H
#include "types.h"
#include "Common/vector.h"

/**
 * Node of the chained player list that contact effects walk.
 *
 * @behavior Holds the link to the next node at offset 0x16E0.
 */
struct ContactNode {
    u8 pad0[0x16E0];
    struct ContactNode *next;
};

/**
 * Definition of an actor as the damage code reads it.
 *
 * @behavior Holds the definition kind.
 */
typedef struct DamageDefinition { s32 kind; } DamageDefinition;

/**
 * Actor as the damage code reads it.
 *
 * @behavior Holds the actor category and kind, its definition, team, flag word, property table, owner and player.
 */
typedef struct DamageActor {
    u8 category; char pad01[3]; u16 kind; char pad06[0x12];
    DamageDefinition *definition;
    char pad1C[0xC8]; u16 team; char padE6[0x1A]; u32 flags;
    char pad104[0x14]; u32 *properties;
    char pad11C[0x10]; struct DamageActor *owner;
    char pad130[0xA8]; struct ReactionPlayer *player;
} DamageActor;
/**
 * Display of a player as the hit reaction reads it.
 *
 * @behavior Holds the origin of the player's view at offset 0x128.
 */
typedef struct ReactionDisplay {
    char pad000[0x128];
    CVector3 origin;
} ReactionDisplay;
/**
 * Player as the hit reaction reads it.
 *
 * @behavior Holds the player display and the sound base number.
 */
typedef struct ReactionPlayer {
    char pad000[0x5DC];
    ReactionDisplay *display;
    char pad5E0[0xB8];
    s32 sound;
} ReactionPlayer;
/**
 * Actor as the hit reaction reads it.
 *
 * @behavior Holds the actor category, position, definition, velocity, turn, flag word, event and effect flags, and its player.
 */
typedef struct ReactionActor {
    u8 category; char pad01[7];
    CVector3 position;
    char pad14[4];
    DamageDefinition *definition;
    CVector3 velocity;
    char pad28[0x44];
    f32 turn;
    char pad70[0x90];
    u32 flags;
    char pad104[0x6C];
    u32 eventFlags;
    char pad174[0x38];
    u32 effectFlags;
    char pad1B0[0x28];
    ReactionPlayer *player;
} ReactionActor;
/**
 * Shield as the hit reaction reads it.
 *
 * @behavior Holds the impact response variant, 4 or 5, at offset 0x66.
 */
typedef struct ReactionShield {
    char pad00[0x66];
    u8 effectKind; /* impact response variant (4 or 5) */
} ReactionShield;

/**
 * Impulse scale of a radial push.
 *
 * @behavior Holds the signed impulse byte of the damage packet in a word.
 */
typedef struct PushScale { s8 value; u8 pad[3]; } PushScale;
#endif
