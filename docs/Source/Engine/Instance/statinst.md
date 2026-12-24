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

Takes the next resource serial number for a placed prop.

Behavior:

- Increments g_staticObjectResourceSerial and resets it to 0x380000 when it reaches 0x3FFFFF.

Returns: The new serial number.

### Statinst_InitializePlacedProp

```c
void Statinst_InitializePlacedProp(ObjA *prop, PackedPlacedPropDefinition *record, s32 owner, char *segments, f32 spacing);
```

Initializes a static instance from a packed placed prop record that positions it on the level grid.

Behavior:

- Resets the render state, caches the definition's squared radius and builds the placement matrix from the grid cell, height (times 5.12), axis mirrors, quarter turn and scale. Sets the bounds and surface type, links the path segment, takes a new resource serial and marks vertex colors stale.

Parameters:

- `prop`: Instance to fill.
- `record`: Packed record; placement bits 0-1 select the quarter turn, 0x10 mirrors x and 0x20 mirrors z.
- `owner`: Model directory key stored on the instance.
- `segments`: Base of the 32-byte path segment records; segment index 0xFFFF links none.
- `spacing`: World units per grid cell.

Note: Flag 0x40 gives a cube of half-size 102.4 and the default surface type; otherwise the bounds are the six extents times 10.24 with a 0.5 margin and the record's value is the surface type.
Note: DE builds add flags 0x50 to actor types 9 and 10.

### advancePropKey_statinst_initplacedprop

```c
static inline s32 advancePropKey_statinst_initplacedprop(void);
```

Takes the next resource serial number for a prop placed from a full record.

Behavior:

- Increments g_staticObjectResourceSerial and resets it to 0x380000 when it reaches 0x3FFFFF.

Returns: The new serial number.

### Statinst_InitPlacedProp

```c
void Statinst_InitPlacedProp(ObjA *prop, PlacedPropRecord *record, s32 owner, char *segments);
```

Initializes a static instance from a placed prop record with a full position, scale and rotation.

Behavior:

- Resets the render state, caches the definition's squared radius and builds the placement matrix from the normalized quaternion (bytes over 127), scale and position. Sets the bounds and surface type, links the path segment, takes a new resource serial and marks vertex colors stale.

Parameters:

- `prop`: Instance to fill.
- `record`: Placed prop record; its extents are the high halves of floats.
- `owner`: Model directory key stored on the instance.
- `segments`: Base of the 32-byte path segment records; segment index 0xFFFF links none.

Note: Flag 0x40 gives a cube of half-size 102.4 and the default surface type; otherwise the bounds are the extents around the position with a 0.5 margin and the record's value is the surface type.
Note: DE builds add flags 0x50 to actor types 9 and 10.

### select_key

```c
static inline int select_key(StaticModelAnimationDescriptor *descriptor, u32 timer);
```

Picks the near or far model key of a descriptor for a squared camera distance.

Behavior:

- Reads the descriptor only.

Parameters:

- `descriptor`: Model descriptor with both keys and the distance period.
- `timer`: Squared distance to the camera, as stored on the instance.

Returns: key2 when timer is at least twice the period, otherwise key.

### Statinst_UpdateDistanceFade

```c
s32 Statinst_UpdateDistanceFade(void *prop, s32 cameraAddress);
```

Steps a static instance's distance fade and reports whether it is still to be drawn.

Behavior:

- Stores the squared camera distance in the instance timer and selects the near or far model key. With no key it lowers the fade by one, or clears it when flag 0x200 is set; with a key it raises the fade by one up to 8, or sets 8 when flag 0x200 is set. It sets flag 4 while stepping and clears it on the instant fade-in.

Parameters:

- `prop`: Static instance.
- `cameraAddress`: Address of the gameplay camera.

Returns: 0 when there is no key and the fade is already zero or is cleared at once, otherwise 1.

### Statinst_DrawDistanceFadedModel

```c
void Statinst_DrawDistanceFadedModel(ObjA *owner, void *camera);
```

Draws a static instance with the model variant and alpha given by its distance fade.

Behavior:

- Skips flag 0x40 instances and faded-out ones with no key. It acquires the variant and its lit model, animates the vertex colors once per frame, draws at once with alpha fade times 32 while fading or queues it when opaque, records the frame and restores the model fill globals.

Parameters:

- `owner`: Static instance.
- `camera`: Not read.

Note: With no key and a remaining fade it draws the near model while fading out.

### Statinst_DrawModel

```c
void Statinst_DrawModel(ObjA *owner, void *camera);
```

Draws a static instance with its near model, without distance fading.

Behavior:

- Skips flag 0x40 instances. It acquires the near variant and its lit model, animates the vertex colors once per frame, draws at once when the model fill mode is on or else queues the instance, releases both resources and records the frame.

Parameters:

- `owner`: Static instance.
- `camera`: Not read.

### Statinst_DispatchAttachmentEvents

```c
void Statinst_DispatchAttachmentEvents(void *object, s32 all);
```

Delivers the contact effects attached to a static instance's model.

Behavior:

- Requests the model directory and its attachment table (section 3), and for each selected attachment transforms its offset by the instance matrix and delivers a contact effect of the attachment's type there. Releases both resources.

Parameters:

- `object`: Static instance.
- `all`: Nonzero to deliver every attachment; zero delivers only type 8.

### Statinst_AcquireGeometry

```c
void *Statinst_AcquireGeometry(ResourceOwner *owner,s32 index);
```

Gets a referenced model geometry resource for one variant of a static instance.

Behavior:

- A held resource is locked and returned whatever the index. Otherwise a new variant index is resolved through the model index directory and cached on the instance as key and size, then that geometry is requested from the cache.

