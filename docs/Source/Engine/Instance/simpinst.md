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

No docblock yet.

### Simple_DrawCachedModel

```c
void Simple_DrawCachedModel(ObjB *obj);
```

No docblock yet.

### Simpinst_SpawnModelEffect

```c
void Simpinst_SpawnModelEffect(ObjB *actor, void **resource);
```

No docblock yet.

### Simpinst_DrawGroundShadow

```c
void Simpinst_DrawGroundShadow(void *actor);
```

No docblock yet.

### Simpinst_RefreshModelResourceUsage

```c
void Simpinst_RefreshModelResourceUsage(ObjB *staticObject);
```

No docblock yet.

### Simpinst_RegisterModelVariantResources

```c
void Simpinst_RegisterModelVariantResources(struct ObjB *object, s32 camera);
```

No docblock yet.

### Simpinst_ClearCachedResource

```c
void Simpinst_ClearCachedResource(void *staticObject);
```

Clear the cached resource of a static object.

### Simpinst_BuildGroundRotation

```c
CQuatern Simpinst_BuildGroundRotation(void *actor);
```

No docblock yet.

### Simpinst_UpdateModelAndScale

```c
void Simpinst_UpdateModelAndScale(void *staticObject);
```

No docblock yet.

### Simpinst_UpdateScaleTransition

```c
void Simpinst_UpdateScaleTransition(ObjB *staticObject);
```

No docblock yet.

### Simpinst_UpdateAnimationFrameDelta

```c
void Simpinst_UpdateAnimationFrameDelta(ObjB *staticObject);
```

Stores g_frameElapsedTime times the float of the object in the float.

### Simpinst_BuildObjectTransform

```c
void Simpinst_BuildObjectTransform(void *staticObject);
```

No docblock yet.

### Simpinst_RequestModelVariant

```c
void **Simpinst_RequestModelVariant(void *staticObject, s32 modelVariant);
```

No docblock yet.

### Simpinst_SelectModelVariant

```c
s32 Simpinst_SelectModelVariant(ObjB *staticObject);
```

No docblock yet.

### Simpinst_BuildLitGeometryResource

```c
void Simpinst_BuildLitGeometryResource(void *wanted, s32 **resourcePair);
```

No docblock yet.

---

## Related

- Uses: [propgeometry](../../../Include/Common/propgeometry.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [Source/Engine/Cache/cache](../Cache/cache.md), [Source/Engine/session](../session.md)
- Used By: none
- Related Blobs: none
