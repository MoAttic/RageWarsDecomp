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

No docblock yet.

### Statinst_InitializePlacedProp

```c
void Statinst_InitializePlacedProp(ObjA *prop, PackedPlacedPropDefinition *record, s32 owner, char *segments, f32 spacing);
```

No docblock yet.

### advancePropKey_statinst_initplacedprop

```c
static inline s32 advancePropKey_statinst_initplacedprop(void);
```

No docblock yet.

### Statinst_InitPlacedProp

```c
void Statinst_InitPlacedProp(ObjA *prop, PlacedPropRecord *record, s32 owner, char *segments);
```

No docblock yet.

### select_key

```c
static inline int select_key(StaticModelAnimationDescriptor *descriptor, u32 timer);
```

No docblock yet.

### Statinst_UpdateDistanceFade

```c
s32 Statinst_UpdateDistanceFade(void *prop, s32 cameraAddress);
```

No docblock yet.

### Statinst_DrawDistanceFadedModel

```c
void Statinst_DrawDistanceFadedModel(ObjA *owner, void *camera);
```

No docblock yet.

### Statinst_DrawModel

```c
void Statinst_DrawModel(ObjA *owner, void *camera);
```

No docblock yet.

### Statinst_DispatchAttachmentEvents

```c
void Statinst_DispatchAttachmentEvents(void *object, s32 all);
```

No docblock yet.

### Statinst_AcquireGeometry

```c
void *Statinst_AcquireGeometry(ResourceOwner *owner,s32 index);
```

No docblock yet.

### Statinst_FindPlacedPropIndex

```c
int Statinst_FindPlacedPropIndex(void *wanted,int key);
```

No docblock yet.

### Statinst_RegisterGeometryResources

```c
void Statinst_RegisterGeometryResources(void *owner, void *camera);
```

No docblock yet.

### Statinst_GetPropModelIndex

```c
int Statinst_GetPropModelIndex(char *object);
```

Return the prop's model index, or 0 when the 0x40 status flag suppresses it.

### Statinst_GetPropGeometryIndex

```c
s32 Statinst_GetPropGeometryIndex(struct ObjA *object);
```

Return the geometry index (near value) of the prop's linked fade definition.

### Statinst_DrawForGameMode

```c
void Statinst_DrawForGameMode(void *owner, void *camera);
```

No docblock yet.

### Statinst_RefreshResourceUsage

```c
void Statinst_RefreshResourceUsage(void *resourceBinding);
```

No docblock yet.

### Statinst_CollectPropResources

```c
s32 *Statinst_CollectPropResources(void *prop, s32 model, s32 geometryVariant, s32 *nextResource);
```

No docblock yet.

### Statinst_AdvanceResourceKey

```c
int Statinst_AdvanceResourceKey(void);
```

Advance the wrapping counter g_staticObjectResourceSerial, resetting to 0x380000.

### Statinst_BuildLitGeometryResource

```c
void Statinst_BuildLitGeometryResource(void *wanted, s32 **resourcePair);
```

No docblock yet.

### Statinst_DrawGeometryVariant

```c
void Statinst_DrawGeometryVariant(OwnerStaticInstanceDrawGeometryVariant *owner, s32 drawContext, s32 remaining, s32 key);
```

No docblock yet.

### Statinst_SelectDistanceVariant

```c
int Statinst_SelectDistanceVariant(void *object);
```

Return the near value while the resource state is below twice the threshold, else the far value.

### Statinst_SelectGameModeVariant

```c
s8 Statinst_SelectGameModeVariant(LevelActor *actor);
```

No docblock yet.

---

## Related

- Uses: [propgeometry](../../../Include/Common/propgeometry.md), [Include/Engine/Instance/Statinst/statinst](../../../Include/Engine/Instance/Statinst/statinst.md), [Include/Engine/cache](../../../Include/Engine/cache.md), [Source/Engine/Cache/cache](../Cache/cache.md)
- Used By: none
- Related Blobs: none
