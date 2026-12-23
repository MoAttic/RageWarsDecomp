#ifndef PICKUP_LAYOUTS_H
#define PICKUP_LAYOUTS_H
#include "types.h"

/**
 * Player fields a special pickup reads and changes.
 * @behavior Special pickups read the player's position, health, bonus counts and reaction state through this layout and write the reaction and delay fields.
 */
struct SpecialPickupRecipientView {
    char pad0[0x8];
    CVector3 position; /* passed by value to SoundElement_PlaySoundAtPosition */
    char pad14[0x4];
    struct SpecialPickupActorDefinitionView * definition;
    char pad1C[0x5B8];
    s32 playerIndex;
    struct SpecialPickupPlayerOptions * options;
    void * messageCamera;
    char pad5E0[0x4];
    s32 health;
    char pad5E8[0xC];
    u16 firstBonusCount;
    u16 secondBonusCount;
    u16 ammoBonusCount;
    char pad5FA[0xBEA];
    f32 pickupDelay;
    char pad11E8[0x44];
    s32 reactionFlags;
    f32 reactionDuration;
    char pad1234[0x4];
    s32 reactionTarget;
    u8 tintRed;
    u8 tintGreen;
    u8 tintBlue;
    char pad123F[0x1];
    f32 tintAlpha;
    f32 rightAxisValue;
    char pad1248[0x198];
    s32 pickupExpiryKind;
};
/**
 * One row of the special pickup table.
 * @behavior A special pickup row gives its text per language, its id, its sound and its event.
 */
struct SpecialPickupDefinition {
    u8 ** text;
    s16 id;
    s16 sound;
    s16 event;
    char padA[0x2];
};
/**
 * Actor definition field used by special pickups.
 * @behavior A special pickup reads the level progress id of its actor definition through this layout.
 */
struct SpecialPickupActorDefinitionView {
    char pad0[0xC];
    s16 levelProgressId;
};
/**
 * Player option bytes used by special pickups.
 * @behavior Special pickups read whether the player carries or returned a flag and the player's team through this layout.
 */
struct SpecialPickupPlayerOptions {
    char pad0[0x8F];
    u8 carryingFlag;
    u8 flagReturned;
    char pad91[0x1];
    u8 team;
};
#endif
