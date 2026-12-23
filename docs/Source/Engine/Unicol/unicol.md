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

Moves an actor toward a position with full collision handling.

Behavior:

- Sets the sweep range from the actor's reach, radius, height and base offset and applies gravity and drag. When the destination differs from the position it traces and responds up to one, three or four times by the settings, counting the collisions. With settings flag 0x40000 it then probes the floor below, snaps the actor to the ground and attaches it to the platform actor it stands on. It also probes behind the actor to slide along a wall, and with flag 0x80000 it resolves the floor polygon and updates the ceiling flags. The actor's position, surface and flags are written back.

Parameters:

- `actor`: Actor to move.
- `position`: Destination.
- `motionSettings`: Motion settings word.

Returns: The number of collisions, or 0 when the actor did not move.

### CCollision_SweepPoint

```c
s32 CCollision_SweepPoint(char *actorStorage, CVector3 startPosition, CVector3 desired, s32 motionSettings);
```

Sweeps a point from one position toward another.

Behavior:

- Sets a zero sweep extent, clears the result flags and repeats trace and response steps until the move finishes or the iteration limit is reached.

Parameters:

- `actorStorage`: Actor.
- `startPosition`: Start.
- `desired`: Destination.
- `motionSettings`: Motion settings.

Returns: Nonzero when the sweep ended in a collision.

### CCollision_SweepUniformExtent

```c
s32 CCollision_SweepUniformExtent(char *actorStorage, CVector3 startPosition, CVector3 endPosition, CCollisionInfo2_t *sweepSurfaceSettings, f32 sweepExtent);
```

Sweeps a body with a uniform extent between two positions.

Behavior:

- Sets the sweep extent to the given value, clears the result flags and repeats trace and response steps until the move finishes or the iteration limit is reached.

Parameters:

- `actorStorage`: Actor.
- `startPosition`: Start.
- `endPosition`: End.
- `sweepSurfaceSettings`: Surface settings.
- `sweepExtent`: Extent of the sweep.

Returns: Nonzero when the sweep ended in a collision.

### Unicol_SweepActorMotion

```c
s32 Unicol_SweepActorMotion(char *actorStorage, CVector3 startPosition, CVector3 endPosition, CCollisionInfo2_t *motionSettings, CVector3 motionExtents, f32 baseOffset);
```

Sweeps an actor's body between two positions.

Behavior:

- Sets the sweep range from the motion extents and the base offset, clears the result flags and repeats trace and response steps until the move finishes or the iteration limit is reached.

Parameters:

- `actorStorage`: Actor.
- `startPosition`: Start.
- `endPosition`: End.
- `motionSettings`: Surface settings.
- `motionExtents`: Extents of the body.
- `baseOffset`: Offset of the body base.

Returns: Nonzero when the sweep ended in a collision.

### CCollision_SweepWithWorkBuffer

```c
s32 CCollision_SweepWithWorkBuffer(char *actorStorage, char *motionWork, CVector3 first, CVector3 second, s32 motionSurface);
```

Sweeps with a caller supplied work buffer.

Behavior:

- Clears the result flags and returns 0 when the positions are equal. Otherwise it counts the sweep and repeats trace and response steps in the buffer until the move finishes or the iteration limit is reached.

Parameters:

- `actorStorage`: Actor.
- `motionWork`: Work buffer.
- `first`: Start.
- `second`: End.
- `motionSurface`: Surface settings.

Returns: Nonzero when the sweep ended in a collision.

---

## Related

- Uses: [collision_sweep_views](../../../Include/Camera/collision_sweep_views.md), [player_sequence_state](../../../Include/Common/player_sequence_state.md), [instcol](instcol.md), [plane](plane.md), [gregion](../gregion.md)
- Used By: none
- Related Blobs: none
