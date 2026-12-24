<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Screens/scenariosetupscreen.md) | [Up](../../../../Home.md) | [Next](smp_button.md)

# linked

Source: `Source/Ui/Tsmos/Smp/linked.c`

## Data

None.

## Functions

### Linked_AppendRibbonSegment

```c
void *Linked_AppendRibbonSegment(void *effectSystem, void *ribbon, void *local);
```

Grows a ribbon by one segment at the pose of a matrix and keeps the ribbon length and texture fractions consistent.

Behavior:

- Takes a segment from the world's free list and appends it to the ribbon. Clears the ribbon's `retries`, sets the segment lifetime from the track, clears its attached entity and takes its position from `local`. With flag 4 it stores the matrix scale, otherwise both fixed point matrices. Stores the distance from the previous segment in that segment's `length` and adds it to the ribbon length. For track kind 0 with a positive length it recomputes every segment's `fraction` as distance from the oldest over total length; for other kinds it advances the ribbon `phase` by distance times `g_ribbonDistancePhaseScale` and gives it to the new segment.

Parameters:

- `effectSystem`: `RibbonWorld` that owns the free segment list.
- `ribbon`: `RibbonActor` that receives the segment; its `track` MUST be set.
- `local`: 4 by 4 float matrix holding the position and the scale or orientation of the segment.

Returns: The new segment, or 0 when the world has no free segment, in which case the ribbon is not modified.

### Linked_BuildColoredRibbonVertices

```c
void Linked_BuildColoredRibbonVertices(RibbonActor *actor, RibbonSegment *clock, Vtx *out, Morph *morph);
```

Writes one cross-section of an untextured ribbon, morphed between its two key shapes by the age of a segment.

Behavior:

- Writes `morph->count` vertices into `out`, position and colour only. The blend weight is a cosine ease of the segment's remaining lifetime over the track's segment lifetime, further eased by the ribbon's remaining time once that is at or below the track's minimum lifetime. At weight 1 a vertex takes the first key position and first shade, at weight 0 the second. While `Geometry_GetViewEffect` is non-zero, red and green are 0, blue holds a third of the blended channel sum and alpha is blended as usual.

Parameters:

- `actor`: Ribbon that supplies the track lifetimes and remaining time.
- `clock`: Segment whose remaining lifetime sets the blend weight.
- `out`: Vertex array that is filled; MUST hold `morph->count` vertices.
- `morph`: Key shapes, their position scales and the per-vertex blend table.

### Linked_BuildTexturedRibbonVertices

```c
void Linked_BuildTexturedRibbonVertices(RibbonActor *actor, RibbonSegment *clock, Vtx *out, f32 scale, Morph *morph);
```

Writes one cross-section of a textured ribbon, morphed between its two key shapes by the age of a segment.

Behavior:

- Writes `morph->count` vertices into `out` with position, texture coordinates and colour. The blend weight is a cosine ease of the segment's remaining lifetime over the track's segment lifetime, further eased by the ribbon's remaining time once that is at or below the track's minimum lifetime. The S coordinate is `textureScaleS * scale` for every vertex; T is `textureScaleT` times a value that starts at 0 and grows by `morph->step` per vertex. While `Geometry_GetViewEffect` is non-zero, red and green are 0 and blue holds a third of the blended channel sum.

Parameters:

- `actor`: Ribbon that supplies the track lifetimes and remaining time.
- `clock`: Segment whose remaining lifetime sets the blend weight.
- `out`: Vertex array that is filled; MUST hold `morph->count` vertices.
- `scale`: Texture position of this cross-section along the ribbon, in texture repeats.
- `morph`: Key shapes, position scales, texture scales, T step and per-vertex blend table.

### Linked_UpdateRibbonLifetime

```c
s32 Linked_UpdateRibbonLifetime(s32 owner, RibbonActor *state);
```

Ages a ribbon and its segments by one frame, frees expired segments and drops an owner that no longer keeps the ribbon.

Behavior:

- Temporarily scales `g_frameElapsedTime` (flag 2 by `g_particleSimulationTimeScale`, flag 1 by the float that follows it in memory) and restores it before returning. With flag 8 it increments `retries` and clears `object` at 3 or more. Advances `frame` while `endpoint` is not negative and counts `time` down to 0. Counts each segment's lifetime down, zeroing it once `time` is 0; an expired segment keeps falling by a decay constant and is freed below a cutoff constant. With flag 1 it detaches from an actor whose flag 0x200 is clear.

Parameters:

- `owner`: Address of the `RibbonWorld` that receives freed segments.
- `state`: Ribbon to update.

Returns: 0 when the ribbon has no segments and either its time is 0 or it has no object; otherwise 1.

