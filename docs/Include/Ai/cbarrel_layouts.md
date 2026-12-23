<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Actors/vertex_light_and_actor_views.md) | [Up](../../Home.md) | [Next](cteamselect_layouts.md)

# cbarrel_layouts

Source: `Include/Ai/cbarrel_layouts.h`

## Data

### struct CActor_t

```c
struct CActor_t
```

Actor record fields that the barrel code reads for targeting and event counts.

Behavior:

- The barrel code reads an actor's type, position, object id and event counters through this layout.

### struct SourceBarrelUpdateActorController

```c
struct SourceBarrelUpdateActorController
```

Source actor fields read when an actor controller is updated.

Behavior:

- The controller update reads the source actor's position, kind, height, flags and active word through this layout.

### struct DestBarrelUpdateActorController

```c
struct DestBarrelUpdateActorController
```

Destination actor fields written when an actor controller is updated.

Behavior:

- The controller update stores the destination actor's positions, height, timer and callback through this layout.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [cbarrel](../../Source/Ai/cbarrel.md)
- Related Blobs: none
