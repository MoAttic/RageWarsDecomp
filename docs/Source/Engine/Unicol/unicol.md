<!-- cakeunbake:generated, do not edit by hand -->

[Prev](polycol.md) | [Up](../../../Home.md) | [Next](../Virtual/vhandler.md)

# unicol

Source: `Source/Engine/Unicol/unicol.c`

## Data

None.

## Functions

### Unicol_MoveActorWithCollision

```c
s32 Unicol_MoveActorWithCollision(UnicolActor *actor, CVector3 position, u32 *motionSettings);
```

Moves an actor toward a position with full collision response.

Behavior:

- Applies gravity and drag, then traces and responds up to 1, 3 or 4 times as the settings and actor type select. Flag 0x40000 adds a floor probe that snaps to ground and attaches platform actors, a rear wall probe may slide and turn the actor, and flag 0x80000 resolves the floor polygon and its flags. Writes the actor's position, room, velocity, flags, ground and attachment, and the sweep counters.

Parameters:

- `actor`: Actor to move.
- `position`: Destination.
- `motionSettings`: Pointer to the settings word; the floor probe may clear its bit 8.

Returns: The number of collision responses; 0 when there were none or the actor did not move.

Note: The addresses of four global settings words are tested so that sweeps using them keep the actor's attachment and motion flags.

### CCollision_SweepPoint

```c
s32 CCollision_SweepPoint(char *actorStorage, CVector3 startPosition, CVector3 desired, s32 motionSettings);
```

Sweeps a point of zero extent from one position toward another.

Behavior:

- Returns at once when the positions are equal. Otherwise counts the sweep in g_collisionSweepCount and its peak, runs one trace and, on a hit, stores the contact and applies one motion response in a local work area.

Parameters:

- `actorStorage`: Actor making the sweep, or NULL.
- `startPosition`: Start.
- `desired`: Destination.
- `motionSettings`: Address of the motion settings record.

Returns: 1 when the trace hit something, otherwise 0.

### CCollision_SweepUniformExtent

```c
s32 CCollision_SweepUniformExtent(char *actorStorage, CVector3 startPosition, CVector3 endPosition, CCollisionInfo2_t *sweepSurfaceSettings, f32 sweepExtent);
```

Sweeps a body of one uniform extent between two positions.

Behavior:

- Sets the extent and returns at once when the positions are equal. Otherwise counts the sweep in g_collisionSweepCount and its peak, then runs one trace and, on a hit, stores the contact and applies one motion response.

Parameters:

- `actorStorage`: Actor making the sweep, or NULL.
- `startPosition`: Start.
- `endPosition`: End.
- `sweepSurfaceSettings`: Motion settings record.
- `sweepExtent`: Extent applied to every axis of the sweep, in world units.

Returns: 1 when the trace hit something, otherwise 0.

### Unicol_SweepActorMotion

```c
s32 Unicol_SweepActorMotion(char *actorStorage, CVector3 startPosition, CVector3 endPosition, CCollisionInfo2_t *motionSettings, CVector3 motionExtents, f32 baseOffset);
```

Sweeps an actor's body between two positions without moving the actor.

Behavior:

- Sets the sweep range from the extents and base offset and returns at once when the positions are equal. Otherwise counts the sweep in g_collisionSweepCount and its peak, then runs one trace and, on a hit, stores the contact and applies one motion response.

Parameters:

- `actorStorage`: Actor making the sweep, or NULL.
- `startPosition`: Start.
- `endPosition`: End.
- `motionSettings`: Motion settings record.
- `motionExtents`: The x, y and z range values passed to CCollision_SetSweepRange (reach, radius and height at the callers).
- `baseOffset`: Offset of the body base.

Returns: 1 when the trace hit something, otherwise 0.

### CCollision_SweepWithWorkBuffer

```c
s32 CCollision_SweepWithWorkBuffer(char *actorStorage, char *motionWork, CVector3 first, CVector3 second, s32 motionSurface);
```

Sweeps in a caller-supplied work area that keeps the result.

Behavior:

- Clears the result flags and returns 0 when the positions are equal. Otherwise counts the sweep in g_collisionSweepCount and its peak, then runs one trace and, on a hit, stores the contact and applies one motion response in motionWork.

Parameters:

- `actorStorage`: Actor making the sweep, or NULL.
- `motionWork`: Work area; the caller MUST set its sweep range beforehand.
- `first`: Start.
- `second`: End.
- `motionSurface`: Address of the motion settings record.

Returns: 1 when the trace hit something, otherwise 0.

---

## Related

- Uses: [collision_sweep_views](../../../Include/Camera/collision_sweep_views.md), [insthdr](../Instance/insthdr.md), [instcol](instcol.md), [gregion](../gregion.md)
- Used By: none
- Related Blobs: none
