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

A level actor as the box contact tests receive it.

Behavior:

- The tests read its kind, scale, transform, bone matrices, bounds, part mask and linked actor.

Invariants:

- Starts at the first byte of a LevelActor.

### struct BoxContactTransform

```c
struct BoxContactTransform
```

No docblock yet.

Behavior:

- Describes one collision part of a model with its eight box corners, a sphere radius, node data and the part mask it belongs to.

Invariants:

- The layout is that of ModelBoneRecord.

### struct BoxContactPolygon

```c
struct BoxContactPolygon
```

No docblock yet.

Behavior:

- Records one contact result with its surface type, response, polygon, struck actor and the part transform that was hit.

Invariants:

- The layout is that of the Polygon record inside ActorMotion.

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

A moving sweep as the box contact tests see it.

Behavior:

- Holds the sweep settings, start, end, direction, bounds and slack, plus the nearest polygon hit found so far.

Invariants:

- The layout is that of ActorMotion up to and including its contact record, which nearest covers.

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

- Uses: [ccollisioninfo2_t](ccollisioninfo2_t.md), [level_actor](level_actor.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [legacy_collision_actor](legacy_collision_actor.md), [motion_step](motion_step.md), [rendersortrecord](rendersortrecord.md), [instcol_layouts](../Engine/Unicol/instcol_layouts.md), [attack_selectweightedattackbehavior](../Game/attack_selectweightedattackbehavior.md), [contact_effect](../System/contact_effect.md), [engine_data_source](../System/engine_data_source.md), [instcol](../../Source/Engine/Unicol/instcol.md)
- Related Blobs: none
