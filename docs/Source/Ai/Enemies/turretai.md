<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Devices/spawnai.md) | [Up](../../../Home.md) | [Next](../Nav/actor.md)

# turretai

Source: `Source/Ai/Enemies/turretai.c`

## Data

### struct NavRider

```c
struct NavRider
```

No docblock yet.

### struct NavResult

```c
struct NavResult
```

No docblock yet.

### struct NavWork

```c
struct NavWork
```

No docblock yet.

## Functions

### alignment_from_rider

```c
static inline void alignment_from_rider(f32 *matrix, TurretRiderTargetView *rider);
```

No docblock yet.

### CVector3_GetDirectionRotation2

```c
CQuatern CVector3_GetDirectionRotation2(CVector3 *dir);
```

No docblock yet.

### Turret_CalcOrientMtx

```c
void Turret_CalcOrientMtx(struct Owner *owner, TurretRiderTargetView *rider);
```

No docblock yet.

### Turret_Move

```c
void Turret_Move(struct Owner *owner, Rider *rider, s32 mode, SharedPlayer *target);
```

No docblock yet.

### AI_DynTurretGetTargetInfo

```c
void AI_DynTurretGetTargetInfo(SharedPlayer *player, TurretRiderTargetView *rider, Result *result);
```

No docblock yet.

### navRotation

```c
static inline void navRotation(CQuatern *rotation, CVector3 *aim);
```

No docblock yet.

### navProject

```c
static inline void navProject(f32 *matrix, CVector3 *local, CVector3 *out, CVector3 *to, CVector3 *from);
```

No docblock yet.

### Turret_TrackTarget

```c
s32 Turret_TrackTarget(NavActor *actor, NavRider *riderState);
```

No docblock yet.

### Turret_BuildPlaneRot

```c
s32 Turret_BuildPlaneRot(s32 out, s32 actor, struct RotationObject *rotation);
```

No docblock yet.

### Turret_Construct

```c
void Turret_Construct(struct LevelActor *owner, struct TurretSetupState *record);
```

No docblock yet.

### Turret_Setup

```c
void Turret_Setup(LevelActor *actor, struct TurretSetupState *turret);
```

No docblock yet.

### Turret_Advance

```c
void Turret_Advance(char *actor, Obj *state);
```

No docblock yet.

### Turret_Anim_ACTIVATE

```c
int Turret_Anim_ACTIVATE(struct Owner *owner);
```

Return the nested record's field, or a fallback constant when zero.

### Turret_Code_ACTIVATE

```c
void Turret_Code_ACTIVATE(void *actor, struct WeaponEventSource *eventSource);
```

No docblock yet.

### Turret_Code_IDLE

```c
void Turret_Code_IDLE(void *actor, void *state);
```

No docblock yet.

### Turret_Code_FIRE

```c
void Turret_Code_FIRE(void *actor, void *state);
```

No docblock yet.

### Turret_Setup_DEATH

```c
void Turret_Setup_DEATH(void *actor, void *state);
```

No docblock yet.

### Turret_Code_DEATH

```c
void Turret_Code_DEATH(LevelActor *actor, ActorMotionState *state);
```

No docblock yet.

### Turret_LinkEffect_MakeVisible

```c
void Turret_LinkEffect_MakeVisible(Shared_Actor *actor, void *effectActor, s32 unusedEvent);
```

No docblock yet.

### build_rotation

```c
static inline void build_rotation(struct RotationObject *object, f32 *matrix);
```

No docblock yet.

### Turret_LinkEffect_Activate

```c
void Turret_LinkEffect_Activate(void *actor, WeaponFireState *state, s32 unusedArg);
```

No docblock yet.

### Turret_BuildPlaneOrient

```c
void Turret_BuildPlaneOrient(void *ownerActor, struct RotationObject *object, f32 *out);
```

No docblock yet.

### Turret_MoveTargetIntoTurretSpace

```c
void Turret_MoveTargetIntoTurretSpace(void *ownerActor, struct RotationObject *object, CVector3 *pivot, CVector3 *point);
```

No docblock yet.

### Turret_SpecialEffects

```c
void Turret_SpecialEffects(void *actor, ActorEffectEventView *event);
```

No docblock yet.

### Turret_DecreaseHealth

```c
void Turret_DecreaseHealth(void *actor, Dest *state, CDamageInfo *damage);
```

No docblock yet.

### AI_DynTurretOpposingPlayer

```c
int AI_DynTurretOpposingPlayer(TurretPlayerRelation *self, int trackerState, TurretPlayerRelation *target);
```

No docblock yet.

### AI_DynTurretCanSeePlayer

```c
s32 AI_DynTurretCanSeePlayer(Player *player, TurretTargetVisibilityView *rider, Player *other);
```

No docblock yet.

---

## Related

- Uses: [breakable_hits](../../../Include/Common/breakable_hits.md), [output](../../../Include/Common/output.md), [instcol](../../Engine/Unicol/instcol.md)
- Used By: none
- Related Blobs: none
