<!-- cakeunbake:generated, do not edit by hand -->

[Prev](navigation_node_and_route_views.md) | [Up](../../Home.md) | [Next](numberpadscreen.md)

# note_state

Source: `Include/Common/note_state.h`

## Data

### struct SceneFrameItemReference

```c
struct SceneFrameItemReference
```

A 32 byte scene frame item reference.

Behavior:

- Queues MUST move it as a whole.

### struct NoteState

```c
struct NoteState
```

Controller Pak directory fields of one note.

Behavior:

- A note with a zero size MUST be treated as empty.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [pak_save_text](pak_save_text.md), [runtime_declarations](runtime_declarations.md), [pak_directory_views](../Menu/pak_directory_views.md), [scene_dispatchandrecyclequeuedtriggers](../Ovlgame/scene_dispatchandrecyclequeuedtriggers.md)
- Related Blobs: none
