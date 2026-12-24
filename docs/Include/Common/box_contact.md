<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audio_voice_allocation.md) | [Up](../../Home.md) | [Next](brain.md)

# box_contact

Source: `Include/Common/box_contact.h`

## Data

### struct BoxContactBone

```c
struct BoxContactBone
```

No docblock yet.

Behavior:

- Stores a fixed point 4x4 bone matrix as a table of integer halves followed by a table of fraction halves.

### struct BoxContactActor

```c
struct BoxContactActor
```

No docblock yet.

Behavior:

- Views the parts of an actor that box contact tests read, including its scale, transform, bones, bounding box and part mask.

### struct ContactProjectile

```c
struct ContactProjectile
```

No docblock yet.

Behavior:

- Views a projectile for contact tests, holding its type, position, color, owning actor, remaining ticks and last actor hit.

### struct BoxContactMaterial

```c
struct BoxContactMaterial
```

No docblock yet.

Behavior:

- Describes the surface material a contact ray can strike, with its flags, primary and alternate kind and response factor.

### struct BoxContactTransform

```c
struct BoxContactTransform
```

No docblock yet.

Behavior:

- Describes one collision part with its eight box corners, a sphere radius, flags and the part mask it belongs to.

### struct BoxContactPolygon

```c
struct BoxContactPolygon
```

No docblock yet.

Behavior:

- Records one contact result with its surface type, response, hit point, normal, struck actor and the part transform that was hit.

### struct BoxContactPartTable

```c
struct BoxContactPartTable
```

No docblock yet.

Behavior:

- Heads the part list of an animated shape with the byte stride of each part and the part count, followed by the part records.

### struct BoxContactRay

```c
struct BoxContactRay
```

No docblock yet.

Behavior:

- Holds a contact ray with its start, end, direction, bounds and slack, plus the nearest polygon hit found so far.

### struct ContactEffectStyle

```c
struct ContactEffectStyle (typedef __attribute__)
```

No docblock yet.

Behavior:

- Selects the visual effect spawned on contact with a kind, flags, a mode and a red, green and blue tint.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [legacy_collision_actor](legacy_collision_actor.md), [motion_step](motion_step.md), [rendersortrecord](rendersortrecord.md), [attack_selectweightedattackbehavior](../Game/attack_selectweightedattackbehavior.md), [contact_effect](../System/contact_effect.md), [engine_data_source](../System/engine_data_source.md), [instcol](../../Source/Engine/Unicol/instcol.md)
- Related Blobs: none
