<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cheatcode.md) | [Up](../../Home.md) | [Next](compressed_sequence_and_event_views.md)

# colorentry

Source: `Include/Common/colorentry.h`

## Data

### struct ColorEntry

```c
struct ColorEntry
```

A fade duration paired with a red, green and blue color.

Behavior:

- The selection transition and its overlay read one entry per state.

### struct AnimationPoseFrame

```c
struct AnimationPoseFrame
```

One 0x38 byte record of section 1 of a platform route.

Behavior:

- Scene_FindNearestRouteFrame picks the record whose position is nearest.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [world](world.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [Source/Engine/scene](../../Source/Engine/scene.md)
- Related Blobs: none
