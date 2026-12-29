#ifndef MENU_PAK_PREVIEW_VIEWS_H
#define MENU_PAK_PREVIEW_VIEWS_H
#include "types.h"
typedef struct PakPreview PakPreview;
/**
 * The start of a saved snapshot as the pak menu previews it: time, player and world values.
 * @behavior The pak menu MUST read preview text from the loaded snapshot without changing it.
 */
struct PakPreview {
    /** Snapshot size. @behavior MUST cover the whole saved block. */
    s32 size;
    /** Note data size. @behavior MUST match the current game. */
    s32 dataSize;
    /** Played time in fifteenths of a second. @behavior MUST be restored with the game. */
    f32 fifteenths;
    /** Played seconds. @behavior MUST be shown first in the preview triple. */
    f32 x;
    /** Played minutes. @behavior MUST be shown second in the preview triple. */
    f32 y;
    /** Played hours. @behavior MUST be shown last in the preview triple. */
    f32 z;
    /** Saved player state. @behavior MUST be restored with the player. */
    s32 state;
    /** Saved player health with 8 fraction bits. @behavior The menu MUST shift it down before showing it. */
    s32 value;
    /** Saved health fraction. @behavior MUST be restored with the health. */
    u16 healthFraction;
    /** Saved respawn health. @behavior MUST be restored with the health. */
    s16 respawnHealth;
    /** Saved player model. @behavior The menu MAY classify it to pick a preview. */
    s32 handle;
    /** Word cleared when the player pool starts. @behavior SHOULD be restored unchanged. */
    s32 poolStartWord;
    /** Saved ammo per weapon. @behavior MUST be restored with the player. */
    s16 ammo[7];
    /** Saved weapon slots. @behavior MUST be restored with the player. */
    s8 actions[22][2];
    /** Saved selected weapon. @behavior MUST name an owned slot. */
    s16 selectedAction;
    /** Saved queued weapon. @behavior MAY be empty. */
    s16 queuedAction;
    /** Saved previous weapon. @behavior MAY be empty. */
    s16 lastAction;
    /** Bytes no code reads. @behavior Readers MUST NOT depend on them. */
    u8 unusedAfterLastAction[4]; /* @unread */
    /** Saved track event bits. @behavior MUST be restored with the player. */
    u32 trackEventBits;
    /** Saved round state word. @behavior SHOULD be restored unchanged. */
    s32 roundStateB;
    /** Saved round state word. @behavior SHOULD be restored unchanged. */
    s32 roundStateC;
    /** Saved round counters. @behavior MUST be restored with the player. */
    u8 eventCounters[2][6];
    /** Saved game settings flags. @behavior MUST be restored with the world. */
    u32 flags;
    /** Saved unlocked level bits. @behavior MUST hold one bit per level. */
    s32 unlockedLevels;
    /** Saved difficulty bits of the scene mask. @behavior The preview label MUST map 8, 16 and 32 to difficulties. */
    unsigned int depth;
};
#endif
