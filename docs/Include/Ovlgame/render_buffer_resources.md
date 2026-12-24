<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_layouts.md) | [Up](../../Home.md) | [Next](scene_dispatchandrecyclequeuedtriggers.md)

# render_buffer_resources

Source: `Include/Ovlgame/render_buffer_resources.h`

## Data

### struct RenderBufferResources

```c
struct RenderBufferResources
```

The render buffer record (g_renderResourceRecord): the resource handles behind the render globals.

Behavior:

- The render code finds the display lists, FIFO, frame buffers, depth buffer and audio heap by their resource handles in this record.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [Source/Engine/session](../../Source/Engine/session.md), [note](../../Source/Menu/Pak/note.md)
- Related Blobs: none
