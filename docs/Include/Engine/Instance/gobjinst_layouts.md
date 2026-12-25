<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Cache/mutex_layouts.md) | [Up](../../../Home.md) | [Next](insthdr_layouts.md)

# gobjinst_layouts

Source: `Include/Engine/Instance/gobjinst_layouts.h`

## Data

### struct Shared_FrameProfile

```c
struct Shared_FrameProfile
```

Timing record of one profiled frame section.

Behavior:

- Totals MUST be rolled over when the frame number changes.

### struct SceneObject

```c
struct SceneObject
```

Actor seen by the cached display list draw.

Behavior:

- The draw callback MUST be set before the actor is drawn.

### struct InteractionModeInfo

```c
struct InteractionModeInfo
```

Interaction mode of an actor state.

Behavior:

- Holds the entry and update callbacks, the collision settings the actor moves with and the interaction flags of one mode. Flag 0x10000 MUST refuse the interaction of a kind 1 actor.

### struct InteractionActor

```c
struct InteractionActor
```

Actor tested for an interaction.

Behavior:

- The definition MUST NOT be null.

## Functions

None.

---

## Related

- Uses: [actorresourceheader](../../Common/actorresourceheader.md), [level_actor](../../Common/level_actor.md), [packed](../../Common/packed.md), [sharedplayer](../../Common/sharedplayer.md), [types](../../types.md)
- Used By: [gobjinst](../../../Source/Engine/Instance/gobjinst.md)
- Related Blobs: none
