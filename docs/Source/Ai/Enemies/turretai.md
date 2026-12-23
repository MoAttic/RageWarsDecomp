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
static inline void alignment_from_rider(f32 *matrix, TurretRiderTargetView *rider);
```

Builds an alignment matrix from the rider's aim direction.

Parameters:

- `matrix`: Matrix that receives the alignment.
- `rider`: Rider whose aim direction is used.

### CVector3_GetDirectionRotation2

```c
CQuatern CVector3_GetDirectionRotation2(CVector3 *dir);
```

Builds the quaternion that turns the up direction to a normalized aim direction, with identity and half turn cases at the vertical limits.

Behavior:

- The caller gets the rotation that turns straight up into the given direction, even when that direction is straight up or down.

Parameters:

- `dir`: Aim direction, normalized in place.

Returns: The rotation quaternion.

### Turret_CalcOrientMtx

```c
void Turret_CalcOrientMtx(struct Owner *owner, TurretRiderTargetView *rider);
```

Builds the turret's orientation matrix from the rider's alignment and the heading rotation, scaled and moved to the turret position.

Behavior:

- The turret faces the way its rider aims, placed at the turret's position.

Parameters:

- `owner`: Turret owner whose transform is written.
- `rider`: Rider with the aim direction and heading.

### Turret_Move

```c
void Turret_Move(struct Owner *owner, Rider *rider, s32 mode, Player *target);
```

Moves a rider along its path segment, rocking the throttle between 0 and 1 or steering it toward the target's projected position, and places the rider at the matching point.

Behavior:

- A turret rider slides along its path, rocking back and forth or chasing the target's position.

Parameters:

- `owner`: Turret owner whose track segment is read.
- `rider`: Rider with the throttle, change, direction and base.
- `mode`: Motion type, 1 rocks the throttle and 2 follows the target.
- `target`: Target player for mode 2, may be null.

### AI_DynTurretGetTargetInfo

```c
void AI_DynTurretGetTargetInfo(Player *player, TurretRiderTargetView *rider, Result *result);
```

Picks the nearest enemy player in the segment's range with a clear line, and records it with its distance in the rider and result, or clears both.

Behavior:

- A turret picks the nearest enemy player it can see within range and records where that player is.

Parameters:

- `player`: Turret player whose segment and position are used.
- `rider`: Rider that receives the target.
- `result`: Result that receives the target and distance.

### navRotation

```c
static inline void navRotation(CQuatern *rotation, CVector3 *aim);
```

Computes the aim rotation quaternion into the caller supplied result.

Parameters:

- `rotation`: Quaternion that receives the rotation.
- `aim`: Aim direction.

### navProject

```c
static inline void navProject(f32 *matrix, CVector3 *local, CVector3 *out, CVector3 *to, CVector3 *from);
```

Subtracts two points and transforms the difference through the transpose of a matrix.

Parameters:

- `matrix`: Matrix to transform with.
- `local`: Receives the difference of the points.
- `out`: Receives the transformed direction.
- `to`: End point.
- `from`: Start point.

### Turret_TrackTarget

```c
s32 Turret_TrackTarget(NavActor *actor, NavRider *riderState);
```

Tracks the target for a turret: finds a target, computes the aim error and fire cone, moves the rider, turns toward the target and sets the looping sound.

Behavior:

- A turret finds a target, turns toward it and moves its rider, and fires once the target is inside the fire cone.

Parameters:

- `actor`: Turret actor with its player, owner and track.
- `riderState`: Rider state with the target, aim and speed.

Returns: 1 when the target is inside the fire cone, otherwise 0.

### Turret_BuildPlaneRot

```c
s32 Turret_BuildPlaneRot(s32 out, s32 actor, struct RotationObject *rotation);
```

Builds the rotation quaternion for the angles of a rotation object into the output.

Behavior:

- The caller gets the rotation described by a rotation object's angles.

Parameters:

- `out`: Output that receives the rotation.
- `actor`: Actor, unused.
- `rotation`: Rotation object with the three angles.

Returns: The output pointer.

### Turret_Construct

```c
void Turret_Construct(struct LevelActor *owner, struct TurretSetupState *record);
```

Installs the turret's dispatch table and routine pointers and, for type 1036, clears its counters and sets its rate, range and speed.

Behavior:

- A new turret gets its state handlers, and one turret type starts with fresh counters and fire rate.

Parameters:

- `owner`: Level actor whose type is tested.
- `record`: Setup state that receives the tables and values.

### Turret_Setup

```c
void Turret_Setup(LevelActor *actor, struct TurretSetupState *turret);
```

Sets the turret's speed and threshold from its definition and requests its starting state from its world state bit and flags.

Behavior:

- A turret takes its speed and threshold from its definition and starts in the state its world flags call for.

Parameters:

- `actor`: Level actor whose definition is read.
- `turret`: Setup state to initialize.

### Turret_Advance

```c
void Turret_Advance(char *actor, Obj *state);
```

Runs the state's update hook and, for type 1036, advances its timer and requests state 64 on timeout or when empty.

Behavior:

- A turret runs its current state each frame, and one turret type ends when its timer runs out or it is empty.

Parameters:

- `actor`: Turret actor.
- `state`: State with the hook, timer and count.

### Turret_Anim_ACTIVATE

```c
int Turret_Anim_ACTIVATE(struct Owner *owner);
```

Returns the owner's activation animation, or 12100 when it is zero.

Behavior:

- The turret plays its own activation animation, or a stock one when it has none.

Parameters:

- `owner`: Owner whose track record is read.

Returns: The animation id.

### Turret_Code_ACTIVATE

```c
void Turret_Code_ACTIVATE(void *actor, struct WeaponEventSource *eventSource);
```

Requests state 62 when the event source is enabled.

Behavior:

- An enabled event source moves the turret on from its activation.

Parameters:

- `actor`: Actor to change.
- `eventSource`: Weapon event source whose enabled flag is read.

### Turret_Code_IDLE

```c
void Turret_Code_IDLE(void *actor, void *state);
```

Tracks the target and requests state 63 when it is inside the fire cone.

Behavior:

- An idle turret watches for targets and starts firing once one is inside its fire cone.

Parameters:

- `actor`: Turret actor.
- `state`: Rider state.

### Turret_Code_FIRE

```c
void Turret_Code_FIRE(void *actor, void *state);
```

Tracks the target and requests state 62 when it leaves the fire cone.

Behavior:

- A firing turret keeps following its target and stops firing once the target leaves the fire cone.

Parameters:

- `actor`: Turret actor.
- `state`: Rider state.

### Turret_Setup_DEATH

```c
void Turret_Setup_DEATH(void *actor, void *state);
```

Spawns the death effects, sets the world state bit, dispatches the links and updates the actor flags.

Behavior:

- A destroyed turret shows its death effects and tells its linked actors, and it counts as dead in the world.

Parameters:

- `actor`: Turret actor.
- `state`: Motion state, its event is cleared.

### Turret_Code_DEATH

```c
void Turret_Code_DEATH(LevelActor *actor, ActorMotionState *state);
```

Releases the actor's scene effect when its action is pending and flag 0x80000 is set.

Behavior:

- A dead turret lets go of its scene effect once the effect is waiting to be released.

Parameters:

- `actor`: Level actor to test.
- `state`: Motion state with the pending action.

### Turret_LinkEffect_MakeVisible

```c
void Turret_LinkEffect_MakeVisible(Shared_Actor *actor, void *effectActor, s32 unusedEvent);
```

Sets the visibility flags 0x2100 on the turret when its world state bit is clear.

Behavior:

- A hidden turret appears when a link effect reaches it.

Parameters:

- `actor`: Turret actor.
- `effectActor`: Effect actor, unused.
- `unusedEvent`: Event, unused.

### build_rotation

```c
static inline void build_rotation(struct RotationObject *object, f32 *matrix);
```

Builds a rotation matrix from the angles of a rotation object.

Parameters:

- `object`: Rotation object with the three angles.
- `matrix`: Matrix that receives the rotation.

### Turret_LinkEffect_Activate

```c
void Turret_LinkEffect_Activate(void *actor, WeaponFireState *state, s32 unusedArg);
```

Makes the turret visible and requests state 1 when its world state bit is clear and the variant is 0.

Behavior:

- A hidden turret of the first variant appears and wakes up when a link effect reaches it.

Parameters:

- `actor`: Turret actor.
- `state`: Fire state with the variant.
- `unusedArg`: Argument, unused.

### Turret_BuildPlaneOrient

```c
void Turret_BuildPlaneOrient(void *ownerActor, struct RotationObject *object, f32 *out);
```

Builds the orientation matrix from the angles of a rotation object.

Behavior:

- The caller gets the orientation matrix described by a rotation object's angles.

Parameters:

- `ownerActor`: Owner actor, unused.
- `object`: Rotation object with the three angles.
- `out`: Matrix that receives the orientation.

### Turret_MoveTargetIntoTurretSpace

```c
void Turret_MoveTargetIntoTurretSpace(void *ownerActor, struct RotationObject *object, CVector3 *pivot, CVector3 *point);
```

Rotates a point about a pivot into the turret's space using the object's rotation.

Behavior:

- A world point is turned about a pivot into the turret's own frame of reference.

Parameters:

- `ownerActor`: Owner actor, unused.
- `object`: Rotation object with the three angles.
- `pivot`: Pivot point.
- `point`: Point that is transformed in place.

### Turret_SpecialEffects

```c
void Turret_SpecialEffects(void *actor, Shared_PoseContext *event);
```

Applies the pitch to the gun node and the heading difference to the rotation node of the turret.

Behavior:

- The turret's gun nods up and down and its base turns to follow the aim.

Parameters:

- `actor`: Matrix of the node being drawn.
- `event`: Effect event with the node index and owner.

### Turret_DecreaseHealth

```c
void Turret_DecreaseHealth(void *actor, Dest *state, CDamageInfo *damage);
```

Lowers the turret's health by the hits and requests state 64 at zero.

Behavior:

- Each hit lowers the turret's health, and a turret at zero is destroyed.

Parameters:

- `actor`: Turret actor.
- `state`: State with the health.
- `damage`: Damage info with the hit count.

### AI_DynTurretOpposingPlayer

```c
int AI_DynTurretOpposingPlayer(TurretPlayerRelation *self, int trackerState, TurretPlayerRelation *target);
```

Reports whether the target is an active player that the turret's linked player may attack, on another team in team play.

Behavior:

- A nonzero result means the target is an active player that the turret's side may attack.

Parameters:

- `self`: Turret player relation with the linked player.
- `trackerState`: Tracker state, unused.
- `target`: Target player relation.

Returns: 1 when the target may be attacked, otherwise 0.

### AI_DynTurretCanSeePlayer

```c
s32 AI_DynTurretCanSeePlayer(Player *player, NavRider *rider, Player *other);
```

Tests whether a player can see another by casting a ray between their raised positions.

Behavior:

- A nonzero result means nothing blocks the line from one player's eyes to another's.

Parameters:

- `player`: Viewing player.
- `rider`: Rider view with the aim.
- `other`: Target player.

Returns: 1 when nothing or the target blocks the ray, otherwise 0.

---

## Related

- Uses: [turretai_layouts](../../../Include/Ai/Enemies/turretai_layouts.md), [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [output](../../../Include/Common/output.md), [world](../../../Include/Common/world.md), [types](../../../Include/types.md), [instcol](../../Engine/Unicol/instcol.md)
- Used By: none
- Related Blobs: none
