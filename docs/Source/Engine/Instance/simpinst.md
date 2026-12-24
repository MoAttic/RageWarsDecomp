<!-- cakeunbake:generated, do not edit by hand -->

[Prev](insthdr.md) | [Up](../../../Home.md) | [Next](statinst.md)

# simpinst

Source: `Source/Engine/Instance/simpinst.c`

## Data

None.

## Functions

### Simple_InitSimpleInstance

```c
void Simple_InitSimpleInstance(ObjB *inst, CROMSimpleInstance *rec, s32 owner, char *segments);
```

Builds a runtime simple instance from its placement record.

Behavior:

- Sets state 3, the object type id, view bits, position (raised by 10.24), yaw from rotY, scale 0.35, height 0, bounds of maxRadius around the record position, the model key, an empty model resource, the definition (the default effect definition when variation is 0xFFFF), the room (null when region is 0xFFFF), flags with bit 2 added, cleared scale time and frame delta, the placement id, the lighting of player model 0 and no cached list.

Parameters:

- `inst`: Instance to fill. Its type, material and matrices are not written here.
- `rec`: Placement record. position, maxRadius, rotY (127 units = pi radians) and the indices are read.
- `owner`: Model directory key of the record's object type, stored in animationKey.
- `segments`: Base of the 0x20-byte room records; region indexes it without a range check.

### Simple_DrawCachedModel

```c
void Simple_DrawCachedModel(ObjB *obj);
```

Pointer hazard: cached points into the current frame's display list, so it MUST be cleared with Simpinst_ClearCachedResource before the buffer is reused.

Draws a simple instance, recording its display list on the first draw and replaying it afterwards.

Behavior:

- Resets the material keys and texture cache state. With a cached list it appends a call to it. Otherwise it requests the model (returning if it is not available), records inline a skipped display list that draws the model unless the definition kind is 12 and spawns its view effect, calls that list and unlocks the model. Writes the instance matrix for the current lighting buffer and may shorten obj->position to length 20000.

Parameters:

- `obj`: Instance to draw; type selects the model variant.

### Simpinst_SpawnModelEffect

```c
void Simpinst_SpawnModelEffect(ObjB *actor, void **resource);
```

Attaches the view-effect particle to a simple instance whose model asks for it.

Behavior:

- When the view effect is on and the model's first material record has flag 0x8000, spawns effect group 148 from the actor particle system for the instance, raised by part of its height, and sizes the spawned particle from the actor's radius and height.

Parameters:

- `actor`: Simple instance; its position and effectPosition are read.
- `resource`: Loaded model resource; section 2 is inspected.

### Simpinst_DrawGroundShadow

```c
void Simpinst_DrawGroundShadow(void *actor);
```

Draws the round ground shadow of an actor.

Behavior:

- Takes the smaller of half the shadow radius and that value minus a tenth of the height above groundY, clamped to 0, as size. Builds a ground-aligned matrix at ground level into the actor's matrix slot of the current lighting buffer and draws the intensity mask with alpha 150.

Parameters:

- `actor`: Actor that casts the shadow, with position, groundY and matrix storage.

### Simpinst_RefreshModelResourceUsage

```c
void Simpinst_RefreshModelResourceUsage(ObjB *staticObject);
```

Keeps the current model of a simple instance loaded and its materials marked in use.

Behavior:

- When type differs from loadedType it locates that variant in the model list and records resource, size and loadedType. It then requests the model from the cache and, when available, calls Geometry_RefreshMaterialResources on it and unlocks it.

Parameters:

- `staticObject`: Instance to refresh.

### Simpinst_RegisterModelVariantResources

```c
void Simpinst_RegisterModelVariantResources(struct ObjB *object, s32 camera);
```

Keeps a simple instance's model and lit geometry resident for drawing.

Behavior:

- When type differs from loadedType it locates that variant and records resource, size and loadedType. When the model is available it unlocks its material resources, requests the paired lit geometry resource (built by Simpinst_BuildLitGeometryResource, held in block), and unlocks both.

Parameters:

- `object`: Instance to register.
- `camera`: Not read.

### Simpinst_ClearCachedResource

