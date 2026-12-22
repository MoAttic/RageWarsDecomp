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

No docblock yet.

### CCollision_SweepPoint

```c
s32 CCollision_SweepPoint(char *actorStorage, CVector3 startPosition, CVector3 desired, s32 motionSettings);
```

No docblock yet.

### CCollision_SweepUniformExtent

```c
s32 CCollision_SweepUniformExtent(char *actorStorage, CVector3 startPosition, CVector3 endPosition, CCollisionInfo2_t *sweepSurfaceSettings, f32 sweepExtent);
```

No docblock yet.

### Unicol_SweepActorMotion

```c
s32 Unicol_SweepActorMotion(char *actorStorage, CVector3 startPosition, CVector3 endPosition, CCollisionInfo2_t *motionSettings, CVector3 motionExtents, f32 baseOffset);
```

No docblock yet.

### CCollision_SweepWithWorkBuffer

```c
s32 CCollision_SweepWithWorkBuffer(char *actorStorage, char *motionWork, CVector3 first, CVector3 second, s32 motionSurface);
```

No docblock yet.

---

## Related

- Uses: [collision_sweep_views](../../../Include/Camera/collision_sweep_views.md), [player_sequence_state](../../../Include/Common/player_sequence_state.md), [instcol](instcol.md), [plane](plane.md), [gregion](../gregion.md)
- Used By: none
- Related Blobs: none
