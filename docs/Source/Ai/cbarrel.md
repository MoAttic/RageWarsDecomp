<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Achieve/results.md) | [Up](../../Home.md) | [Next](cteamselect.md)

# cbarrel

Source: `Include/Ai/cbarrel.h`, `Source/Ai/cbarrel.c`

## Data

### struct Tracker

```c
struct Tracker
```

The tracker of an actor that aims at targets.

Behavior:

- An actor's tracker holds its mode, whether targeting is off and the actor it belongs to.

### struct BarrelTargetInfo

```c
struct BarrelTargetInfo
```

What a tracker knows about its target.

Behavior:

- A tracker records the kind, the target, the angle and the distances to what it aims at here.

### struct CAIMovementInfo

```c
struct CAIMovementInfo
```

No docblock yet.

### struct BarrelWordPair

```c
struct BarrelWordPair
```

No docblock yet.

### struct Location

```c
struct Location
```

No docblock yet.

### struct BarrelSequenceCursor

```c
struct BarrelSequenceCursor
```

No docblock yet.

### struct CTeamSelectTeam_t

```c
struct CTeamSelectTeam_t (typedef CTeamSelectTeam)
```

No docblock yet.

### struct DamagePacketWords

```c
struct DamagePacketWords
```

No docblock yet.

## Functions

### Cbarrel_IsTargetInViewCone

```c
s32 Cbarrel_IsTargetInViewCone(LevelActor *viewer, LevelActor *target, f32 range, f32 across, f32 up);
```

Tests whether the target is within range and inside the horizontal and vertical view cone angles of the viewer.

Behavior:

- A nonzero result means the viewer can aim at the target, which is near enough and inside both view angles.

Parameters:

- `viewer`: Viewing actor whose aim direction is used.
- `target`: Target actor.
- `range`: Maximum distance.
- `across`: Total horizontal cone angle.
- `up`: Total vertical cone angle.

Returns: 1 when the target is inside the cone, otherwise 0.

### Cbarrel_UpdateTrackerAim

```c
s32 Cbarrel_UpdateTrackerAim(LevelActor *actor, Plan *tracker, LevelActor *candidate);
```

Chooses the aim point for a candidate target by its kind, probes the ground there and stores the aim height and yaw in the tracker.

Behavior:

- The tracker aims at the right height and heading for the candidate, found by probing the ground at its position.

Parameters:

- `actor`: Actor that aims.
- `tracker`: Tracker that receives the aim height and yaw.
- `candidate`: Candidate target, may be null.

Returns: 1 when an aim was set, otherwise 0.

### Cbarrel_SelectCombatTarget

```c
LevelActor *Cbarrel_SelectCombatTarget(LevelActor *actor, Tracker *tracker, s32 lineOfSight, s32 combat);
```

Picks the best target for an actor: the locked target, otherwise the nearest candidate that passes the territory, aim and line of sight tests.

Behavior:

- An actor sticks with its locked target, and otherwise picks the closest one that passes territory, aim and sight checks.

Parameters:

- `actor`: Actor that selects a target.
- `tracker`: Tracker with the locked target and home position.
- `lineOfSight`: Nonzero to require a clear line to the target.
- `combat`: Nonzero to apply the combat tests and set the home position when none qualifies.

Returns: The chosen target, or null when none qualifies.

### Weapons_PlaceGoalBeside

```c
static inline void Weapons_PlaceGoalBeside(LevelActor *actor, LevelActor *target, LevelActor *anchor, CVector3 *outPos, s32 *outRoom);
```

Places the goal beside a kind 7 target, pushed away from the anchor by both actor radii and a clearance.

Parameters:

- `actor`: Actor that approaches.
- `target`: Target the goal is placed beside.
- `anchor`: Anchor the goal is pushed away from, may be null.
- `outPos`: Receives the goal position.
- `outRoom`: Receives the goal model flags.

### Cbarrel_ResolveTrackGoal

```c
void Cbarrel_ResolveTrackGoal(LevelActor *actor, Tracker *tracker, s32 boost, BarrelTargetInfo *out);
```

Picks what the tracker aims at and fills the target info with its kind, target, goal position, angle and distances in 3D and on the ground plane.

Behavior:

- The caller learns what the tracker aims at, where it is and how far, near and flat.

Parameters:

