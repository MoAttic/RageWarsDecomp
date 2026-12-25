<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Devices/spawnai.md) | [Up](../../../Home.md) | [Next](../Nav/actor.md)

# turretai

Source: `Source/Ai/Enemies/turretai.c`

## Data

### struct NavWork

```c
struct NavWork
```

No docblock yet.

## Functions

### alignment_from_rider

```c
static inline void alignment_from_rider(f32 *matrix, struct TurretSetupState *rider);
```

Builds the matrix that tilts straight up onto the rider's aim direction.

Behavior:

- Copies rider->aim, converts it with CVector3_GetDirectionRotation2 and writes the matrix.

Parameters:

- `matrix`: Receives the 4x4 matrix.
- `rider`: Rider whose aim direction is used.

### CVector3_GetDirectionRotation2

```c
CQuatern CVector3_GetDirectionRotation2(CVector3 *dir);
```

Builds the quaternion that rotates the world up vector onto a direction.

Behavior:

- Normalizes dir in place. Near straight up it returns identity, near straight down a half turn about x, otherwise a turn about up cross dir. The last two cases also write g_turretAimSine.

Parameters:

- `dir`: Target direction, modified.

Returns: The rotation quaternion.

### Turret_CalcOrientMtx

```c
void Turret_CalcOrientMtx(struct LevelActor *owner, struct TurretSetupState *rider);
```

Original bug: With no rotation node (m_RotNode -1) the quaternion takes its sine from owner->yaw and its cosine from rider->ai.startYaw.

Builds the turret's world matrix from its mounting direction, heading, scale and position.

Behavior:

- Composes a yaw quaternion with owner->orientation, scales it, clamps the length of owner->position to 20000 in place, translates, multiplies with the rider aim alignment and swaps the up and forward axes into owner->transform. The yaw is the rider heading; also writes g_turretAimSine.

Parameters:

- `owner`: Turret whose transform is written; its navigationTrack MUST be valid.
- `rider`: Rider giving aim direction and heading.

### Turret_Move

```c
void Turret_Move(struct LevelActor *owner, struct TurretSetupState *rider, s32 mode, Player *target);
```

Pointer hazard: Mode 2 divides by the segment radius without a zero check.

Slides the turret along its track segment, either shuttling end to end or following a target.

Behavior:

- The step limit is length over the length of (radius, rise). Mode 1 eases rider->change toward plus or minus the limit and reverses past 0 or 1. Mode 2 with a target and nonzero segment angle aims for the target's local z over radius (else 0), step clamped to the limit. The throttle is clamped to 0..1 and &rider->ai.desiredPosition is set to the interpolation from rider->ai.startPosition to the segment end. Other modes only reposition.

Parameters:

- `owner`: Turret whose track segment is read.
- `rider`: Rider state updated.
- `mode`: 0 hold, 1 shuttle, 2 follow.
- `target`: Player followed in mode 2, may be NULL.

### AI_DynTurretGetTargetInfo

```c
void AI_DynTurretGetTargetInfo(Player *player, struct TurretSetupState *rider, BarrelTargetInfo *result);
```

Pointer hazard: In team games the linked player pointer is dereferenced without a NULL check.

Picks the nearest visible enemy player within the turret segment's range.

Behavior:

- Walks g_transientPlayerList, skipping the turret's linked player, players with no health and, in team games, that player's teammates. A candidate needs a clear or self-hitting sweep between half heights. Stores the winner in ((Player *)rider->ai.sightTarget) and result->target with result->m_XZDistFrom, or NULL in both targets.

Parameters:

- `player`: The turret viewed as a player record; its definition holds the track.
- `rider`: Rider that receives the target.
- `result`: Receives target and distance; distance is not written without a target.

### navRotation

```c
static inline void navRotation(CQuatern *rotation, CVector3 *aim);
```

Calls the direction-to-quaternion routine with an explicit result pointer.

Behavior:

- Invokes CVector3_GetDirectionRotation2, which normalizes aim in place and fills rotation.

Parameters:

- `rotation`: Receives the quaternion.
- `aim`: Direction, modified.

### navProject

```c
static inline void navProject(f32 *matrix, CVector3 *local, CVector3 *out, CVector3 *to, CVector3 *from);
```

Expresses the offset between two points in the frame of a rotation matrix.

Behavior:

- Writes to - from into local, then local transformed by the matrix transpose into out.

Parameters:

- `matrix`: Rotation matrix.
- `local`: Receives the difference.
- `out`: Receives the transformed difference, may be the same vector as to.
- `to`: End point.
- `from`: Start point.

### Turret_TrackTarget

```c
s32 Turret_TrackTarget(NavActor *actor, struct TurretSetupState *riderState);
```

Pointer hazard: For other object ids the target distance is read without having been set here.

Runs one frame of turret aiming: chooses a target, turns and moves toward it and reports whether it may fire.

Behavior:

