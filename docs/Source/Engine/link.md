<!-- cakeunbake:generated, do not edit by hand -->

[Prev](lighting.md) | [Up](../../Home.md) | [Next](lists.md)

# link

Source: `Include/Engine/link.h`, `Source/Engine/link.c`

## Data

### struct LitModelObject

```c
struct LitModelObject
```

The model object of a lit model resource, a vertex count and the vertices that follow it.

Behavior:

- Holds the vertices whose colors the light animation pulses and whose base colors are saved for it.

### struct LinkTriggerRecord

```c
struct LinkTriggerRecord
```

Trigger record as the sound triggers read it.

Behavior:

- Skips a six byte header and holds the sound id, or the track or music resource id in the same field.

## Functions

### Link_GetLightAnimationOffset

```c
f32 Link_GetLightAnimationOffset(SceneLightVolume *link);
```

Reads the light animation offset of a light volume for this frame.

Behavior:

- Offsets the frame counter by a step of 16 to 112 chosen from the volume's animation seed, wraps it at 90 and returns that entry of the light animation table.

Parameters:

- `link`: Light volume that holds the animation seed.

Returns: Offset from the light animation table.

### Link_AnimateVertexColors

```c
void Link_AnimateVertexColors(LitModelObject *object, u8 *colors);
```

Pulses the vertex colors of a mesh around their saved base colors.

Behavior:

- Runs on even frames only. Each vertex whose flag bits 0x70 are set takes an offset from the light animation table, shifted down by flag bits 0xC, adds it to the saved red, green and blue and clamps to 0 through 255.

Parameters:

- `object`: Mesh whose vertices are updated.
- `colors`: Saved base colors, 4 bytes per vertex.

### Link_CaptureVertexColors

```c
void Link_CaptureVertexColors(LitModelObject *object, u8 *colors);
```

Saves the base color of each vertex for the color pulse.

Behavior:

- Copies the red, green and blue of every vertex of the object into colors, 4 bytes per vertex, each clamped to 30 through 225.

Parameters:

- `object`: Mesh whose vertex colors are saved.
- `colors`: Destination, 4 bytes per vertex.

### Link_SumWorldSectionCounts

```c
s32 Link_SumWorldSectionCounts(void);
```

Totals the event table entries of every world sector.

Behavior:

- Reads section 2 of each sector resource of the world and adds up its entry count.

Returns: Sum of the entry counts over all sectors.

### Link_ApplyPackedVertexDeltas

```c
void Link_ApplyPackedVertexDeltas(s32 table, s32 count, CVector3 *vtx);
```

Adds packed per-axis byte offsets to a vertex list.

Behavior:

- Reads section 1 of the table and does nothing when it holds no deltas. Otherwise each of the first count words carries three signed byte offsets that are added to the x, y and z of the matching vertex, the y byte doubled and the x and z bytes halved.

Parameters:

- `table`: Address of the packed section table.
- `count`: Number of vertices.
- `vtx`: Vertex positions, changed in place.

---

## Related

- Uses: [vertex_light_and_actor_views](../../Include/Actors/vertex_light_and_actor_views.md), [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [level_actor](../../Include/Common/level_actor.md), [listheader](../../Include/Common/listheader.md), [resident_event_handler](../../Include/Common/resident_event_handler.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [trigger_and_float_value_operations](../../Include/Common/trigger_and_float_value_operations.md), [vector4f](../../Include/Common/vector4f.md), [world](../../Include/Common/world.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [Source/Engine/session](session.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [linktables](../Data/Overlays/Actor/linktables.md), [Source/Engine/scene](scene.md), [trigger_links](trigger_links.md)
- Related Blobs: none