- `actor`: Actor that tracks.
- `tracker`: Tracker with the target and home state.
- `boost`: Boost flag, overwritten inside the function.
- `out`: Target info that receives the result.

### Barrel_ClassifyAnchorTarget

```c
static inline s32 Barrel_ClassifyAnchorTarget(LevelActor *self, Tracker *ctx, LevelActor *target);
```

Classifies a target into one of eight kinds from the tracker state and the target's definition and controller.

Parameters:

- `self`: Actor that classifies.
- `ctx`: Tracker with the active flag, slot and self.
- `target`: Target to classify, may be null.

Returns: The target kind.

### Barrel_FillAnchorTargetInfo

```c
void Barrel_FillAnchorTargetInfo(LevelActor *actor, Tracker *tracker, s32 boostFlag, BarrelTargetInfo *targetInfo);
```

Selects the anchor target and fills the target info with its kind, position, angle and distances in 3D and on the ground plane.

Behavior:

- The caller learns where the anchor target is and how far, near and flat.

Parameters:

- `actor`: Actor that tracks.
- `tracker`: Tracker with the anchor and home state.
- `boostFlag`: Boost flag, unused.
- `targetInfo`: Target info that receives the result.

### Weapons_ProbeHeading

```c
static inline f32 Weapons_ProbeHeading(Actor_u1 *actor, CVector3 point);
```

Returns the signed heading angle from the actor's facing to a point.

Parameters:

- `actor`: Actor whose position and yaw are used.
- `point`: Point to aim at.

Returns: The signed angle, 0 at the actor.

### Barrel_FindClearAimAngle

```c
f32 Barrel_FindClearAimAngle(Actor_u1 *actor, CVector3 point, s32 target, f32 distance);
```

Aims toward a point and, when movement is obstructed, tries wider left and right directions and returns the first clear angle.

Behavior:

- The actor turns toward a point, and when a wall is in the way it tries wider angles to either side for the first open one.

Parameters:

- `actor`: Actor that probes.
- `point`: Point to aim at.
- `target`: Target actor, the heading is kept when it is the blocker.
- `distance`: Probe distance in actor radii.

Returns: The clear aim angle, or the heading when none is found.

### angleTo

```c
static inline f32 angleTo(LevelActor *actor, CVector3 point);
```

Returns the signed angle between the actor's facing and the direction to a point.

Parameters:

- `actor`: Actor whose position and yaw are used.
- `point`: Point to measure toward.

Returns: The signed angle, 0 at the actor.

### Barrel_GetFacingSide

```c
s32 Barrel_GetFacingSide(LevelActor *self, void *trackerState, LevelActor *target, f32 cone);
```

Reports whether an armed target faces the actor within a cone, and from which side.

Behavior:

- The caller learns whether an armed target faces the actor and from which side.

Parameters:

- `self`: Actor to test.
- `trackerState`: Tracker state, unused.
- `target`: Target whose facing is tested.
- `cone`: Total cone angle.

Returns: 0 when not facing, otherwise -1 or 1 for the side.

### Barrel_GetImpactSlot

```c
s32 Barrel_GetImpactSlot(void *actorObject);
```

Maps the actor's type to an impact slot from 0 to 9, with slot 9 for a shielded or boosted player.

Behavior:

- Each actor type has an impact effect slot, and shielded or boosted players use the last one.

Parameters:

- `actorObject`: Actor to classify.

Returns: The impact slot.

### Barrel_SpawnActorEffect

```c
void Barrel_SpawnActorEffect(void *actor, s32 kind, Triple input, s32 spawnFlags);
```

Spawns an effect group of the given kind at an actor, using its position and aim rotation by actor type.

Behavior:

- An effect appears at the actor, placed and turned to suit the actor type.

Parameters:

- `actor`: Actor that owns the effect.
- `kind`: Effect kind.
- `input`: Effect position.
- `spawnFlags`: Spawn flags, unused.

### Barrel_FillDamagePacket

```c
void Barrel_FillDamagePacket(void *packet, s32 damageSource, s32 damage, f32 radius, s32 damageFlags, s32 shield);
```

Stores the source, damage, radius, flags and shield in a damage packet.

Behavior:

- The packet carries who caused the damage, how much, how far it reaches and what it ignores.

Parameters:

