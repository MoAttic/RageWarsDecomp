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

Adds the pull of every active dynamic light near a point.

Behavior:

- For each enabled light whose Manhattan distance to position is below its falloff radius, it adds the unit direction to the light, scaled by the remaining falloff share, into left, and subtracts that weight from the remaining intensity.

Parameters:

- `lightPool`: Light pool holding the active list.
- `position`: Point lit.
- `left`: Accumulated light direction, added to.
- `remainingIntensity`: Intensity left to share, reduced by each light weight.

### Gdynlight_AllocateWorldLight

```c
void *Gdynlight_AllocateWorldLight(s32 intrusiveList, s32 index);
```

Takes a dynamic light for a light record of the world.

Behavior:

- Looks up the world record at index and takes a light for it through Gdynlight_AllocateLightNode.

Parameters:

- `intrusiveList`: Light pool storage.
- `index`: Index of the light record in the world.

Returns: The light, or 0 when the free list is empty.

### Gdynlight_AllocateLightNode

```c
void *Gdynlight_AllocateLightNode(void *listStorage, void *radiusDescriptor);
```

Takes a dynamic light from the free list of a pool.

Behavior:

- Moves the first free light to the front of the active list, binds the light record to it and leaves it disabled.

Parameters:

- `listStorage`: Light pool: the active list followed by the free list.
- `radiusDescriptor`: Light record that gives the falloff radius.

Returns: The light, or 0 when no free light is left.

### Gdynlight_ReleaseLight

```c
void Gdynlight_ReleaseLight(void *a, CDLight *b);
```

Returns a dynamic light to the free list.

Behavior:

- Disables the light, takes it off the active list and puts it at the front of the free list.

Parameters:

- `a`: Light pool: the active list followed by the free list.
- `b`: Light to release.

### Gdynlight_GetFirstLight

```c
int Gdynlight_GetFirstLight(IntrusiveList *intrusiveList);
```

Starts a walk over a list of lights.

Behavior:

- Returns the head of the list.

Parameters:

- `intrusiveList`: Light list.

Returns: The first light as an integer address, or 0 for an empty list.

### Gdynlight_GetNextLight

```c
int Gdynlight_GetNextLight(void *lightPool, struct RangeNode *rangeNode);
```

Steps a walk over a list of lights.

Behavior:

- Returns the light that follows the given one.

Parameters:

- `lightPool`: Light pool, not read.
- `rangeNode`: Current light.

Returns: The next light as an integer address, or 0 at the end.

---

## Related

- Uses: [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
