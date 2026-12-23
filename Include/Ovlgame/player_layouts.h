#ifndef OVLGAME_PLAYER_LAYOUTS_H
#define OVLGAME_PLAYER_LAYOUTS_H
#include "types.h"

/**
 * Player fields reset on respawn.
 * @behavior Respawn code reads and writes the movement, health, effects, bob, recoil and carried object of the player through this layout.
 */
typedef struct RespawnPlayer {
    char pad0[0x38];
    int moving;
    char pad3C[0x174 - 0x3C];
    int maxHealth;
    char pad178[0x5D4 - 0x178];
    int character;
    char pad5D8[0x5E4 - 0x5D8];
    int health;
    char pad5E8[0x5EA - 0x5E8];
    short state;
    char pad5EC[0x602 - 0x5EC];
    RespawnPair effects[22];
    char pad62E[0x670 - 0x62E];
    float bob;
    char pad674[0x698 - 0x674];
    void *anim;
    char pad69C[0x11B4 - 0x69C];
    int reservedWordA;
    int movementBlocked;
    char pad11BC[0x11D8 - 0x11BC];
    int recoil;
    char pad11DC[0x11E4 - 0x11DC];
    int reservedWordB;
    LevelActor *carried;
    int reservedWordC;
    char pad11F0[0x11FC - 0x11F0];
    int reservedWordD;
    char pad1200[0x1210 - 0x1200];
    int reservedWordE;
    char pad1214[0x12C0 - 0x1214];
    float fade;
    char pad12C4[0x13C8 - 0x12C4];
    int sequenceRunEndActive;
    char pad13CC[0x13D4 - 0x13CC];
    int reservedWordF;
    int heldActor;
    int reservedWordG;
    int reservedWordH;
    int attachedSpecialEffectCount;
    char pad13E8[0x1450 - 0x13E8];
    int isBot;
    void *brain;
} RespawnPlayer;
#endif
