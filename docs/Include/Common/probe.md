<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_sequence_state.md) | [Up](../../Home.md) | [Next](propgeometry.md)

# probe

Source: `Include/Common/probe.h`

## Data

### struct SoundRequest

```c
struct SoundRequest
```

No docblock yet.

Behavior:

- Describes a positional sound request with its kind, world position, owner and flags.

### struct ActorDirectionTiltInput

```c
struct ActorDirectionTiltInput
```

No docblock yet.

Behavior:

- Carries an actor state byte and its direction vector as the input for the direction tilt calculation.

### struct Probe

```c
struct Probe
```

No docblock yet.

Behavior:

- Describes a collision probe ray with its start position and direction vector.

### struct Resource_u1

```c
struct Resource_u1
```

No docblock yet.

Behavior:

- Describes an actor collision resource with its kind, flags, radius, class specific heights and collision extent.

### struct CollisionShapeResource

```c
struct CollisionShapeResource
```

No docblock yet.

Behavior:

- Describes a kind 2 collision resource with a collision mode halfword followed by the height, width and depth of its shape.

### struct State_u1

```c
struct State_u1
```

No docblock yet.

Behavior:

- Overlays an actor state record to expose the height delta at offset 0x6F4 and the active flag at offset 0x80C.

### struct Actor_u1

```c
struct Actor_u1
```

No docblock yet.

Behavior:

- Overlays an actor record to expose its kind, position, yaw, flags, active flag, collision resource and state pointer.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [approachlocation](approachlocation.md), [propgeometry](propgeometry.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [insthdr](../../Source/Engine/Instance/insthdr.md)
- Related Blobs: none
