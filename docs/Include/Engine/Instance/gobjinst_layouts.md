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

- Holds the start time, the frame number, the previous and current counts, and the previous, current and average durations.

### struct SceneModelRef

```c
struct SceneModelRef
```

Minimal view of a scene object's model.

Behavior:

- Skips 0x1C bytes and exposes the view mask at that offset.

### struct SceneObject

```c
struct SceneObject
```

Partial view of a placed scene object used by the cached draw path.

Behavior:

- Exposes the two keys, the model reference, the transform, the cached display list pointer, the resource key and flags, the bounds, the flag words, and the draw and update callbacks at their offsets.

### struct InteractionDescriptor

```c
struct InteractionDescriptor
```

Minimal view of an actor definition used for interaction tests.

Behavior:

- Exposes the definition kind and the flag word at offset 0x14.

### struct InteractionLink

```c
struct InteractionLink
```

Minimal view of a linked actor used for interaction tests.

Behavior:

- Exposes the flag word at offset 0x1C and the linked word at 0x85C.

### struct InteractionActor

```c
struct InteractionActor
```

Minimal view of an actor used by the interaction test.

Behavior:

- Exposes the actor kind, its definition descriptor, the flags, the attached link and the player link at their offsets.

## Functions

None.

---

## Related

- Uses: [sharedplayer](../../Common/sharedplayer.md), [types](../../types.md)
- Used By: [gobjinst](../../../Source/Engine/Instance/gobjinst.md)
- Related Blobs: none
