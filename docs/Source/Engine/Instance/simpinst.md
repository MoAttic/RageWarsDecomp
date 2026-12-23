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

Initializes a simple static instance from its record.

Behavior:

- Sets the state, id, view bits, position raised by 10.24, angle from the stored rotation, a scale of 0.35 and a bounding box from the record's max radius. It copies the placement id, takes the lighting of the first player model and clears the cached list.

Parameters:

- `inst`: Instance to fill.
- `rec`: Placement record.
- `owner`: Owner reference.
- `segments`: Segment table.

### Simple_DrawCachedModel

```c
void Simple_DrawCachedModel(ObjB *obj);
```

Draws a simple instance through its cached display list.

Behavior:

- Resets the material keys and the texture cache. It calls the cached list when there is one. Otherwise it requests the model variant, records the draw into a new cached list, spawns the view effect and ends the list.

Parameters:

- `obj`: Simple instance.

### Simpinst_SpawnModelEffect

```c
void Simpinst_SpawnModelEffect(ObjB *actor, void **resource);
```

Spawns the view effect of a simple instance's model.

Behavior:

- When the view effect is on and the model flags 0x8000, it spawns effect group 148 at the instance and sizes it from the actor's radius and height.

Parameters:

- `actor`: Simple instance.
- `resource`: Model resource.

### Simpinst_DrawGroundShadow

```c
void Simpinst_DrawGroundShadow(void *actor);
```

Draws the shadow of an actor on the ground.

Behavior:

- Sizes the shadow from the actor's shadow radius and its height above the ground, never below zero, orients it to the ground and draws an intensity mask with alpha 150.

Parameters:

- `actor`: Actor that casts the shadow.

### Simpinst_RefreshModelResourceUsage

```c
void Simpinst_RefreshModelResourceUsage(ObjB *staticObject);
```

Refreshes the cache usage of a simple instance's model.

Behavior:

- When the model variant changed it locates the new variant in the model list. It then touches the model resource so it stays cached.

Parameters:

- `staticObject`: Simple instance.

### Simpinst_RegisterModelVariantResources

```c
void Simpinst_RegisterModelVariantResources(struct ObjB *object, s32 camera);
```

Registers the model variant resources of a simple instance.

Behavior:

- When the model variant changed it locates the new variant. It then unlocks the material resources and requests the paired lit resource, which it unlocks with the model.

Parameters:

- `object`: Simple instance.
- `camera`: Unused.

### Simpinst_ClearCachedResource

```c
void Simpinst_ClearCachedResource(void *staticObject);
```

Clear the cached resource of a static object.

Behavior:

- Sets the cached list pointer to null.

Parameters:

- `staticObject`: Simple instance.

### Simpinst_BuildGroundRotation

```c
CQuatern Simpinst_BuildGroundRotation(void *actor);
```

Returns the ground rotation of an actor.

Behavior:

- Returns Insthdr_BuildActorGroundRotation of the actor.

Parameters:

- `actor`: Actor.

Returns: The rotation.

### Simpinst_UpdateModelAndScale

```c
void Simpinst_UpdateModelAndScale(void *staticObject);
```

Updates the model variant and scale of a simple instance.

Behavior:

- Selects the model variant and copies the material. Unless simple objects are paused it advances the animation frame delta for kind 12 definitions, the scale transition otherwise, and updates the view bits from the room.

Parameters:

- `staticObject`: Simple instance.

### Simpinst_UpdateScaleTransition

```c
void Simpinst_UpdateScaleTransition(ObjB *staticObject);
```

Advances the scale transition of a simple instance.

Behavior:

- While flag 0x10 is set it advances the scale time and sets the scale from it until the threshold, then sets the final scale and clears the flag.

Parameters:

- `staticObject`: Simple instance.

### Simpinst_UpdateAnimationFrameDelta

```c
void Simpinst_UpdateAnimationFrameDelta(ObjB *staticObject);
```

Stores g_frameElapsedTime times the float of the object in the float.

Behavior:

- Sets the frame delta to the frame time times the definition's speed.

Parameters:

- `staticObject`: Simple instance.

### Simpinst_BuildObjectTransform

```c
void Simpinst_BuildObjectTransform(void *staticObject);
```

Builds the transform matrix of a simple instance.

Behavior:

- Builds a yaw matrix from the angle, or from the world time for definition 8, scales and translates it by the position and height with the position length limited, swaps the up and forward axes and stores the fixed point matrix.

Parameters:

- `staticObject`: Simple instance.

### Simpinst_RequestModelVariant

```c
void **Simpinst_RequestModelVariant(void *staticObject, s32 modelVariant);
```

Requests the model of a simple instance variant.

Behavior:

- When the variant changed it locates it in the model list and stores its resource. It then requests the resource from the cache and returns it, or null.

Parameters:

- `staticObject`: Simple instance.
- `modelVariant`: Variant index.

Returns: The model resource, or null.

### Simpinst_SelectModelVariant

```c
s32 Simpinst_SelectModelVariant(ObjB *staticObject);
```

Selects the model variant of a simple instance.

Behavior:

- Returns 0 for definition 12 and otherwise the definition's variant, replaced for model ids 1705 and 1706 by 1 or by 2 when the game setting 0x1000 is on.

Parameters:

- `staticObject`: Simple instance.

Returns: The variant.

### Simpinst_BuildLitGeometryResource

```c
void Simpinst_BuildLitGeometryResource(void *wanted, s32 **resourcePair);
```

Builds the lit geometry of a simple instance.

Behavior:

- Builds the lit model from the source geometry and replaces the first resource of the pair with it.

Parameters:

- `wanted`: Simple instance.
- `resourcePair`: Resource pair to update.

---

## Related

- Uses: [propgeometry](../../../Include/Common/propgeometry.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [shared_particleinstance](../../../Include/Common/shared_particleinstance.md), [Source/Engine/Cache/cache](../Cache/cache.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
