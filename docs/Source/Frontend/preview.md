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

Scans the world's model id table for the given id and binds the first model whose actor definition has the expected character and the preview's kind.

Behavior:

- Binds the preview to the first model in the world whose id, character and kind match. A preview with no match stays unbound.

Parameters:

- `preview`: preview that receives the model.
- `id`: model id to look for.
- `extra`: extra value passed to the model loader.
- `expected`: character the actor definition must have.

### Preview_DrawModelPreview

```c
void Preview_DrawModelPreview(ModelPreview *self);
```

Draws a loaded preview model with fog off: sets the projection and render state, poses the actor at its transformed position and angle and draws it.

Behavior:

- Draws the loaded preview model at its current position and angle, without fog. An unloaded preview draws nothing.

Parameters:

- `self`: preview to draw.

### Preview_InitModelPreview

```c
void *Preview_InitModelPreview(ModelPreview *self, s32 id, s32 modelKind, s32 previewModelId, s32 extra, CVector3 position, CVector3 facing, f32 scale, s32 pitchDegrees);
```

Starts a menu model preview: spawns its actor from the definition, keeps a copy of the record, scales and places it for the screen and runs its first update.

Behavior:

- Creates a model preview for a menu screen. The model is scaled and placed for the screen and shows its first frame at once.

Parameters:

- `self`: preview to initialize.
- `id`: actor kind to look up.
- `modelKind`: model kind used for the lookup.
- `previewModelId`: model id the actor is created with.
- `extra`: extra value passed to the model selection.
- `position`: preview position.
- `facing`: preview facing vector.
- `scale`: angle value stored as the preview angle, in degrees.
- `pitchDegrees`: pitch applied to the pose, in degrees.

Returns: the stored copy of the actor definition, or 0 when no definition exists.

### Preview_SetPreviewPosition

```c
void Preview_SetPreviewPosition(ModelPreview *preview, CVector3 v);
```

Copies a vector into the preview's position.

Behavior:

- Moves the preview to the given position.

Parameters:

- `preview`: preview to update.
- `v`: position vector.

### Preview_SetPreviewFacing

```c
void Preview_SetPreviewFacing(ModelPreview *preview, CVector3 v);
```

Copies a vector into the preview's facing.

Behavior:

- Turns the preview to face the given direction.

Parameters:

- `preview`: preview to update.
- `v`: facing vector.

### Preview_SetPreviewAngle

```c
void Preview_SetPreviewAngle(ModelPreview *preview, s32 angle);
```

Stores the preview's angle.

Behavior:

- Sets the angle the preview model is posed at.

Parameters:

- `preview`: preview to update.
- `angle`: angle value.

### Preview_SetPreviewTransformUpdate

```c
void Preview_SetPreviewTransformUpdate(struct Object49C *object, s32 value);
```

Stores the transform update flag of a preview object.

Behavior:

- Sets whether the preview recomputes its transform on the next update.

Parameters:

- `object`: preview object.
- `value`: flag value, zero stops pose updates.

### Preview_SelectPreviewModel

```c
void Preview_SelectPreviewModel(ModelPreview *preview, s32 id, s32 extra, s32 expected);
```

Clears the preview model type, then selects the matching preview model.

Behavior:

- Replaces the preview's model with the world model that matches the id, character and kind.

Parameters:

- `preview`: preview that receives the model.
- `id`: model id to look for.
- `extra`: extra value passed to the model loader.
- `expected`: character the actor definition must have.

### Preview_DrawMenuModelItem

```c
void Preview_DrawMenuModelItem(MenuModelItem *item);
```

Draws a menu model item with fog off: builds its matrix from position, speed-driven and fixed rotation and screen-scaled size, then queues and flushes the model.

Behavior:

- Draws a menu model item at its position, rotation and screen scaled size, without fog.

Parameters:

- `item`: menu model item to draw.

### Frontend_InitModelPreviewTransform

```c
s32 Frontend_InitModelPreviewTransform(StateFrontendInitModelPreviewTransform *preview, s32 modelId, Triple first, Triple second);
```

Sets the two vectors of a model preview, clears its rotation and rotation speed and sets its model.

Behavior:

- Prepares a model preview with the two given vectors and the chosen model. The preview starts without rotation.

Parameters:

- `preview`: preview to initialize.
- `modelId`: model identifier to show.
- `first`: first vector, the scale.
- `second`: second vector, the position.

Returns: the model handle the preview ends up with.

### Frontend_SetPreviewRotation

```c
void Frontend_SetPreviewRotation(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector);
```

Stores the rotation vector of a preview object.

Behavior:

- Sets the rotation the preview object is posed at.

Parameters:

- `object`: preview object.
- `vector`: rotation vector.

### Frontend_GetPreviewRotation

```c
struct Triple Frontend_GetPreviewRotation(struct StateFrontendInitModelPreviewTransform *object);
```

Reads the rotation vector of a preview object.

Behavior:

- Returns the rotation the preview object is posed at.

Parameters:

- `object`: preview object.

Returns: the rotation vector by value.

### Frontend_SetPreviewRotationSpeed

```c
void Frontend_SetPreviewRotationSpeed(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector);
```

Stores the rotation speed vector of a preview object.

Behavior:

- Sets how fast the preview object turns on each axis.

Parameters:

- `object`: preview object.
- `vector`: rotation speed vector.

### Frontend_GetPreviewRotationSpeed

```c
struct Triple Frontend_GetPreviewRotationSpeed(struct StateFrontendInitModelPreviewTransform *object);
```

Reads the rotation speed vector of a preview object.

Behavior:

- Returns how fast the preview object turns on each axis.

Parameters:

- `object`: preview object.

Returns: the rotation speed vector by value.

---

## Related

- Uses: [resident_event_handler](../../Include/Common/resident_event_handler.md), [texture](../../Include/Common/texture.md), [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [types](../../Include/types.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
