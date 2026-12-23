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

Allocates a ribbon segment, fills it from the local matrix and measures its distance to the previous segment, then updates the ribbon length and each segment's texture fraction.

Behavior:

- Extends a ribbon by one segment at the given position and keeps the ribbon length and texture spacing consistent.

Parameters:

- `effectSystem`: effect system that owns the segment pool.
- `ribbon`: ribbon that receives the segment.
- `local`: matrix giving the segment's position and scale or orientation.

Returns: the new segment, or 0 when none could be allocated.

### Linked_BuildColoredRibbonVertices

```c
void Linked_BuildColoredRibbonVertices(RibbonActor *actor, RibbonSegment *clock, Vtx *out, Morph *morph);
```

Interpolates the morph's two key frames by the segment's lifetime weight and writes position and blended colour vertices, in greyscale for a view effect.

Behavior:

- Fills the vertex buffer for one colored ribbon segment, blending its morph key frames by age.

Parameters:

- `actor`: ribbon actor.
- `clock`: segment whose lifetime sets the blend weight.
- `out`: vertex array that is filled.
- `morph`: morph data holding the keys and blends.

### Linked_BuildTexturedRibbonVertices

```c
void Linked_BuildTexturedRibbonVertices(RibbonActor *actor, RibbonSegment *clock, Vtx *out, f32 scale, Morph *morph);
```

Interpolates the morph's two key frames by the segment's lifetime weight and writes position, texture coordinate and blended colour vertices.

Behavior:

- Fills the vertex buffer for one textured ribbon segment, blending its morph key frames by age.

Parameters:

- `actor`: ribbon actor.
- `clock`: segment whose lifetime sets the blend weight.
- `out`: vertex array that is filled.
- `scale`: texture scale along the ribbon.
- `morph`: morph data holding the keys and blends.

### Linked_UpdateRibbonLifetime

```c
s32 Linked_UpdateRibbonLifetime(s32 owner, RibbonActor *state);
```

Advances a ribbon's timers by the frame time, ages and frees its segments and detaches its object when it is gone.

Behavior:

- Ages a ribbon each frame and discards its expired segments. A ribbon with nothing left is removed from its object.

Parameters:

- `owner`: effect system that owns the segments.
- `state`: ribbon actor to update.

Returns: 1 while the ribbon is alive, otherwise 0.

### Linked_BuildRibbonSegmentMatrix

```c
void Linked_BuildRibbonSegmentMatrix(RibbonSegment *firstSegment, RibbonSegment *secondSegment, GameplayCamera *camera, void *matrix);
```

Builds a camera-facing matrix for the segment pair from its direction, the camera view and the segment scale, placed at the first segment.

Behavior:

- Produces the matrix that turns a segment toward the camera along its direction of travel.

Parameters:

- `firstSegment`: segment the matrix is placed at.
- `secondSegment`: next segment that sets the direction.
- `camera`: camera whose view orientation faces the ribbon.
- `matrix`: receives the 4 by 4 matrix.

### Linked_UpdateRibbonMatrices

```c
void Linked_UpdateRibbonMatrices(void *ribbon, void *camera);
```

Builds and stores the fixed point matrix of each segment of a ribbon from the direction to the next distinct segment.

Behavior:

- Refreshes the stored matrix of every segment in a ribbon so it draws facing the camera.

Parameters:

- `ribbon`: ribbon actor.
- `camera`: camera used to orient the segments.

### Render_UpdateLinkedSource

```c
static inline void Render_UpdateLinkedSource(RibbonActor *owner, RibbonSegment *node, Shared_Particle *source);
```

Copies a linked source's matrix into a node, scaled by a layer constant, as a position and scale or as a fixed point matrix.

Parameters:

- `owner`: ribbon that owns the node.
- `node`: node to update.
- `source`: source particle providing the matrix.

### Linked_UpdateLinkedNodeTransforms

```c
void Linked_UpdateLinkedNodeTransforms(RibbonActor *owner);
```

Updates the nodes attached to sources or duplicated from the other buffer, measures each node's distance to its parent and sums it into the ribbon length.

Behavior:

- Moves the ribbon's linked nodes with their sources and recomputes the total ribbon length.

Parameters:

- `owner`: ribbon actor.

### Linked_DrawTexturedRibbon

```c
void Linked_DrawTexturedRibbon(RibbonWorld *pool, RibbonActor *actor, GameplayCamera *camera);
```

Draws a textured ribbon: spaces the texture along it by length, picks the animation frame, sets the combiner and colours and emits two vertex rows per node with the strip between them.

Behavior:

- Draws a textured ribbon as one strip, with its texture spread along the ribbon length.

Parameters:

- `pool`: ribbon world holding the vertex buffers.
- `actor`: ribbon to draw.
- `camera`: camera that views the ribbon.

---

## Related

- Uses: [propgeometry](../../../../Include/Common/propgeometry.md), [residentstate](../../../../Include/Common/residentstate.md), [weapon_marker_and_profile_views](../../../../Include/Common/weapon_marker_and_profile_views.md), [animation_frame_and_ribbon_views](../../../../Include/Render/animation_frame_and_ribbon_views.md), [cartridge_dma_and_audio_timing_views](../../../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../../../../Include/Texture/textload_loadtextureframe.md)
- Used By: none
- Related Blobs: none
