<!-- cakeunbake:generated, do not edit by hand -->

[Prev](simpinst.md) | [Up](../../../Home.md) | [Next](../Ppdecom/early_register_tables.md)

# statinst

Source: `Source/Engine/Instance/statinst.c`

## Data

None.

## Functions

### advancePropKey

```c
static inline s32 advancePropKey(void);
```

Advances the serial number given to placed props and wraps it to the start of its range.

Returns: The new serial number.

### Statinst_InitializePlacedProp

```c
void Statinst_InitializePlacedProp(ObjA *prop, PackedPlacedPropDefinition *record, s32 owner, char *segments, f32 spacing);
```

Initializes a static instance from a placed prop definition.

Behavior:

- Resets the render indices, sets the id, owner and descriptor from the record, copies the transform, flags and position fields and takes a resource key from the advancing counter. It sets the color frame to the previous frame.

Parameters:

- `prop`: Instance to fill.
- `record`: Packed prop definition.
- `owner`: Owner reference.
- `segments`: Segment table.
- `spacing`: Spacing value.

### advancePropKey_statinst_initplacedprop

```c
static inline s32 advancePropKey_statinst_initplacedprop(void);
```

Advances the serial number given to placed props and wraps it to the start of its range.

Returns: The new serial number.

### Statinst_InitPlacedProp

```c
void Statinst_InitPlacedProp(ObjA *prop, PlacedPropRecord *record, s32 owner, char *segments);
```

Initializes a static instance from a placed prop record.

Behavior:

- Resets the render indices, sets the id, owner and descriptor from the record, copies the transform and flags and takes a resource key from the advancing counter. It sets the color frame to the previous frame.

Parameters:

- `prop`: Instance to fill.
- `record`: Placed prop record.
- `owner`: Owner reference.
- `segments`: Segment table.

### select_key

```c
static inline int select_key(StaticModelAnimationDescriptor *descriptor, u32 timer);
```

Picks one of a descriptor's two models: the first for two periods, the second after that.

Parameters:

- `descriptor`: Animation descriptor with both keys and the period.
- `timer`: Time within the cycle.

Returns: Key of the model to draw.

### Statinst_UpdateDistanceFade

```c
s32 Statinst_UpdateDistanceFade(void *prop, s32 cameraAddress);
```

Updates the distance fade of a static instance.

Behavior:

- Stores the squared distance to the camera and picks the resource key for it, the far key at twice the descriptor period and beyond and the near key otherwise. With no key it fades out by one step, or at once for flag 0x200, and returns 0 when the fade has reached zero. Otherwise it fades in by one step up to 8 and returns 1.

Parameters:

- `prop`: Static instance.
- `cameraAddress`: Camera address.

Returns: 1 while the instance is visible, otherwise 0.

### Statinst_DrawDistanceFadedModel

```c
void Statinst_DrawDistanceFadedModel(ObjA *owner, void *camera);
```

Draws a static instance with its distance fade.

Behavior:

- Skips hidden instances. It acquires the geometry variant, requests the paired lit resource and queues the model instance with the fade, then records the draw frame.

Parameters:

- `owner`: Static instance.
- `camera`: Camera used.

### Statinst_DrawModel

```c
void Statinst_DrawModel(ObjA *owner, void *camera);
```

Draws a static instance model.

Behavior:

- Skips hidden instances, acquires the geometry variant and its lit resource and queues the model instance, then records the draw frame.

Parameters:

- `owner`: Static instance.
- `camera`: Camera used.

### Statinst_DispatchAttachmentEvents

```c
void Statinst_DispatchAttachmentEvents(void *object, s32 all);
```

Dispatches the attachment events of a static instance.

Behavior:

- Requests the instance's model resource and its attachment table and delivers a contact effect at the transformed offset of each attachment, for every attachment or only the ones flagged by the all argument.

Parameters:

- `object`: Static instance.
- `all`: Nonzero to dispatch all attachments.

### Statinst_AcquireGeometry

```c
void *Statinst_AcquireGeometry(ResourceOwner *owner,s32 index);
```

Acquires the geometry of a static instance.

Behavior:

- Returns the held resource, locked, when there is one. Otherwise it looks up the variant in the model index and, when the index changed, records the selected resource. It requests the selected resource from the cache and returns it, or null.

Parameters:

- `owner`: Static instance.
- `index`: Variant index.

Returns: The geometry resource, or null.

### Statinst_FindPlacedPropIndex

```c
int Statinst_FindPlacedPropIndex(void *wanted,int key);
```

Finds the index of a prop record in the placement list.

Behavior:

- Walks the 232 byte records of the list at the key and returns the index of the one at the given address, or -1.

