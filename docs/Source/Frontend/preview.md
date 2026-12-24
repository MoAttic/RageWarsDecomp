<!-- cakeunbake:generated, do not edit by hand -->

[Prev](playercount.md) | [Up](../../Home.md) | [Next](profilereset.md)

# preview

Source: `Source/Frontend/preview.c`

## Data

### struct FrontendModelHeader

```c
struct FrontendModelHeader
```

Head of a cached model info section, up to its actor definition index.

Behavior:

- Preview model matching reads the definition index to compare the model's actor definition.

## Functions

### Preview_SelectMatchingPreviewModel

```c
void Preview_SelectMatchingPreviewModel(ModelPreview *preview, s32 id, s32 extra, s32 expected);
```

Binds a preview to the first world model whose id, character and actor kind all match.

Behavior:

- Scans the world's model id table, temporarily locking each candidate's cache resources. On the first match stores the model index and id in the preview actor and loads the model; with no match the preview is unchanged.

Parameters:

- `preview`: preview that receives the model.
- `id`: model id to look for.
- `extra`: value forwarded to Gobjinst_LoadModel.
- `expected`: character the actor definition must have.

### Preview_DrawModelPreview

```c
void Preview_DrawModelPreview(ModelPreview *self);
```

Draws a preview's actor at its current location and angles.

Behavior:

- Does nothing unless a model is loaded. Otherwise appends projection and render-state commands to the display list, poses the actor, applies pitch and yaw and draws it with fog disabled, restoring the fog setting afterwards.

Parameters:

- `self`: preview to draw.

### Preview_InitModelPreview

```c
void *Preview_InitModelPreview(ModelPreview *self, s32 id, s32 modelKind, s32 previewModelId, s32 extra, CVector3 position, CVector3 facing, f32 scale, s32 pitchDegrees);
```

Creates a menu preview actor from an actor definition and runs its first update.

Behavior:

- Loads the preview projection, copies the definition with gameplay fields cleared, scales it for the screen size, initialises and updates the actor, and for actor kind 9 binds the matching model. Without a definition it only marks the preview unloaded.

Parameters:

- `self`: preview to initialise.
- `id`: actor kind used to find the definition.
- `modelKind`: character used to find the definition and model.
- `previewModelId`: model id the actor is created with.
- `extra`: value forwarded to the model loader.
- `position`: per-axis model scale, before the screen size ratio.
- `facing`: location of the model in camera space.
- `scale`: yaw angle in degrees.
- `pitchDegrees`: pitch applied to the pose, in degrees.

Returns: the preview's copy of the actor definition, or 0 when none exists.

Note: The position, facing and scale names do not match their use, which is scale, location and yaw.

### Preview_SetPreviewPosition

```c
void Preview_SetPreviewPosition(ModelPreview *preview, CVector3 v);
```

Stores the preview's scale vector.

Behavior:

- Writes the position field, which Preview_InitModelPreview uses as the model scale; drawing does not read it again.

Parameters:

- `preview`: preview to update.
- `v`: vector to store.

### Preview_SetPreviewFacing

```c
void Preview_SetPreviewFacing(ModelPreview *preview, CVector3 v);
```

Moves a preview model to a new camera-space location.

Behavior:

- Writes the facing field, which every draw transforms into the actor position.

Parameters:

- `preview`: preview to update.
- `v`: location vector.

### Preview_SetPreviewAngle

```c
void Preview_SetPreviewAngle(ModelPreview *preview, s32 angle);
```

Sets the yaw of a preview model.

Behavior:

- Writes the angle field without conversion; drawing reads the same bits as a float in degrees.

Parameters:

- `preview`: preview to update.
- `angle`: bit pattern of a 32-bit float angle in degrees.

### Preview_SetPreviewTransformUpdate

```c
void Preview_SetPreviewTransformUpdate(struct ModelPreview *preview, s32 value);
```

Controls whether a preview reapplies root motion and pitch on every draw.

Behavior:

- Writes the pose update flag. With zero the pose is recomputed only while no animation is pending.

Parameters:

- `preview`: preview to update.
- `value`: nonzero to recompute on every draw.

### Preview_SelectPreviewModel

```c
void Preview_SelectPreviewModel(ModelPreview *preview, s32 id, s32 extra, s32 expected);
```

Replaces a preview's model with the world model matching an id and character.

Behavior:

- Sets the preview actor type to 0xFFFF, then calls Preview_SelectMatchingPreviewModel; the type stays 0xFFFF when nothing matches.

Parameters:

- `preview`: preview that receives the model.
- `id`: model id to look for.
- `extra`: value forwarded to the model loader.
- `expected`: character the actor definition must have.

### Preview_DrawMenuModelItem

```c
void Preview_DrawMenuModelItem(MenuModelItem *item);
```

Draws a spinning menu model item with its position, rotation and screen-scaled size.

Behavior:

- Unless the model is -1, appends render commands, builds the item's matrix for the current frame buffer from frame-driven spin and fixed rotation and queues and flushes the model. Fog is disabled during the draw and then restored.

Parameters:

- `item`: menu model item; rotation is in degrees and speed in degrees per frame.

### Frontend_InitModelPreviewTransform

```c
s32 Frontend_InitModelPreviewTransform(StateFrontendInitModelPreviewTransform *preview, s32 modelId, Triple first, Triple second);
```

Prepares a menu model item with a scale, a position and a model, without rotation or spin.

Behavior:

- Stores both vectors, zeroes rotation and rotation speed, resolves the model with Model_SetPreviewModel and clears the render flags.

Parameters:

- `preview`: item to initialise.
- `modelId`: model identifier; 0 or less selects no model.
- `first`: model scale per axis.
- `second`: model position.

Returns: the resolved model handle, or -1 for no model.

### Frontend_SetPreviewRotation

```c
void Frontend_SetPreviewRotation(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector);
```

Sets the fixed rotation of a menu model item.

Behavior:

- Overwrites the item's rotation vector.

Parameters:

- `object`: menu model item.
- `vector`: rotation per axis, in degrees.

### Frontend_GetPreviewRotation

```c
struct Triple Frontend_GetPreviewRotation(struct StateFrontendInitModelPreviewTransform *object);
```

Reads the fixed rotation of a menu model item.

Behavior:

- Returns a copy of the rotation vector and changes no state.

Parameters:

- `object`: menu model item.

Returns: the rotation per axis, in degrees.

### Frontend_SetPreviewRotationSpeed

```c
void Frontend_SetPreviewRotationSpeed(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector);
```

Sets how fast a menu model item spins.

Behavior:

- Overwrites the item's rotation speed vector.

Parameters:

- `object`: menu model item.
- `vector`: spin per axis, in degrees per frame.

### Frontend_GetPreviewRotationSpeed

```c
struct Triple Frontend_GetPreviewRotationSpeed(struct StateFrontendInitModelPreviewTransform *object);
```

Reads the spin rate of a menu model item.

Behavior:

- Returns a copy of the rotation speed vector and changes no state.

Parameters:

- `object`: menu model item.

Returns: the spin per axis, in degrees per frame.

---

## Related

- Uses: [resident_event_handler](../../Include/Common/resident_event_handler.md), [texture](../../Include/Common/texture.md), [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [types](../../Include/types.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
