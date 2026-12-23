#ifndef COMMON_MEASURED_STORAGE_H
#define COMMON_MEASURED_STORAGE_H
#include "types.h"

/**
 * @behavior Storage access view of an item, exposing the bound value pointer at offset 20.
 */
struct ItemValueBindingView { unsigned char padding[20]; void * value; };
/**
 * @behavior Storage access view of a free region block, exposing its size at offset 20.
 */
struct RegionFreeBlockSizeView { unsigned char padding[20]; s32 value; };
/**
 * @behavior Storage access view of an allocated region block, exposing its size at offset 16.
 */
struct RegionAllocatedBlockSizeView { unsigned char padding[16]; s32 value; };
/**
 * @behavior Storage access view of a player, exposing the 16-bit weapon class at offset 1582.
 */
struct PlayerWeaponClassView { unsigned char padding[1582]; s16 value; };
/**
 * @behavior Storage access view of a weapon, exposing the actor state pointer at offset 472.
 */
struct WeaponActorStateView { unsigned char padding[472]; void * value; };
/**
 * @behavior Storage access view of a player, exposing the held weapon pointer at offset 1688.
 */
struct PlayerHeldWeaponView { unsigned char padding[1688]; void * value; };
/**
 * @behavior Storage access view of a weapon, exposing the float spin rate at offset 360.
 */
struct WeaponSpinRateView { unsigned char padding[360]; f32 value; };
/**
 * @behavior Storage access view of a weapon, exposing the attack phase at offset 316.
 */
struct WeaponAttackPhaseView { unsigned char padding[316]; s32 value; };
/**
 * @behavior Storage access view of a collision plane, exposing the enabled flag at offset 8.
 */
struct CollisionPlaneEnabledView { unsigned char padding[8]; s32 value; };
/**
 * @behavior Storage access view of a collision plane, exposing the normal X component at offset 72.
 */
struct CollisionPlaneNormalXView { unsigned char padding[72]; f32 value; };
/**
 * @behavior Storage access view of a collision plane, exposing the normal Z component at offset 80.
 */
struct CollisionPlaneNormalZView { unsigned char padding[80]; f32 value; };
#endif
