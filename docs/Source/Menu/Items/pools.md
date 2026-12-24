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

Resets a gameplay camera to its starting state.

Behavior:

- Sets identity view matrices, zeroes orientation, shake and effect values and restores the default viewport, so the camera starts neutral.

Parameters:

- `camera`: camera to reset.

### resetShakeAxis_pools

```c
static inline void resetShakeAxis_pools(CShakeAxis *axis);
```

Stops one axis of a camera shake.

Parameters:

- `axis`: Axis to clear.

### resetShake_pools

```c
static inline void resetShake_pools(CShake *entry, f32 value);
```

Resets a camera shake: its position and all three axes are cleared and its radius is stored.

Parameters:

- `entry`: Shake to reset.
- `value`: Radius of the shake.

### Pools_ResetActorPools

```c
void Pools_ResetActorPools(ScreenMessageOwner *owner, s32 actorCount);
```

Rebuilds the camera and message pools of a screen message owner.

Behavior:

- Frees any earlier camera and message storage, then allocates and clears fresh storage for the cameras and 16 messages and puts every one on its active list.

Parameters:

- `owner`: owner to rebuild.
- `actorCount`: number of cameras wanted, capped at 4.

### Pools_ResetPlayers

```c
void Pools_ResetPlayers(ScreenMessageOwner *actor);
```

Clears a screen message owner and sets up its embedded camera.

Behavior:

- Zeroes the whole owner, leaves its lists empty, and then initializes and updates its own camera.

Parameters:

- `actor`: owner to reset.

### Pools_InitGroupPools

```c
void Pools_InitGroupPools(Triple *group);
```

Prepares the scene effect pool of every camera in a group.

Behavior:

- Resets the entry pool of each camera in the group and the pool of the group's own camera.

Parameters:

- `group`: camera group.

### Pools_RecycleModel

```c
void *Pools_RecycleModel(struct Draw *owner);
```

Moves the owner's current model to its recycled list.

Behavior:

- Resets the model, then takes it off the model list and appends it to the recycled list. An owner with no model is left unchanged.

Parameters:

- `owner`: draw owner.

Returns: the model, or null when the owner has none.

### Pools_TransferPoolEntry

```c
void Pools_TransferPoolEntry(char *object, void *value);
```

Brings a recycled pool entry back into use.

Behavior:

- Removes the entry from the recycled list and places it at the front of the model list.

Parameters:

- `object`: draw owner.
- `value`: entry to move.

---

## Related

- Uses: [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
