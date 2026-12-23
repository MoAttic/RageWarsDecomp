<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gameplay_camera.md) | [Up](../../Home.md) | [Next](gameplay_reaction_rules.md)

# gameplay_movement

Source: `Include/Common/gameplay_movement.h`

## Data

### struct Shared_Model

```c
struct Shared_Model
```

No docblock yet.

Behavior:

- Minimal model record exposing the flag half word that body movement reads.

### struct Shared_StateInfo

```c
struct Shared_StateInfo
```

No docblock yet.

Behavior:

- Movement state descriptor holding the update callback and the pointer to the flag word of that state.

### struct Shared_Surface

```c
struct Shared_Surface
```

No docblock yet.

Behavior:

- Partial view of a surface the player stands on, exposing its timer, flags, item, sound and secondary flags.

### struct Shared_PickupDef

```c
struct Shared_PickupDef
```

No docblock yet.

Behavior:

- Pickup definition holding the flags, pickup radius and item identifier shared by all pickups of one kind.

### struct Shared_Pickup

```c
struct Shared_Pickup
```

No docblock yet.

Behavior:

- Placed pickup instance holding its world position and a pointer to its pickup definition.

### struct Shared_CharInfo

```c
struct Shared_CharInfo
```

No docblock yet.

Behavior:

- Character table entry holding the sound identifier, ammo count and the signed or unsigned next index.

### struct Shared_Floor

```c
struct Shared_Floor
```

No docblock yet.

Behavior:

- Partial view of a floor record that exposes the floor height at its y field.

### struct Shared_Profile

```c
struct Shared_Profile
```

No docblock yet.

Behavior:

- Partial view of a player profile, exposing team, controller flag, quantity, remote flag and counts.

### struct Shared_Hud

```c
struct Shared_Hud
```

No docblock yet.

Behavior:

- Partial view of a player HUD record, exposing the score and bonus values.

### struct Shared_Shadow

```c
struct Shared_Shadow
```

No docblock yet.

Behavior:

- Partial view of a shadow record that exposes its world position.

### struct Shared_Voice

```c
struct Shared_Voice
```

No docblock yet.

Behavior:

- Partial view of a voice record that exposes the sound bank index.

## Functions

### strideSound

```c
static inline s32 strideSound(s32 index);
```

Reads the sound value of a word table entry: the low half of the encoded word, sign extended.

Parameters:

- `index`: Entry index in the word table.

Returns: The sound value of the entry.

---

## Related

- Uses: [level_placement](level_placement.md), [shared_scratch](shared_scratch.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md)
- Related Blobs: none