- Object 1035 uses Barrel_UpdateTrackGoals, 1036 AI_DynTurretGetTargetInfo. For a target within m_SightRadius it computes elevation and heading error in the mount's frame at half heights, clamps the turn when limit is under 2 pi and calls Turret_Move with the visible motion type; otherwise it turns back to rider->ai.startYaw and level with the other type. It starts looping sound 3135 while turning and stops it when settled, applies Barrel_ApplyClampedTurn and eases rider->speed (the elevation) toward the target value.

Parameters:

- `actor`: Turret actor.
- `riderState`: Turret rider state, updated.

Returns: 1 when the target is within range and half of m_FireAngle on either side, otherwise 0.

### Turret_BuildPlaneRot

```c
s32 Turret_BuildPlaneRot(s32 out, s32 actor, struct RotationObject *rotation);
```

Gives the quaternion that tilts straight up onto a turret actor's mounting direction.

Behavior:

- Reads the three floats at offset 0x130 as a direction and passes a copy to CVector3_GetDirectionRotation2, which writes the quaternion to out.

Parameters:

- `out`: Address of the result quaternion.
- `actor`: Unused.
- `rotation`: Object holding the direction.

Returns: out.

### Turret_Construct

```c
void Turret_Construct(struct LevelActor *owner, struct TurretSetupState *record);
```

Installs the turret's handlers and initial counters on a new actor.

Behavior:

- Sets the mode table to g_turretDispatchTable and the four handlers (advance, damage, orientation, special effects). For type 1036 it also sets aim to (0, k_turretInitialRange, 0), clears the timer, sets remainingCount to 200 and speed to k_turretInitialSpeeds.

Parameters:

- `owner`: Actor whose type is tested.
- `record`: Actor state viewed as setup fields.

### Turret_Setup

```c
void Turret_Setup(LevelActor *actor, struct TurretSetupState *turret);
```

Initializes a placed turret and requests its starting state.

Behavior:

- Sets speed to k_turretInitialSpeeds[1] for type 1036, else 0, and the move time from the definition. When the world state bit is set it requests state 64. Otherwise definition flag 0x1000 clears actor flags 0x2000 and 0x100, flag 0x800 clears 0x100 and requests state 0, and without it state 1 is requested. Zeroes the running action afterwards.

Parameters:

- `actor`: Turret actor with a valid definition.
- `turret`: Actor state viewed as setup fields.

### Turret_Advance

```c
void Turret_Advance(char *actor, struct TurretSetupState *state);
```

Runs the turret's per-frame state hook and retires a timed turret.

Behavior:

- Calls the mode hook when it and its function are set. For type 1036 it adds g_frameElapsedTime to timer and requests state 64 when timer exceeds k_turretStateTimeout or remainingCount is 0 or less.

Parameters:

- `actor`: Turret actor.
- `state`: Turret state with mode hook, count and timer.

### Turret_Anim_ACTIVATE

```c
int Turret_Anim_ACTIVATE(struct LevelActor *owner);
```

Selects the animation of the activation state.

Behavior:

- Reads the word the track record names locked.

Parameters:

- `owner`: Turret whose track record is read.

Returns: That word when nonzero, otherwise 12100.

### Turret_Code_ACTIVATE

```c
void Turret_Code_ACTIVATE(void *actor, struct WeaponEventSource *eventSource);
```

Leaves the activation state for the idle state once the event flag is raised.

Behavior:

- Requests state 62 when eventEnabled is nonzero.

Parameters:

- `actor`: Turret actor.
- `eventSource`: Actor state holding the flag.

### Turret_Code_IDLE

```c
void Turret_Code_IDLE(void *actor, void *state);
```

Watches for a target and starts firing.

Behavior:

- Runs Turret_TrackTarget and requests state 63 when it returns nonzero.

Parameters:

- `actor`: Turret actor.
- `state`: Turret rider state.

### Turret_Code_FIRE

```c
void Turret_Code_FIRE(void *actor, void *state);
```

Keeps tracking while firing and returns to idle when the shot is lost.

Behavior:

- Runs Turret_TrackTarget and requests state 62 when it returns 0.

Parameters:

- `actor`: Turret actor.
- `state`: Turret rider state.

### Turret_Setup_DEATH

```c
void Turret_Setup_DEATH(void *actor, void *state);
```

Performs the one-time effects of a turret's destruction.

Behavior:

- Spawns the definition's flagged effects, clears the state's event word, sets the world state bit, dispatches the actor's links, clears actor flag 0x10000 and, unless world mode is 4, sets 0x08000000.

Parameters:

- `actor`: Turret actor with a valid definition.
- `state`: Actor motion state.

### Turret_Code_DEATH

```c
void Turret_Code_DEATH(LevelActor *actor, ActorMotionState *state);
```

Removes a destroyed turret that was spawned as a scene effect once its pending action is raised.

Behavior:

