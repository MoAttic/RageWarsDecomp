#ifndef COMMON_PICKUP_ENTRY_TABLES_H
#define COMMON_PICKUP_ENTRY_TABLES_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/aiprofile.h"

struct PowerupIdEntry;
typedef struct PowerupIdEntry PowerupIdEntry;







struct Player;


























struct PowerupIdEntry;
/**
 * @behavior Holds the common head of a pickup definition with its resource, id, sound, callback, index and effect argument.
 */
struct PowerupIdEntry {
    void *resource;
    s16 id;
    s16 sound;
    s16 callback;
    s16 reservedA;
    s16 index;
    s16 argument;
};

/**
 * @behavior Life pickup definition. Holds the common pickup head, whose index is the life points it grants, and the handler that applies it.
 */
struct PickupLifeDefinition {
    PowerupIdEntry entry;
    void *apply;
};











extern const float k_pickupBonusSelectionConstants;
extern const float k_pickupFlashUnsignedThreshold;

/**
 * @behavior Holds one of the five 0x14 byte ammunition definitions searched at g_pickupWeaponDefinitions, with its effect and apply handler.
 */
typedef struct AmmoPickupDefinition {
    PowerupIdEntry effect;
    s32 (*apply)(void *actor, struct AmmoPickupDefinition *definition); /* +0x10 */
} AmmoPickupDefinition;

extern AmmoPickupDefinition g_pickupSingleDefinitions[2];



/**
 * @behavior Holds a 0x18 byte pickup definition with its effect, two extra effect arguments and an apply handler.
 */
typedef struct PickupDefinition24 {
    PowerupIdEntry effect;
    s16 extraArguments[2]; /* +0x10: remaining effect arguments */
    s32 (*apply)(void *actor, struct PickupDefinition24 *definition); /* +0x14 */
} PickupDefinition24;

/**
 * @behavior Holds a health pickup definition that carries word sized amount and limit values, unlike the halfword weapon arguments.
 */
typedef struct HealthPickupDefinition {
    void *resource;
    s16 id;
    s16 sound;
    s16 callback;
    s16 reservedA;
    s32 amount;
    s32 limit;
    s32 (*apply)(void *actor, struct HealthPickupDefinition *definition);
} HealthPickupDefinition;

/**
 * @behavior Holds one of sixteen mutable ammunition records with its effect, third ammo quantity and apply handler.
 * The handler is stored at +0x14, after the +0x10 third channel quantity.
 */
typedef struct AmmoBundleDefinition {
    PowerupIdEntry effect;
    s16 thirdAmmo;
    s16 unusedAfterThirdAmmo; /* +0x12: table slot not consumed by the bundle handler */
    s32 (*apply)(void *actor, struct AmmoBundleDefinition *definition);
} AmmoBundleDefinition;

/**
 * @behavior Holds a compact pickup record that ends at +0x10 and whose callback occupies +0xC instead of the quantity words of PowerupIdEntry.
 */
typedef struct TargetedPickupDefinition {
    void *resource;
    s16 id;
    s16 sound;
    s16 callback;
    s16 reservedA;
    s32 (*apply)(void *actor, struct TargetedPickupDefinition *definition, s32 target);
} TargetedPickupDefinition;

extern TargetedPickupDefinition g_pickupTargetedDefinitions[16];

/**
 * @behavior Holds a pickup definition with its resource, id, sound, callback and an apply handler that takes only the actor and the definition.
 */
typedef struct PickupCallbackDefinition {
    void *resource;
    s16 id;
    s16 sound;
    s16 callback;
    s16 reservedA;
    s32 (*apply)(void *actor, struct PickupCallbackDefinition *definition);
} PickupCallbackDefinition;

/**
 * @behavior Holds a three channel pickup effect that extends the common two argument effect record with a third value.
 */
typedef struct MultiChannelItemEffect {
    PowerupIdEntry effect;
    s16 third;
} MultiChannelItemEffect;

/* ApplySpecialPickup's float literal pool, 21 words in address order (eu and de order them differently). */
extern f32 k_pickupApplySpecialPickupLiterals[21];
#endif
