<!-- cakeunbake:generated, do not edit by hand -->

[Prev](events.md) | [Up](../../Home.md) | [Next](geometry.md)

# gdynlight

Source: `Source/Engine/gdynlight.c`

## Data

None.

## Functions

### Gdynlight_AccumulateLightDirections

```c
void Gdynlight_AccumulateLightDirections(struct CGameDynamicLight_t *lightPool, CVector3 position, CVector3 *left, f32 *remainingIntensity);
```

Adds the direction and weight of the active dynamic lights near a point to a light estimate.

Behavior:

- Walks the active list of lightPool. For each enabled light whose Manhattan distance to position is below its falloff radius, it takes weight = (g_dynamicLightFalloffUnit - distance / falloff) * g_dynamicLightDirectionScale, adds the unit direction toward the light times weight into left and subtracts weight from remainingIntensity.

Parameters:

- `lightPool`: Dynamic light pool whose active list is walked. Not modified.
- `position`: World position that receives the light.
- `left`: Accumulated light direction. MUST be initialized by the caller; contributions are added to it.
- `remainingIntensity`: Intensity left to share. MUST be initialized by the caller; each weight is subtracted and the result is not clamped, so it MAY go negative.

### Gdynlight_AllocateWorldLight

```c
void *Gdynlight_AllocateWorldLight(s32 intrusiveList, s32 index);
```

Allocates a dynamic light configured by one of the world's light records.

Behavior:

- Looks up light record index in g_world through Scene_GetStridedWorldRecord and passes it to Gdynlight_AllocateLightNode, which moves a light from the free list to the active list of the pool.

Parameters:

- `intrusiveList`: Address of the light pool.
- `index`: Index of the light record in the world. MUST be valid; it is not range checked.

Returns: The light, still disabled, or 0 when no free light is left.

### Gdynlight_AllocateLightNode

```c
void *Gdynlight_AllocateLightNode(void *listStorage, void *radiusDescriptor);
```

Takes a free dynamic light of a pool and binds a light record to it.

Behavior:

- Moves the head of the free list (the second list of the pool) to the front of the active list, stores radiusDescriptor as its ROM light record and clears its enabled flag. Changes nothing when the free list is empty.

Invariants:

- The returned light is disabled; the caller MUST set its position and enabled flag before it takes effect.

Parameters:

- `listStorage`: Light pool: the active list followed by the free list.
- `radiusDescriptor`: Light record that gives the falloff radius. The light keeps the pointer, so it MUST outlive the light.

Returns: The light, or 0 when no free light is left.

### Gdynlight_ReleaseLight

```c
void Gdynlight_ReleaseLight(void *a, CDLight *b);
```

Pointer hazard: The list membership is not checked; releasing a light twice or releasing a null pointer corrupts the lists or faults.

Returns an active dynamic light to the free list of its pool.

Behavior:

- Clears the light's enabled flag, unlinks it from the active list and links it at the front of the free list.

Parameters:

- `a`: Light pool: the active list followed by the free list.
- `b`: Light to release. MUST be on the active list of the pool.

### Gdynlight_GetFirstLight

```c
int Gdynlight_GetFirstLight(IntrusiveList *intrusiveList);
```

Starts a walk over a list of dynamic lights.

Behavior:

- Reads the head of the list. Changes nothing.

Parameters:

- `intrusiveList`: Light list, or a light pool, whose first member is its active list.

Returns: The address of the first light as an integer, or 0 for an empty list.

### Gdynlight_GetNextLight

```c
int Gdynlight_GetNextLight(void *lightPool, struct RangeNode *rangeNode);
```

Advances a walk over a list of dynamic lights.

Behavior:

- Reads the next link of the current light. Changes nothing.

Parameters:

- `lightPool`: Not read.
- `rangeNode`: Current light; MUST NOT be null.

Returns: The address of the following light as an integer, or 0 at the end of the list.

---

## Related

- Uses: [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