Parameters:

- `owner`: Static instance with its directory key and variant cache.
- `index`: Variant index, wrapped by the directory's entry count.

Returns: The geometry resource, or null when none is selected or it is not available. The caller MUST unlock it.

Note: A failed directory request leaves the previously selected variant in place, and that one is requested.

### Statinst_FindPlacedPropIndex

```c
int Statinst_FindPlacedPropIndex(void *wanted,int key);
```

Finds the position of a placed prop instance in a level's instance list.

Behavior:

- Walks the 232-byte records of section 0 of the pack and compares addresses.

Parameters:

- `wanted`: Instance address to find.
- `key`: Address of the pack holding the list.

Returns: The zero-based index, or -1 when the address is not a record of the list.

### Statinst_RegisterGeometryResources

```c
void Statinst_RegisterGeometryResources(void *owner, void *camera);
```

Requests the geometry and lit model of a static instance so they are resident.

Behavior:

- Skips flag 0x40 instances. It acquires the variant named by the instance type byte, unlocks its material resources, requests the paired lit model and releases both.

Parameters:

- `owner`: Static instance.
- `camera`: Not read.

### Statinst_GetPropModelIndex

```c
int Statinst_GetPropModelIndex(struct ObjA *object);
```

Gets the material variation argument of a static instance's model descriptor.

Behavior:

- Reads the instance flags and descriptor only.

Parameters:

- `object`: Static instance.

Returns: The descriptor's argument, or 0 when flag 0x40 hides the instance.

### Statinst_GetPropGeometryIndex

```c
s32 Statinst_GetPropGeometryIndex(struct ObjA *object);
```

Gets the near model variant index of a static instance.

Behavior:

- Reads the descriptor only.

Parameters:

- `object`: Static instance.

Returns: The descriptor's near key; -1 means no model.

### Statinst_DrawForGameMode

```c
void Statinst_DrawForGameMode(void *owner, void *camera);
```

Draws a static instance the way the current game mode requires.

Behavior:

- Draws the plain near model when g_gameSettings.local is nonzero and the distance-faded model otherwise.

Parameters:

- `owner`: Static instance.
- `camera`: Passed on; neither draw path reads it.

### Statinst_RefreshResourceUsage

```c
void Statinst_RefreshResourceUsage(void *resourceBinding);
```

Keeps the lit model of a static instance that was not drawn this frame fresh in the cache.

Behavior:

- When flag 0x40 is clear and the instance's color frame differs from the game frame, touches the lit resource by its key.

Parameters:

- `resourceBinding`: Static instance.

### Statinst_CollectPropResources

```c
s32 *Statinst_CollectPropResources(void *prop, s32 model, s32 geometryVariant, s32 *nextResource);
```

Appends every resource a static instance needs for one variant to a resource list.

Behavior:

- Acquires the variant geometry, stores it on the instance and in the list, appends its material resources and then the paired lit model, requested without waiting, when it is available.

Parameters:

- `prop`: Static instance.
- `model`: Material variation passed to the material collection.
- `geometryVariant`: Model variant index.
- `nextResource`: Next free slot of the output list; MUST have room for all entries.

Returns: The next free slot, unchanged when no geometry is available.

### Statinst_AdvanceResourceKey

```c
int Statinst_AdvanceResourceKey(void);
```

Takes the next placed-object resource serial number.

Behavior:

- Increments g_staticObjectResourceSerial and resets it to 0x380000 when it reaches 0x3FFFFF.

Returns: The new serial number.

### Statinst_BuildLitGeometryResource

```c
void Statinst_BuildLitGeometryResource(void *wanted, s32 **resourcePair);
```

Builds the lit model for a static instance when the cache loads the paired resource.

Behavior:

- Lights the source geometry with the instance's cached lit block, bounds and transform and installs the result as the first resource of the pair.

Parameters:

- `wanted`: Static instance that owns the request.
- `resourcePair`: Pair whose first entry points at the source geometry.

### Statinst_DrawGeometryVariant

```c
void Statinst_DrawGeometryVariant(OwnerStaticInstanceDrawGeometryVariant *owner, s32 drawContext, s32 remaining, s32 key);
```

Draws one chosen model variant of a static instance.

Behavior:

- Acquires the variant and its lit model, animates the vertex colors once per frame, draws at once when the model fill mode is on or else queues the instance, releases both resources and records the frame.

Parameters:

- `owner`: Static instance.
- `drawContext`: Not read.
- `remaining`: Material pass passed to the geometry draw.
- `key`: Model variant index.

### Statinst_SelectDistanceVariant

```c
int Statinst_SelectDistanceVariant(void *object);
```

Picks an actor's near or far model variant by its distance value.

Behavior:

- Reads the actor and its definition only.

Parameters:

- `object`: Level actor.

Returns: The near value while resourceState is below twice the threshold, otherwise the far value.

### Statinst_SelectGameModeVariant

```c
s8 Statinst_SelectGameModeVariant(LevelActor *actor);
```

Picks an actor's model variant for the current game mode.

Behavior:

- Reads g_gameSettings.local, the actor and its definition.

Parameters:

- `actor`: Level actor.

Returns: The near value in local mode or while resourceState is below twice the threshold, otherwise the far value.

---

## Related

- Uses: [propgeometry](../../../Include/Common/propgeometry.md), [Include/Engine/Instance/Statinst/statinst](../../../Include/Engine/Instance/Statinst/statinst.md), [Include/Engine/cache](../../../Include/Engine/cache.md), [Source/Engine/Cache/cache](../Cache/cache.md)
- Used By: none
- Related Blobs: none