- `packet`: Damage packet to fill.
- `damageSource`: Damage source.
- `damage`: Damage amount.
- `radius`: Damage radius.
- `damageFlags`: Damage flags.
- `shield`: Shield value.

### Barrel_UpdateActorController

```c
void Barrel_UpdateActorController(SourceBarrelUpdateActorController *src, DestBarrelUpdateActorController *dst);
```

Updates an actor controller: stops the looping sound on a flagged state, counts down its timer, runs its callback and state animation and tracks positions.

Behavior:

- An actor's controller counts down its timer each frame and runs its handler, and a flagged state cuts the looping sound.

Parameters:

- `src`: Source actor.
- `dst`: Actor state record.

### Barrel_ComputeTargetOffset

```c
void Barrel_ComputeTargetOffset(Player *player, ActorMotionState *motionState, CAIMovementInfo *result);
```

Computes the offset from a motion state to the player in 3D and flat, with their normals and lengths and the heading difference.

Behavior:

- The caller learns where the player lies from a motion state, in flat and full distance with direction and heading difference.

Parameters:

- `player`: Player whose position and heading are used.
- `motionState`: Motion state with the position and height.
- `result`: Result that receives the offsets.

### Cbarrel_SelectWeightedAnimation

```c
s32 Cbarrel_SelectWeightedAnimation(s32 owner, s32 trackerState, struct IntPair *table, s32 flags);
```

Picks a random animation from a table of mask and id records whose mask matches the flags and which the owner has.

Behavior:

- An actor plays a random animation that suits its flags and that it owns, so repeated actions look varied.

Parameters:

- `owner`: Owner passed to the variant lookup.
- `trackerState`: Tracker state, unused.
- `table`: Table of mask and id pairs ending in -1.
- `flags`: Flags matched against the masks.

Returns: The picked animation id, or the first id when none is available.

### Barrel_ApplyClampedTurn

```c
void Barrel_ApplyClampedTurn(void *actor, s32 motionState, f32 turnLimit, f32 desiredTurn);
```

Turns the actor's yaw by the desired turn limited by the turn limit and frame time, never past the desired amount.

Behavior:

- The actor turns toward the wanted heading at a limited rate and never overshoots it.

Parameters:

- `actor`: Actor to turn.
- `motionState`: Motion state, unused.
- `turnLimit`: Maximum turn rate.
- `desiredTurn`: Desired turn amount.

### Cbarrel_TurnTowardClearAim

```c
void Cbarrel_TurnTowardClearAim(void *actor, s32 unusedEvent, CTeamSelectTeam *target, f32 maximumTurn);
```

Turns the actor toward a clear aim angle to a target, limited by the maximum turn and frame time.

Behavior:

- The actor turns toward the first open aim angle to its target at a limited rate.

Parameters:

- `actor`: Actor to turn.
- `unusedEvent`: Event, unused.
- `target`: Target to aim toward, ignored when null.
- `maximumTurn`: Maximum turn rate.

### Cbarrel_ClassifyTrackTarget

```c
s32 Cbarrel_ClassifyTrackTarget(LevelActor *actor, RouteChaseBot *routeChaseBot, LevelActor *target);
```

Classifies a target into one of eight kinds from the tracker state, the target's definition and its controller.

Behavior:

- The caller learns which of eight kinds a target belongs to, which decides how the actor tracks it.

Parameters:

- `actor`: Actor that classifies.
- `routeChaseBot`: Tracker bot with the node, route and target.
- `target`: Target to classify, may be null.

Returns: The target kind.

### Cbarrel_TestFlaggedAimObstruction

```c
s32 Cbarrel_TestFlaggedAimObstruction(LevelActor *probingActor, void *trackerState, LevelActor *target);
```

Sweeps a point between raised positions of the actor and target and reports whether a flagged collision actor blocks it.

Behavior:

- A nonzero result means a flagged collision actor sits between the shooter and the target.

Parameters:

- `probingActor`: Actor whose header is saved and restored.
- `trackerState`: Tracker state, unused.
- `target`: Target actor.

Returns: 1 when a flagged actor blocks the sweep, otherwise 0.

### Cbarrel_TestTargetEyeObstruction

```c
s32 Cbarrel_TestTargetEyeObstruction(LevelActor *attacker, void *trackerState, LevelActor *target);
```

Sweeps a point between the actor's and target's eye positions and reports whether anything but the target blocks it.

Behavior:

