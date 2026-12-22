<!-- cakeunbake:generated, do not edit by hand -->

[Prev](lighting.md) | [Up](../../Home.md) | [Next](lists.md)

# link

Source: `Include/Engine/link.h`, `Source/Engine/link.c`

## Data

### struct VertexColorMeshView

```c
struct VertexColorMeshView
```

No docblock yet.

### struct LinkTriggerRecord

```c
struct LinkTriggerRecord
```

No docblock yet.

## Functions

### Link_GetLightAnimationOffset

```c
f32 Link_GetLightAnimationOffset(SceneLightVolume *link);
```

No docblock yet.

### Link_AnimateVertexColors

```c
void Link_AnimateVertexColors(VertexColorMeshView *object, u8 *colors);
```

No docblock yet.

### Link_CaptureVertexColors

```c
void Link_CaptureVertexColors(VertexColorMeshView *object, u8 *colors);
```

No docblock yet.

### Link_SumWorldSectionCounts

```c
s32 Link_SumWorldSectionCounts(void);
```

No docblock yet.

### Link_ApplyPackedVertexDeltas

```c
void Link_ApplyPackedVertexDeltas(s32 table, s32 count, CVector3 *vtx);
```

No docblock yet.

---

## Related

- Uses: [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [level_actor](../../Include/Common/level_actor.md), [listheader](../../Include/Common/listheader.md), [resident_event_handler](../../Include/Common/resident_event_handler.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [trigger_and_float_value_operations](../../Include/Common/trigger_and_float_value_operations.md), [vector4f](../../Include/Common/vector4f.md), [world](../../Include/Common/world.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [linktables](../Data/Overlays/Actor/linktables.md), [Source/Engine/scene](scene.md), [trigger_links](trigger_links.md)
- Related Blobs: none
