<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Events) | [Up](Home) | [Next](Geometry)

# Gdynlight

Source: `Source/Engine/gdynlight.c`

## Data

None.

## Functions

### Gdynlight_AccumulateLightDirections

```c
void Gdynlight_AccumulateLightDirections(struct CGameDynamicLight_t *lightPool, CVector3 position, CVector3 *left, f32 *remainingIntensity);
```

No docblock yet.

### Gdynlight_AllocateWorldLight

```c
void *Gdynlight_AllocateWorldLight(s32 intrusiveList, s32 index);
```

No docblock yet.

### Gdynlight_AllocateLightNode

```c
void *Gdynlight_AllocateLightNode(void *listStorage, void *radiusDescriptor);
```

No docblock yet.

### Gdynlight_ReleaseLight

```c
void Gdynlight_ReleaseLight(void *a, CDLight *b);
```

No docblock yet.

### Gdynlight_GetFirstLight

```c
int Gdynlight_GetFirstLight(IntrusiveList *intrusiveList);
```

No docblock yet.

### Gdynlight_GetNextLight

```c
int Gdynlight_GetNextLight(void *lightPool, struct RangeNode *rangeNode);
```

No docblock yet.

---

## Related

- Uses: [Rangenode](Rangenode)
- Used By: none
- Related Blobs: none