### Linked_BuildRibbonSegmentMatrix

```c
void Linked_BuildRibbonSegmentMatrix(RibbonSegment *firstSegment, RibbonSegment *secondSegment, GameplayCamera *camera, void *matrix);
```

Builds a matrix that stretches a ribbon cross-section across the travel direction of a segment pair, facing the camera.

Behavior:

- Takes the direction from `secondSegment` to `firstSegment` and the view axis from the camera's inverse view orientation. The third row is the view axis, the second the normalised part of the direction perpendicular to it, and the first their cross product; the rows are scaled by the first segment's scale z, y and x. The translation is the first segment's position. Writes only `matrix`.

Parameters:

- `firstSegment`: Segment that supplies the position and scale.
- `secondSegment`: Segment at the other end of the direction; its position MUST differ from that of `firstSegment`.
- `camera`: Camera that supplies the inverse view orientation.
- `matrix`: Receives the 4 by 4 float matrix.

### Linked_UpdateRibbonMatrices

```c
void Linked_UpdateRibbonMatrices(void *ribbon, void *camera);
```

Rebuilds the current-buffer matrix of every segment of a camera-facing ribbon.

Behavior:

- Does nothing with fewer than two segments. Walks from the oldest segment; each gets a matrix built toward the next position, skipping over runs of coincident segments, and stores it in `matrices[g_lightingBufferIndex]`. When a run of coincident segments reaches the end, and for the newest segment, the previous orientation and scale are reused and only the translation changes. The first matrix starts as the oldest segment's scale.

Parameters:

- `ribbon`: `RibbonActor` whose segment matrices are rebuilt.
- `camera`: `GameplayCamera` the ribbon faces.

### Render_UpdateLinkedSource

```c
static inline void Render_UpdateLinkedSource(RibbonActor *owner, RibbonSegment *node, Shared_Particle *source);
```

Moves a ribbon segment to the current pose of the particle it follows.

Behavior:

- Converts the source's current-buffer matrix to float, scales it by `g_ribbonPositiveLayerScale`, or by `g_ribbonNegativeLayerScale` when the source descriptor has a render model, and clamps it to the fixed point range. Writes the segment position, then its scale when the ribbon has flag 4, otherwise its current-buffer matrix.

Parameters:

- `owner`: Ribbon that owns the segment; only its flags are read.
- `node`: Segment that is updated.
- `source`: Particle that supplies the matrix.

### Linked_UpdateLinkedNodeTransforms

```c
void Linked_UpdateLinkedNodeTransforms(RibbonActor *owner);
```

Moves attached ribbon segments with their sources and recomputes the segment spacing and ribbon length.

Behavior:

- For each segment with an attached source, updates it from that particle, or for the value -1 copies the other buffer's matrix into the current one and clears the attachment; either way the segment lifetime is refilled. Rewrites every older segment's `length` as the distance to the next segment and sums it into the ribbon length. If any segment was attached, the ribbon time is reset to the track's initial lifetime.

Parameters:

- `owner`: Ribbon to update.

### Linked_DrawTexturedRibbon

```c
void Linked_DrawTexturedRibbon(RibbonWorld *pool, RibbonActor *actor, GameplayCamera *camera);
```

Emits the display list of a textured ribbon as a strip of morphed cross-sections from the newest segment backwards.

Behavior:

- Returns without drawing when the texture is not available. For track kind 2 with a positive length it respreads segment fractions over the length. Wraps the ribbon `phase` below `g_ribbonTexturePeriod`, sets combine mode, mode preset 13 and, for texture kind 3, the track's primitive and environment colours (greyed when the camera is monochrome). Loads the animation frame, allocates vertices from the pool, appends matrix, vertex and triangle commands to `g_displayListCursor` and unlocks the texture.

Parameters:

- `pool`: Ribbon world that supplies the vertex buffer.
- `actor`: Ribbon to draw; MUST have at least two segments.
- `camera`: Camera whose `monochrome` flag selects the grey colours.

Note: The strip stops at the first expired segment, when the pool is exhausted, or before the running vertex total would reach 32. A closed track adds a quad joining the last vertex of each cross-section to the first.

---

## Related

- Uses: [propgeometry](../../../../Include/Common/propgeometry.md), [residentstate](../../../../Include/Common/residentstate.md), [weapon_marker_and_profile_views](../../../../Include/Common/weapon_marker_and_profile_views.md), [animation_frame_and_ribbon_views](../../../../Include/Render/animation_frame_and_ribbon_views.md), [cartridge_dma_and_audio_timing_views](../../../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../../../../Include/Texture/textload_loadtextureframe.md)
- Used By: none
- Related Blobs: none