```c
void Simpinst_ClearCachedResource(void *staticObject);
```

Forgets the display list recorded for a simple instance.

Behavior:

- Sets cached to null so the next draw records it again.

Parameters:

- `staticObject`: Simple instance.

### Simpinst_BuildGroundRotation

```c
CQuatern Simpinst_BuildGroundRotation(void *actor);
```

Returns the rotation that lays an actor's frame on the ground.

Behavior:

- Forwards to Insthdr_BuildActorGroundRotation; changes nothing itself.

Parameters:

- `actor`: Actor to orient.

Returns: The ground-aligned rotation quaternion.

### Simpinst_UpdateModelAndScale

```c
void Simpinst_UpdateModelAndScale(void *staticObject);
```

Advances a simple instance by one frame.

Behavior:

- Selects the model variant into type and copies the definition's material. Unless simple objects are paused, a kind 12 definition gets frameDelta = frame time * speed, any other with flag 0x10 grows its scale (clearing the flag when done), and scene takes the room's view bits, or g_defaultCameraSurfaceType without a room.

Parameters:

- `staticObject`: Simple instance.

### Simpinst_UpdateScaleTransition

```c
void Simpinst_UpdateScaleTransition(ObjB *staticObject);
```

Grows a simple instance toward its final scale.

Behavior:

- While flag 0x10 is set, adds scaled frame time to scaleTime and sets scale proportionally; once the threshold is reached it sets the final scale and clears the flag. Otherwise changes nothing.

Parameters:

- `staticObject`: Simple instance.

### Simpinst_UpdateAnimationFrameDelta

```c
void Simpinst_UpdateAnimationFrameDelta(ObjB *staticObject);
```

Computes how far a simple instance's animation advances this frame.

Behavior:

- Sets frameDelta to g_frameElapsedTime times the definition's speed.

Parameters:

- `staticObject`: Simple instance.

### Simpinst_BuildObjectTransform

```c
void Simpinst_BuildObjectTransform(void *staticObject);
```

Builds the world matrix of a simple instance for the current lighting buffer.

Behavior:

- Rotates by yaw (the world elapsed time for definition kind 8, else angle), scales uniformly, translates to the position raised by height, swaps the up and forward axes and stores the fixed-point matrix in matrices[g_lightingBufferIndex]. First shortens obj position to length 20000 if longer.

Parameters:

- `staticObject`: Simple instance.

### Simpinst_RequestModelVariant

```c
void **Simpinst_RequestModelVariant(void *staticObject, s32 modelVariant);
```

Obtains the model resource of a chosen variant of a simple instance.

Behavior:

- When the variant differs from loadedType it locates it (variant modulo the list count) in the instance's model list and records resource, size and loadedType. It then requests the resource from the cache.

Parameters:

- `staticObject`: Simple instance.
- `modelVariant`: Variant index; non-negative.

Returns: The locked model resource, which the caller MUST unlock, or 0 when it is not available.

### Simpinst_SelectModelVariant

```c
s32 Simpinst_SelectModelVariant(ObjB *staticObject);
```

Chooses which model variant a simple instance shows.

Behavior:

- Reads the definition's variant and, for object type ids 1705 and 1706, overrides it from the game setting flags. Changes nothing.

Parameters:

- `staticObject`: Simple instance.

Returns: 0 for definition kind 12; for ids 1705 and 1706, 2 when flag 0x1000 is set, else 1 when flag 0x800 is set; otherwise the definition's variant.

### Simpinst_BuildLitGeometryResource

```c
void Simpinst_BuildLitGeometryResource(void *wanted, s32 **resourcePair);
```

Cache builder callback that lights a simple instance's model geometry.

Behavior:

- Runs Lighting_BuildLitModel on the pair's source geometry with the instance's block data, bounds and current matrix, and replaces the pair's first resource with the result.

Parameters:

- `wanted`: Simple instance passed to the paired request.
- `resourcePair`: Resource pair whose first entry is read and replaced.

---

## Related

- Uses: [propgeometry](../../../Include/Common/propgeometry.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [shared_particleinstance](../../../Include/Common/shared_particleinstance.md), [Source/Engine/Cache/cache](../Cache/cache.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
