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

Samples the animated brightness offset of a light volume for this frame.

Behavior:

- Adds a phase of 16 to 112, chosen by animationSeed % 7, to g_gameFrameCounter, wraps the sum at 90 and returns that entry of g_lightAnimationOffsetTable. Writes nothing.

Parameters:

- `link`: Light volume that supplies the animation seed.

Returns: The signed table entry converted to f32.

### Link_AnimateVertexColors

```c
void Link_AnimateVertexColors(LitModelObject *object, u8 *colors);
```

Pulses the flagged vertex colors of a mesh around their saved base colors.

Behavior:

- Acts only when g_gameFrameCounter is even. For each vertex with any of flag bits 0x70 set, reads the light animation table at (counter + (bits 0x70 >> 2)) & 0x3F, shifts the offset right by flag bits 0xC >> 2, adds it to the saved red, green and blue, clamps to 0..255 and writes the vertex color. Alpha and other vertices are untouched.

Parameters:

- `object`: Mesh whose vertex colors are rewritten.
- `colors`: Saved base colors, 4 bytes per vertex, indexed like the vertex list.

### Link_CaptureVertexColors

```c
void Link_CaptureVertexColors(LitModelObject *object, u8 *colors);
```

Saves the base color of each vertex for the color pulse.

Behavior:

- Copies the red, green and blue of every vertex of the object into colors, each clamped to 30..225. The fourth byte of each entry is left as it was.

Parameters:

- `object`: Mesh whose vertex colors are read.
- `colors`: Destination, MUST hold 4 bytes per vertex.

### Link_SumWorldSectionCounts

```c
s32 Link_SumWorldSectionCounts(void);
```

Totals the animation event table entries of every world sector.

Behavior:

- Reads section 2 of the resource pack of each of the g_world sectors and adds its entryCount to a running sum. Writes nothing.

Returns: Sum of the entry counts over all sectorEntryCount sectors.

### Link_ApplyPackedVertexDeltas

```c
void Link_ApplyPackedVertexDeltas(s32 table, s32 count, CVector3 *vtx);
```

Pointer hazard: The stored delta count only gates the pass. The loop reads count words, so count MUST NOT exceed the number of stored deltas.

Adds packed per-axis byte offsets to a vertex position list.

Behavior:

- Reads section 1 of the pack and does nothing when its count is zero. Otherwise each of the first count words holds three signed bytes, x in bits 16..23, y in bits 8..15 and z in bits 0..7. Each byte is doubled and added to the matching vertex component.

Parameters:

- `table`: Address of the packed section table.
- `count`: Number of vertices; a value of zero or less changes nothing.
- `vtx`: Vertex positions, changed in place.

---

## Related

- Uses: [vertex_light_and_actor_views](../../Include/Actors/vertex_light_and_actor_views.md), [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [level_actor](../../Include/Common/level_actor.md), [listheader](../../Include/Common/listheader.md), [resident_event_handler](../../Include/Common/resident_event_handler.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [trigger_and_float_value_operations](../../Include/Common/trigger_and_float_value_operations.md), [vector4f](../../Include/Common/vector4f.md), [world](../../Include/Common/world.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [Source/Engine/session](session.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [decmprsr](Cache/decmprsr.md), [Source/Engine/scene](scene.md), [trigger_links](trigger_links.md)
- Related Blobs: none
