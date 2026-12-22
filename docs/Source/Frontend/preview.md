<!-- cakeunbake:generated, do not edit by hand -->

[Prev](playercount.md) | [Up](../../Home.md) | [Next](profilereset.md)

# preview

Source: `Source/Frontend/preview.c`

## Data

### struct FrontendModelHeader

```c
struct FrontendModelHeader
```

No docblock yet.

## Functions

### Preview_SelectMatchingPreviewModel

```c
void Preview_SelectMatchingPreviewModel(ModelPreview *preview, s32 id, s32 extra, s32 expected);
```

No docblock yet.

### Preview_DrawModelPreview

```c
void Preview_DrawModelPreview(ModelPreview *self);
```

No docblock yet.

### Preview_InitModelPreview

```c
void *Preview_InitModelPreview(ModelPreview *self, s32 id, s32 modelKind, s32 previewModelId, s32 extra, CVector3 position, CVector3 facing, f32 scale, s32 pitchDegrees);
```

No docblock yet.

### Preview_SetPreviewPosition

```c
void Preview_SetPreviewPosition(PreviewPositionView *preview, CVector3 v);
```

No docblock yet.

### Preview_SetPreviewFacing

```c
void Preview_SetPreviewFacing(PreviewFacingView *preview, CVector3 v);
```

No docblock yet.

### Preview_SetPreviewAngle

```c
void Preview_SetPreviewAngle(PreviewAngleView *preview, s32 angle);
```

No docblock yet.

### Preview_SetPreviewTransformUpdate

```c
void Preview_SetPreviewTransformUpdate(struct Object49C *object, s32 value);
```

No docblock yet.

### Preview_SelectPreviewModel

```c
void Preview_SelectPreviewModel(ModelPreview *preview, s32 id, s32 extra, s32 expected);
```

No docblock yet.

### Preview_DrawMenuModelItem

```c
void Preview_DrawMenuModelItem(MenuModelItem *item);
```

No docblock yet.

### Frontend_InitModelPreviewTransform

```c
s32 Frontend_InitModelPreviewTransform(StateFrontendInitModelPreviewTransform *preview, s32 modelId, Triple first, Triple second);
```

No docblock yet.

### Frontend_SetPreviewRotation

```c
void Frontend_SetPreviewRotation(struct PreviewRotationView *object, struct Triple vector);
```

No docblock yet.

### Frontend_GetPreviewRotation

```c
struct Triple Frontend_GetPreviewRotation(struct PreviewRotationView *object);
```

No docblock yet.

### Frontend_SetPreviewRotationSpeed

```c
void Frontend_SetPreviewRotationSpeed(struct ModelPreviewRotationSpeedView *object, struct Triple vector);
```

No docblock yet.

### Frontend_GetPreviewRotationSpeed

```c
struct Triple Frontend_GetPreviewRotationSpeed(struct ModelPreviewRotationSpeedView *object);
```

No docblock yet.

---

## Related

- Uses: [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
