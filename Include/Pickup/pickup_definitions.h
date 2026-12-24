#ifndef PICKUP_PICKUP_DEFINITIONS_H
#define PICKUP_PICKUP_DEFINITIONS_H
#include "types.h"
#include "Ai/Weapon/weapon.h"
#include "Common/gameplay_transition.h"

struct PickupHealthDefinition;
struct PickupPowerupDefinition;
struct PickupSpecialDefinition;
struct PickupWeaponDefinition;
/**
 * Identity of a power up or weapon pickup.
 * @behavior Collection MUST use the item id to select the record.
 */
typedef struct PickupIds {
    /** Item id. @behavior MUST identify the pickup. */
    s16 id;
    /** Pickup sound. @behavior MUST be played on collection. */
    s16 sound;
    /** Extra callback or effect id. @behavior MAY be zero. */
    s16 callback;
    /** Halfword no code reads. @behavior Handlers MUST NOT depend on it. */
    s16 unusedAfterCallback;
    /** Weapon slot fed. @behavior MUST name a weapon slot. */
    s16 slot;
    /** Argument of the handler. @behavior MAY be read by the handler. */
    s16 argument;
} PickupIds;

/**
 * Identity of a health or special pickup.
 * @behavior Collection MUST use the item id to select the record.
 */
typedef struct PickupShortIds {
    /** Item id. @behavior MUST identify the pickup. */
    s16 id;
    /** Pickup sound. @behavior MUST be played on collection. */
    s16 sound;
    /** Extra callback or effect id. @behavior MAY be zero. */
    s16 callback;
    /** Halfword no code reads. @behavior Readers MUST NOT depend on it. */
    s16 unusedAfterCallback;
} PickupShortIds;

/**
 * A power up pickup: screen text, identity, flags and handler.
 * @behavior Collecting it MUST run the handler.
 */
typedef struct PickupPowerupDefinition {
    /** Address of the screen text. @behavior MUST be shown on collection. */
    u32 label;
    /** Item identity. @behavior MUST be unique among power ups. */
    PickupIds ids;
    /** Powerup bits. @behavior The handler MUST apply them. */
    u32 flags;
    /** Address of the apply function. @behavior MUST be called with the actor and record. */
    u32 handler;
} PickupPowerupDefinition;

/**
 * A weapon pickup: screen text, identity and handler.
 * @behavior Collecting it MUST run the handler.
 */
typedef struct PickupWeaponDefinition {
    /** Address of the screen text. @behavior MUST be shown on collection. */
    u32 label;
    /** Item identity. @behavior MUST be unique among weapons. */
    PickupIds ids;
    /** Address of the apply function. @behavior MUST be called with the actor and record. */
    u32 handler;
} PickupWeaponDefinition;

/**
 * A health pickup: screen text, identity, values and handler.
 * @behavior Collecting it MUST run the handler.
 */
typedef struct PickupHealthDefinition {
    /** Address of the screen text. @behavior MUST be shown on collection. */
    u32 label;
    /** Item identity. @behavior MUST be unique among health items. */
    PickupShortIds ids;
    /** Health amount and limit. @behavior The handler MUST NOT exceed the limit. */
    u32 values[2];
    /** Address of the apply function. @behavior MUST be called with the actor and record. */
    u32 handler;
} PickupHealthDefinition;

/**
 * A special pickup: screen text, identity and handler.
 * @behavior Collecting it MUST run the handler.
 */
typedef struct PickupSpecialDefinition {
    /** Address of the screen text. @behavior MUST be shown on collection. */
    u32 label;
    /** Item identity. @behavior MUST be unique among special items. */
    PickupShortIds ids;
    /** Address of the apply function. @behavior MUST be called with the actor and record. */
    u32 handler;
} PickupSpecialDefinition;

typedef s32 (*PickupHandler)(void *actor, void *record);

extern struct PickupPowerupDefinition g_pickupPowerupDefinitions[4];
extern struct PickupWeaponDefinition g_pickupWeaponDefinitions[6];
extern struct PickupHealthDefinition g_pickupHealthDefinitions[8];
extern struct PickupSpecialDefinition g_pickupSpecialDefinitions[3];

struct Shared_PickupAmmoDefinition;
/* Returns the ammo definition record whose id is bonusId, or null when none matches. */
#endif
