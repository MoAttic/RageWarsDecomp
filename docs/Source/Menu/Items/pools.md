<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pool.md) | [Up](../../../Home.md) | [Next](return.md)

# pools

Source: `Source/Menu/Items/pools.c`

## Data

None.

## Functions

### Pools_InitializeGameplayCamera

```c
void Pools_InitializeGameplayCamera(GameplayCamera *camera);
```

Resets a gameplay camera to its neutral starting state.

Behavior:

- Resets lens flare, fade, matrices, orientation, shake, clear color, fog, field of view, mode 0, both viewports, message list, object list and scene effect pool. Also sets the global g_cameraFramingTransitionTimer to 0. View size comes from the HUD reference viewport globals.

Parameters:

- `camera`: Camera to reset. MUST be valid.

Note: Both the horizontal and vertical viewport scale and translation are computed from the reference width; the height is not used for them.

### resetShakeAxis_pools

```c
static inline void resetShakeAxis_pools(CShakeAxis *axis);
```

Stops the motion of one camera shake axis.

Behavior:

- Zeroes value, m_LastShake, m_Amp and m_Angle.

Parameters:

- `axis`: Axis to clear. MUST be valid.

### resetShake_pools

```c
static inline void resetShake_pools(CShake *entry, f32 value);
```

Returns a camera shake to rest at the origin with a given radius.

Behavior:

- Zeroes the position and all three axes and stores the radius.

Parameters:

- `entry`: Shake to reset. MUST be valid.
- `value`: Radius stored in m_Radius.

### Pools_ResetActorPools

```c
void Pools_ResetActorPools(ScreenMessageOwner *owner, s32 actorCount);
```

Pointer hazard: Allocation results are not checked for null. A negative actorCount is not rejected.

Rebuilds the cameras, shakes and message entries of a screen message owner for a new view count.

Behavior:

- Resets the embedded camera and lists, puts 8 shakes on the free list, releases old camera and message storage, then allocates zeroed cameras (if any) and 16 message entries of 64 bytes and links them. Sets the audio listener to the first camera, or the embedded one when there are none; state is 0 with cameras and 1 without.

Parameters:

- `owner`: Owner to rebuild; its allocation fields MUST be valid or zero.
- `actorCount`: Number of cameras, 0 or more; values above 4 are reduced to 4.

### Pools_ResetPlayers

```c
void Pools_ResetPlayers(ScreenMessageOwner *actor);
```

Clears a screen message owner and sets up its embedded camera, leaving it with no cameras or message storage.

Behavior:

- Zeroes the owner, initializes its active, view and message lists, sets state 1 and layout timer 2, then initializes and updates the embedded camera.

Parameters:

- `actor`: Owner to clear. MUST be valid and 4616 bytes long.

Note: Earlier camera and message allocations are not released; the pointers to them are overwritten with 0.

### Pools_InitGroupPools

```c
void Pools_InitGroupPools(Triple *group);
```

Resets the scene effect pool of every camera of a screen message owner.

Behavior:

- Calls Pool_InitEntryPool on the pool of each of the count cameras and then on the pool of the embedded camera.

Parameters:

- `group`: Start of a ScreenMessageOwner viewed as three words: allocation, camera array and camera count. MUST be valid.

### Pools_RecycleModel

```c
void *Pools_RecycleModel(struct Draw *owner);
```

Takes a free camera from the owner: resets it and moves it from the free list to the in-use list.

Behavior:

- Calls Pools_InitializeGameplayCamera on the first free camera, removes it from the free list and appends it to the in-use list. Does nothing when the list is empty.

Parameters:

- `owner`: Owner header; model is the head of the free camera list (offset 0x0C) and recycled the in-use list. MUST be valid.

Returns: The camera taken, or null when the free list is empty.

### Pools_TransferPoolEntry

```c
void Pools_TransferPoolEntry(char *object, void *value);
```

Returns a camera from the in-use list of an owner to its free list.

Behavior:

- Removes value from the recycled (in-use) list and prepends it to the model (free) list.

Parameters:

- `object`: Owner header viewed as Draw. MUST be valid.
- `value`: Camera to return. MUST currently be on the list at recycled.

---

## Related

- Uses: [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