- Calls Animpool_ReleaseSceneEffect when animationPlayed is nonzero and actor flag 0x80000 is set.

Parameters:

- `actor`: Turret actor.
- `state`: Actor motion state.

### Turret_LinkEffect_MakeVisible

```c
void Turret_LinkEffect_MakeVisible(LevelActor *actor, void *effectActor, s32 unusedEvent);
```

Shows the turret in response to a link event unless it is already recorded in the world state.

Behavior:

- Sets actor->weaponFlags bits 0x2100 when the world state bit is clear.

Parameters:

- `actor`: Turret actor.
- `effectActor`: Unused.
- `unusedEvent`: Unused.

### build_rotation

```c
static inline void build_rotation(struct RotationObject *object, f32 *matrix);
```

Builds the matrix that tilts straight up onto the object's mounting direction.

Behavior:

- Reads the three floats at offset 0x130 as a direction, converts them with CVector3_GetDirectionRotation2 and writes the matrix.

Parameters:

- `object`: Object holding the direction.
- `matrix`: Receives the 4x4 matrix.

### Turret_LinkEffect_Activate

```c
void Turret_LinkEffect_Activate(void *actor, WeaponFireState *state, s32 unusedArg);
```

Shows and wakes a variant 0 turret in response to a link event.

Behavior:

- When the world state bit is clear and state->ai.mode is 0, calls Turret_LinkEffect_MakeVisible and requests state 1.

Parameters:

- `actor`: Turret actor.
- `state`: Actor state holding the variant.
- `unusedArg`: Passed through, unused by the callee.

### Turret_BuildPlaneOrient

```c
void Turret_BuildPlaneOrient(void *ownerActor, struct RotationObject *object, f32 *out);
```

Gives the orientation matrix of a turret actor's mounting direction.

Behavior:

- Reads the three floats at offset 0x130 as a direction and writes the matrix that rotates up onto it.

Parameters:

- `ownerActor`: Unused.
- `object`: Object holding the direction.
- `out`: Receives the 4x4 matrix.

### Turret_MoveTargetIntoTurretSpace

```c
void Turret_MoveTargetIntoTurretSpace(void *ownerActor, struct RotationObject *object, CVector3 *pivot, CVector3 *point);
```

Re-expresses a point in the frame of a tilted turret, keeping the pivot fixed.

Behavior:

- Subtracts pivot, applies the transpose of the mounting rotation and adds pivot back.

Parameters:

- `ownerActor`: Unused.
- `object`: Object holding the mounting direction.
- `pivot`: Center of the rotation.
- `point`: Point transformed in place.

### Turret_SpecialEffects

```c
void Turret_SpecialEffects(void *actor, Shared_PoseContext *event);
```

Poses the turret's gun and rotation nodes while the model is built.

Behavior:

- For node m_GunNode applies the actor's pitch; for node m_RotNode applies targetHeading minus yaw with RollMatrix.

Parameters:

- `actor`: Matrix of the node being posed.
- `event`: Pose context with the node index and turret actor.

### Turret_DecreaseHealth

```c
void Turret_DecreaseHealth(void *actor, Dest *state, CDamageInfo *damage);
```

Applies damage to a turret and destroys it at zero health.

Behavior:

- Subtracts m_Hits from health, clamps at 0 and requests state 64 when the result is 0.

Parameters:

- `actor`: Turret actor.
- `state`: Actor state holding health.
- `damage`: Damage record.

### AI_DynTurretOpposingPlayer

```c
int AI_DynTurretOpposingPlayer(Player *self, int trackerState, Player *target);
```

Pointer hazard: In team games linked is dereferenced without a NULL check.

Decides whether a player is a legitimate turret target.

Behavior:

- Rejects the turret's linked player and inactive targets, and in team games targets on the linked player's team.

Parameters:

- `self`: Turret viewed as a player record, holding the linked player.
- `trackerState`: Unused.
- `target`: Candidate player.

Returns: 1 when the candidate may be attacked, otherwise 0.

### AI_DynTurretCanSeePlayer

```c
s32 AI_DynTurretCanSeePlayer(Player *player, struct TurretSetupState *rider, Player *other);
```

Tests whether the turret has a clear line to a player.

Behavior:

- Sweeps between the two positions raised by half of each actor's height, writing g_particleCollisionProbeResult.

Parameters:

- `player`: Viewing turret.
- `rider`: Read for its aim, which does not affect the result.
- `other`: Target player.

Returns: 1 when nothing or other is hit, otherwise 0.

---

## Related

- Uses: [turretai_layouts](../../../Include/Ai/Enemies/turretai_layouts.md), [actorresourceheader](../../../Include/Common/actorresourceheader.md), [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [output](../../../Include/Common/output.md), [rec](../../../Include/Common/rec.md), [world](../../../Include/Common/world.md), [types](../../../Include/types.md), [instcol](../../Engine/Unicol/instcol.md)
- Used By: none
- Related Blobs: none