- A nonzero result means something other than the target blocks the line between the two pairs of eyes.

Parameters:

- `attacker`: Actor whose header is saved and restored.
- `trackerState`: Tracker state, unused.
- `target`: Target actor.

Returns: 1 when the sweep is blocked, otherwise 0.

### Cbarrel_LockTrackerTarget

```c
void Cbarrel_LockTrackerTarget(void *ownerActor, void *trackerState, struct LevelActor *target, float lockDuration);
```

Locks the tracker onto a target for a duration.

Behavior:

- The tracker keeps its target for the lock duration, even when a closer one appears.

Parameters:

- `ownerActor`: Owner actor, unused.
- `trackerState`: Tracker to lock.
- `target`: Target to lock onto.
- `lockDuration`: Lock duration.

### Barrel_UpdateTrackGoals

```c
void Barrel_UpdateTrackGoals(LevelActor *actor, void *trackerState, BarrelTargetInfo *targetInfos, s32 updateTrackedTarget, s32 updateAnchorTarget);
```

Counts down the target lock and resolves the tracked and anchor target infos, or sets default infos when not updated.

Behavior:

- Each frame the lock timer runs down and the tracked and anchor targets are worked out again.

Parameters:

- `actor`: Actor that tracks.
- `trackerState`: Tracker with the lock timer.
- `targetInfos`: Two target infos, the anchor first then the tracked target.
- `updateTrackedTarget`: Nonzero to resolve the tracked target goal.
- `updateAnchorTarget`: Nonzero to resolve the anchor target.

### Barrel_GetSignedAngleToPoint

```c
f32 Barrel_GetSignedAngleToPoint(void *actor, CVector3 point);
```

Returns the signed angle between an actor's facing and the direction to a point on the ground plane, or zero when the point is at the actor.

Behavior:

- The caller learns how far left or right of the actor's facing a ground point lies, and zero when the point is the actor itself.

Parameters:

- `actor`: Actor whose position and yaw are used.
- `point`: Point to measure toward.

Returns: The signed angle.

### Barrel_AddActorYaw

```c
void Barrel_AddActorYaw(LevelActor *actor, f32 yawDelta);
```

Adds a yaw delta to the actor and wraps it.

Behavior:

- The actor turns by the given angle and its heading stays within one full circle.

Parameters:

- `actor`: Actor to turn.
- `yawDelta`: Yaw change.

### Barrel_SpawnFlaggedEffects

```c
void Barrel_SpawnFlaggedEffects(Player *actor, s32 *emittedFlags, s32 emissionFlag, s32 primaryEffectMask, s32 secondaryEffectMask);
```

Plays the sounds of the primary and secondary effect masks once, marking the emission flag.

Behavior:

- The sounds of an effect play once, and the emission flag stops them from playing again.

Parameters:

- `actor`: Actor that plays the sounds.
- `emittedFlags`: Word of emitted flags, updated.
- `emissionFlag`: Flag marking this emission.
- `primaryEffectMask`: Mask matched against the primary sound table.
- `secondaryEffectMask`: Mask matched against the secondary sound table.

### Barrel_FillWordPair

```c
void Barrel_FillWordPair(int *value, int word);
```

Stores one word into both elements of a two word value.

Behavior:

- Both words of the pair hold the given value afterward.

Parameters:

- `value`: Two word value to fill.
- `word`: Word to store.

### Barrel_ReadLoopingSequenceValue

```c
s16 Barrel_ReadLoopingSequenceValue(BarrelSequenceCursor *sequence);
```

Reads the next halfword from the cursor stream, wrapping back to the base on the -1 sentinel.

Behavior:

- Each call reads the next value of a looping list, and the end marker sends the cursor back to the start.

Parameters:

- `sequence`: Cursor with the current and base pointers.

Returns: The value read.

### Barrel_RunDamageHook

```c
void Barrel_RunDamageHook(void *actor, struct ActorDamageHookView *callbackState, void *damage);
```

Calls the damage hook with the actor, the hook state and the damage record when one is set.

Behavior:

- An actor with a damage hook gets told about each hit, and an actor without one is unaffected.

Parameters:

- `actor`: Actor passed to the hook.
- `callbackState`: Hook state with the callback.
- `damage`: Damage record passed to the hook.

### Barrel_GetEyeDistanceSquared

