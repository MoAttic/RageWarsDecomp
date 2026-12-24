#ifndef OVLGAME_PLAYER_LAYOUTS_H
#define OVLGAME_PLAYER_LAYOUTS_H
#include "types.h"

/**
 * Player fields reset on respawn.
 * @behavior Respawn MUST restore health and clear timers, effects and the carried object. Unnamed spans belong to fields of struct Player that respawn does not touch.
 */
typedef struct RespawnPlayer {
    char pad0[0x38];
    int moving; /* movement flags, cleared */
    char pad3C[0x174 - 0x3C];
    int maxHealth; /* actor health, 8 fraction bits */
    char pad178[0x5D4 - 0x178];
    int character; /* player slot, indexes the health bonuses */
    char pad5D8[0x5E4 - 0x5D8];
    int health; /* current health, 8 fraction bits */
    char pad5E8[0x5EA - 0x5E8];
    short state; /* round state, selects the dialog group below 11 */
    char pad5EC[0x602 - 0x5EC];
    RespawnPair effects[22]; /* timed actions, kind and state */
    char pad62E[0x670 - 0x62E];
    float bob; /* damage cooldown */
    char pad674[0x698 - 0x674];
    void *anim; /* control profile of the player */
    char pad69C[0x11B4 - 0x69C];
    int reservedWordA; /* input lock, cleared */
    int movementBlocked; /* lock state, cleared */
    char pad11BC[0x11D8 - 0x11BC];
    int recoil; /* cooldown, cleared */
    char pad11DC[0x11E4 - 0x11DC];
    int reservedWordB; /* pending amount, cleared */
    LevelActor *carried; /* carried actor, released */
    int reservedWordC; /* glow, cleared */
    char pad11F0[0x11FC - 0x11F0];
    int reservedWordD; /* weapon draft hold, cleared */
    char pad1200[0x1210 - 0x1200];
    int reservedWordE; /* overlay, cleared */
    char pad1214[0x12C0 - 0x1214];
    float fade; /* damage reserve, set to its initial value */
    char pad12C4[0x13C8 - 0x12C4];
    int sequenceRunEndActive; /* overkill, cleared */
    char pad13CC[0x13D4 - 0x13CC];
    int reservedWordF; /* toggle state, cleared */
    int heldActor; /* reaction owner, cleared */
    int reservedWordG; /* cleared on respawn */
    int reservedWordH; /* effect source, cleared */
    int attachedSpecialEffectCount; /* contact attachments, cleared */
    char pad13E8[0x1450 - 0x13E8];
    int isBot; /* nonzero for a computer player */
    void *brain; /* computer player controller */
} RespawnPlayer;
#endif
