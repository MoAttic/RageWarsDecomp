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

No docblock yet.

### Linked_BuildColoredRibbonVertices

```c
void Linked_BuildColoredRibbonVertices(RibbonActor *actor, RibbonSegment *clock, Vtx *out, Morph *morph);
```

No docblock yet.

### Linked_BuildTexturedRibbonVertices

```c
void Linked_BuildTexturedRibbonVertices(RibbonActor *actor, RibbonSegment *clock, Vtx *out, f32 scale, Morph *morph);
```

No docblock yet.

### Linked_UpdateRibbonLifetime

```c
s32 Linked_UpdateRibbonLifetime(s32 owner, RibbonActor *state);
```

No docblock yet.

### Linked_BuildRibbonSegmentMatrix

```c
void Linked_BuildRibbonSegmentMatrix(RibbonSegment *firstSegment, RibbonSegment *secondSegment, GameplayCamera *camera, void *matrix);
```

No docblock yet.

### Linked_UpdateRibbonMatrices

```c
void Linked_UpdateRibbonMatrices(void *ribbon, void *camera);
```

No docblock yet.

### Render_UpdateLinkedSource

```c
static inline void Render_UpdateLinkedSource(RibbonActor *owner, RibbonSegment *node, Shared_Particle *source);
```

No docblock yet.

### Linked_UpdateLinkedNodeTransforms

```c
void Linked_UpdateLinkedNodeTransforms(RibbonActor *owner);
```

No docblock yet.

### Linked_DrawTexturedRibbon

```c
void Linked_DrawTexturedRibbon(RibbonWorld *pool, RibbonActor *actor, GameplayCamera *camera);
```

No docblock yet.

---

## Related

- Uses: [propgeometry](../../../../Include/Common/propgeometry.md), [residentstate](../../../../Include/Common/residentstate.md), [weapon_marker_and_profile_views](../../../../Include/Common/weapon_marker_and_profile_views.md), [animation_frame_and_ribbon_views](../../../../Include/Render/animation_frame_and_ribbon_views.md), [cartridge_dma_and_audio_timing_views](../../../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../../../../Include/Texture/textload_loadtextureframe.md)
- Used By: none
- Related Blobs: none