```c
f32 Barrel_GetEyeDistanceSquared(void *candidate, CVector3 viewpoint);
```

Returns the squared distance from a viewpoint to the candidate's eye position.

Behavior:

- The caller gets the squared distance from a viewpoint to the candidate's eyes, which is cheap to compare.

Parameters:

- `candidate`: Candidate actor.
- `viewpoint`: Viewpoint position.

Returns: The squared distance.

### Barrel_GetFlatDistanceSquared

```c
f32 Barrel_GetFlatDistanceSquared(LevelActor *actor, CVector3 point);
```

Returns the squared horizontal distance from the actor to a point.

Behavior:

- The caller gets the squared distance on the ground plane, which is cheap to compare.

Parameters:

- `actor`: Actor to measure from.
- `point`: Point to measure to.

Returns: The squared horizontal distance.

### Barrel_IgnoreEffectCallback

```c
void Barrel_IgnoreEffectCallback(void *effectActor, void *effectState, BarrelWordPair effectWords);
```

Empty effect callback that ignores its arguments.

Behavior:

- Does nothing, so an effect that uses it reacts to no event.

Parameters:

- `effectActor`: Effect actor, unused.
- `effectState`: Effect state, unused.
- `effectWords`: Effect words, unused.

### Barrel_SetLoopingSound

```c
void Barrel_SetLoopingSound(void *actor, void *stateController, s32 sixth);
```

Starts a spatial looping sound for the actor, stopping a different one first, and stores it in the state.

Behavior:

- A looping sound plays at the actor, and a different earlier loop stops first.

Parameters:

- `actor`: Actor that plays the sound.
- `stateController`: State holding the current sound node.
- `sixth`: Sound id.

### Barrel_StopActorLoopingSound

```c
void Barrel_StopActorLoopingSound(void *actor, void *soundState);
```

Stops the actor's looping sound and clears it in the state.

Behavior:

- The actor's looping sound stops and the actor remembers no loop.

Parameters:

- `actor`: Actor that owns the sound.
- `soundState`: State holding the sound node.

### Barrel_FindOffsetApproachPosition

```c
void Barrel_FindOffsetApproachPosition(void *actor, s32 trackerState, void *target, Player *player, void *positionOut, s32 *modelFlagsOut);
```

Finds a position beside the target, pushed away from a player by both radii and a clearance, and its model flags.

Behavior:

- The actor approaches a spot beside the target rather than on top of it, and keeps clear of any player.

Parameters:

- `actor`: Actor that approaches.
- `trackerState`: Tracker state, unused.
- `target`: Target actor.
- `player`: Player the position is pushed away from, may be null.
- `positionOut`: Receives the position.
- `modelFlagsOut`: Receives the model flags.

### Barrel_ClearTargetInfo

```c
void Barrel_ClearTargetInfo(LevelActor *actorView, void *trackerState, BarrelTargetInfo *targetInfo);
```

Sets a target info to kind 3 at the actor's position with zero deltas.

Behavior:

- The target info says the actor has no target, with zero distances.

Parameters:

- `actorView`: Actor whose position is used.
- `trackerState`: Tracker state, unused.
- `targetInfo`: Target info to clear.

### Barrel_SpawnEffectsFromMask

```c
void Barrel_SpawnEffectsFromMask(Player *actor, s32 trackerState, s32 effectMask, s32 *entry);
```

Plays the sound of each table entry whose mask matches the effect mask.

Behavior:

- Each effect named by the mask plays its sound once.

Parameters:

- `actor`: Actor that plays the sounds.
- `trackerState`: Tracker state, unused.
- `effectMask`: Mask matched against the table.
- `entry`: Table of mask and sound pairs ending in a zero mask.

---

## Related

- Uses: [cbarrel_layouts](../../Include/Ai/cbarrel_layouts.md), [output](../../Include/Common/output.md), [route_chase_records](../../Include/Common/route_chase_records.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [audio](../../Include/Engine/Audio/audio.md), [pak_load](../../Include/Menu/pak_load.md), [teammenu](../../Include/Menu/teammenu.md), [types](../../Include/types.md), [insthdr](../Engine/Instance/insthdr.md)
- Used By: [collision_ray](../../Include/Anim/collision_ray.md), [Source/Ai/player](player.md), [events](../Engine/events.md), [Source/Engine/scene](../Engine/scene.md)
- Related Blobs: none