Parameters:

- `wanted`: Record address to find.
- `key`: Placement list key.

Returns: The index, or -1.

### Statinst_RegisterGeometryResources

```c
void Statinst_RegisterGeometryResources(void *owner, void *camera);
```

Registers the geometry resources of a static instance.

Behavior:

- Skips hidden instances. It acquires the geometry, unlocks its material resources, requests the paired lit resource with the registration flags and unlocks them.

Parameters:

- `owner`: Static instance.
- `camera`: Unused.

### Statinst_GetPropModelIndex

```c
int Statinst_GetPropModelIndex(struct ObjA *object);
```

Return the prop's model index, or 0 when the 0x40 status flag suppresses it.

Behavior:

- Returns 0 for a hidden instance, otherwise the prop model index of its geometry variant.

Parameters:

- `object`: Static instance.

Returns: The model index.

### Statinst_GetPropGeometryIndex

```c
s32 Statinst_GetPropGeometryIndex(struct ObjA *object);
```

Return the geometry index (near value) of the prop's linked fade definition.

Behavior:

- Returns the near value of the prop's definition.

Parameters:

- `object`: Static instance.

Returns: The near value.

### Statinst_DrawForGameMode

```c
void Statinst_DrawForGameMode(void *owner, void *camera);
```

Draws a static instance for the current game mode.

Behavior:

- In local mode it draws the plain model, otherwise the distance faded model.

Parameters:

- `owner`: Static instance.
- `camera`: Camera used.

### Statinst_RefreshResourceUsage

```c
void Statinst_RefreshResourceUsage(void *resourceBinding);
```

Refreshes the cache usage of a static instance's lit resource.

Behavior:

- For a visible instance not drawn this frame it touches the lit resource by its key.

Parameters:

- `resourceBinding`: Static instance.

### Statinst_CollectPropResources

```c
s32 *Statinst_CollectPropResources(void *prop, s32 model, s32 geometryVariant, s32 *nextResource);
```

Collects the resources that a static prop uses.

Behavior:

- Acquires the geometry of the variant, stores it and its material resources in the list and requests the paired lit resource, which it appends when it exists.

Parameters:

- `prop`: Static instance.
- `model`: Model index.
- `geometryVariant`: Variant index.
- `nextResource`: Output list cursor.

Returns: The list cursor after the added resources.

### Statinst_AdvanceResourceKey

```c
int Statinst_AdvanceResourceKey(void);
```

Advance the wrapping counter g_staticObjectResourceSerial, resetting to 0x380000.

Behavior:

- Adds 1 to the serial and wraps it to 0x380000 at 0x3FFFFF.

Returns: The new serial.

### Statinst_BuildLitGeometryResource

```c
void Statinst_BuildLitGeometryResource(void *wanted, s32 **resourcePair);
```

Builds the lit geometry of a static instance.

Behavior:

- Builds the lit model from the source geometry with the instance's resource and runtime state and replaces the first resource of the pair with it.

Parameters:

- `wanted`: Static instance.
- `resourcePair`: Resource pair to update.

### Statinst_DrawGeometryVariant

```c
void Statinst_DrawGeometryVariant(OwnerStaticInstanceDrawGeometryVariant *owner, s32 drawContext, s32 remaining, s32 key);
```

Draws one geometry variant of a static instance.

Behavior:

- Acquires the variant geometry and its paired lit resource, marks the resource in use and queues the model instance with the remaining count. It unlocks the resources and records the draw frame.

Parameters:

- `owner`: Static instance.
- `drawContext`: Draw context.
- `remaining`: Remaining value passed to the queue.
- `key`: Variant key.

### Statinst_SelectDistanceVariant

```c
int Statinst_SelectDistanceVariant(void *object);
```

Return the near value while the resource state is below twice the threshold, else the far value.

Behavior:

- Returns the definition's near value while the actor's resource state is below twice the threshold and the far value after that.

Parameters:

- `object`: Actor.

Returns: The variant value.

### Statinst_SelectGameModeVariant

```c
s8 Statinst_SelectGameModeVariant(LevelActor *actor);
```

Selects the variant of an actor for the game mode.

Behavior:

- In local mode returns the near value. Otherwise it returns the near or far value by the resource state threshold.

Parameters:

- `actor`: Actor.

Returns: The variant value.

---

## Related

- Uses: [propgeometry](../../../Include/Common/propgeometry.md), [Include/Engine/Instance/Statinst/statinst](../../../Include/Engine/Instance/Statinst/statinst.md), [Include/Engine/cache](../../../Include/Engine/cache.md), [Source/Engine/Cache/cache](../Cache/cache.md)
- Used By: none
- Related Blobs: none
