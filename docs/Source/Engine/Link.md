<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Lighting) | [Up](Home) | [Next](Lists)

# Link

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

- Uses: [GameplaySoundTable](GameplaySoundTable), [LevelActor](LevelActor), [Listheader](Listheader), [ResidentEventHandler](ResidentEventHandler), [RuntimeDeclarations](RuntimeDeclarations), [TriggerAndFloatValueOperations](TriggerAndFloatValueOperations), [Types](Types), [Vector4F](Vector4F), [World](World)
- Used By: [EngineInstanceStatinstStatinst](EngineInstanceStatinstStatinst), [EngineScene](EngineScene), [TriggerLinks](TriggerLinks)
- Related Blobs: none
