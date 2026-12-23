<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../WeaponStateTables/weapon_state_tables.md) | [Up](../../Home.md) | [Next](player_inventory.md)

# aim_types

Source: `Include/Weapons/aim_types.h`

## Data

### struct AimOutput

```c
struct AimOutput
```

Result of an aim computation.

Behavior:

- An aim result is read as a position, a full quaternion or four words.

### struct AimActor

```c
struct AimActor
```

Actor fields used for aiming.

Behavior:

- Aiming reads the actor's kind, position, height, flags and focus point through this layout.

### struct AimController

```c
struct AimController
```

Controller field used for aiming.

Behavior:

- Aiming reads whether the controller is active through this layout.

### struct AimView

```c
struct AimView
```

View fields used for aiming.

Behavior:

- Aiming reads the view's mode, origin and matrix through this layout.

### struct AimWeapon

```c
struct AimWeapon
```

Weapon fields used for aiming.

Behavior:

- Aiming reads the weapon's idle and locked values through this layout.

### struct AimHit

```c
struct AimHit
```

Hit used for aiming.

Behavior:

- Aiming reads the hit actor, point and normal through this layout.

### struct AimPlayer

```c
struct AimPlayer
```

Player fields used for aiming.

Behavior:

- Aiming reads and writes the player's weapons, ammo, lock state, target and aim vectors through this layout.

## Functions

None.

---

## Related

- Uses: [objb](../Common/objb.md), [sharedplayer](../Common/sharedplayer.md), [vector4f](../Common/vector4f.md), [types](../types.md)
- Used By: [multiplayeroptions](../Common/multiplayeroptions.md), [Source/Ovlgame/scene](../../Source/Ovlgame/scene.md)
- Related Blobs: none
