<!-- cakeunbake:generated, do not edit by hand -->

[Prev](material_tree.md) | [Up](../../Home.md) | [Next](memory_stream_buffer.md)

# measured_storage

Source: `Include/Common/measured_storage.h`

## Data

### struct ItemValueBindingView

```c
struct ItemValueBindingView
```

No docblock yet.

Behavior:

- Storage access view of an item, exposing the bound value pointer at offset 20.

### struct RegionFreeBlockSizeView

```c
struct RegionFreeBlockSizeView
```

No docblock yet.

Behavior:

- Storage access view of a free region block, exposing its size at offset 20.

### struct RegionAllocatedBlockSizeView

```c
struct RegionAllocatedBlockSizeView
```

No docblock yet.

Behavior:

- Storage access view of an allocated region block, exposing its size at offset 16.

### struct PlayerWeaponClassView

```c
struct PlayerWeaponClassView
```

No docblock yet.

Behavior:

- Storage access view of a player, exposing the 16-bit weapon class at offset 1582.

### struct WeaponActorStateView

```c
struct WeaponActorStateView
```

No docblock yet.

Behavior:

- Storage access view of a weapon, exposing the actor state pointer at offset 472.

### struct PlayerHeldWeaponView

```c
struct PlayerHeldWeaponView
```

No docblock yet.

Behavior:

- Storage access view of a player, exposing the held weapon pointer at offset 1688.

### struct WeaponSpinRateView

```c
struct WeaponSpinRateView
```

No docblock yet.

Behavior:

- Storage access view of a weapon, exposing the float spin rate at offset 360.

### struct WeaponAttackPhaseView

```c
struct WeaponAttackPhaseView
```

No docblock yet.

Behavior:

- Storage access view of a weapon, exposing the attack phase at offset 316.

### struct CollisionPlaneEnabledView

```c
struct CollisionPlaneEnabledView
```

No docblock yet.

Behavior:

- Storage access view of a collision plane, exposing the enabled flag at offset 8.

### struct CollisionPlaneNormalXView

```c
struct CollisionPlaneNormalXView
```

No docblock yet.

Behavior:

- Storage access view of a collision plane, exposing the normal X component at offset 72.

### struct CollisionPlaneNormalZView

```c
struct CollisionPlaneNormalZView
```

No docblock yet.

Behavior:

- Storage access view of a collision plane, exposing the normal Z component at offset 80.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [weapon_charge_latch](../Weapons/weapon_charge_latch.md), [weapon_mode_origin](../Weapons/weapon_mode_origin.md), [weaponai](../../Source/Ai/weaponai.md), [heap](../../Source/Engine/Cache/heap.md), [plane](../../Source/Engine/Unicol/plane.md), [language](../../Source/Menu/Items/language.md)
- Related Blobs: none
