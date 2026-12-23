<!-- cakeunbake:generated, do not edit by hand -->

[Prev](small_records.md) | [Up](../../Home.md) | [Next](sound_player_parameter_events.md)

# snapshot_actor

Source: `Include/Common/snapshot_actor.h`

## Data

### struct SnapshotActorView

```c
struct SnapshotActorView
```

No docblock yet.

Behavior:

- Partial view of an actor captured in a snapshot with position, id, yaw and an embedded state block.

### struct Snapshot

```c
struct Snapshot
```

No docblock yet.

Behavior:

- Controller actor snapshot with active flag, mode, countdown, saved actor id and eight saved blocks, positions, values and handles.

### struct SampledCurve

```c
struct SampledCurve
```

No docblock yet.

Behavior:

- Sampled curve with a type code, sixteen byte samples and a total length.

### struct SampledEffectCurveState

```c
struct SampledEffectCurveState
```

No docblock yet.

Behavior:

- Playback state for an effect curve with the curve pointer, elapsed time and current value.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [collision_records](../World/collision_records.md), [types](../types.md)
- Used By: [rumble](../../Source/Engine/rumble.md)
- Related Blobs: none
