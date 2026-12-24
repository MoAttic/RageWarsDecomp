<!-- cakeunbake:generated, do not edit by hand -->

[Prev](propgeometry.md) | [Up](../../Home.md) | [Next](record.md)

# rec

Source: `Include/Common/rec.h`

## Data

### struct TriggeredPathActorPositionWords

```c
struct TriggeredPathActorPositionWords
```

No docblock yet.

Behavior:

- Reads the same position word of a triggered path actor either as a leading byte or as a float coordinate.

### struct WaypointFlags

```c
struct WaypointFlags
```

No docblock yet.

Behavior:

- Reads the flag value of a path waypoint either as a halfword or as a full word.

### struct CPlatformIntelligence

```c
struct CPlatformIntelligence
```

No docblock yet.

Behavior:

- Holds the settings of a moving platform with its motion modes, rise, radius, angle, yaw, bob, trigger delay and duration.

### struct ActorMotionDefinition

```c
struct ActorMotionDefinition
```

No docblock yet.

Behavior:

- Defines how an actor moves, with its event masks, sound settings, size, heading, speed and open and close thresholds.

### struct ActorMotionResource

```c
struct ActorMotionResource
```

No docblock yet.

Behavior:

- Wraps an actor motion definition behind a resource kind word so the definition can be loaded as a resource.

### struct ActorMotionHooks

```c
struct ActorMotionHooks
```

No docblock yet.

Behavior:

- Holds the per step callback and flag word that an actor motion state uses to run custom motion code.

### struct ActorMotionState

```c
struct ActorMotionState
```

No docblock yet.

Behavior:

- Tracks the runtime motion of an actor with its mode, action, timer, position, target, route, update callbacks, yaw, pitch and progress.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [actionai_layouts](../Ai/Devices/actionai_layouts.md), [movingai_layouts](../Ai/Devices/movingai_layouts.md), [cbarrel_layouts](../Ai/cbarrel_layouts.md), [animationtriggerdefinition](animationtriggerdefinition.md), [navigation_node_and_route_views](navigation_node_and_route_views.md), [Include/Render/movingai](../Render/movingai.md), [actionhit](../../Source/Ai/Devices/actionhit.md), [damageai](../../Source/Ai/Devices/damageai.md), [Source/Ai/Devices/movingai](../../Source/Ai/Devices/movingai.md), [trigger_links](../../Source/Engine/trigger_links.md)
- Related Blobs: none
