<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Achieve/results.md) | [Up](../../Home.md) | [Next](cteamselect.md)

# cbarrel

Source: `Include/Ai/cbarrel.h`, `Source/Ai/cbarrel.c`

## Data

### struct Tracker

```c
struct Tracker
```

The tracker of an actor that aims at targets, laid over the actor motion state.

Behavior:

- Aiming updates MUST keep their lock, anchor and home state here between frames.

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

Tests whether a target lies within range and inside a viewer's horizontal and vertical view cone.

Behavior:

- Builds both eye points (position0.y plus eyeHeight plus 0.9 of the actor height) and rejects a target farther than range. It then compares the flattened direction to the target with the flattened aim of Gobjinst_BuildActorAimQuaternion against half of across, and the pitch between the two against half of up. Writes no actor or global state.

Parameters:

- `viewer`: Viewing actor; its eye point and aim rotation are used. MUST NOT be null.
- `target`: Actor being tested. MUST NOT be null.
- `range`: Maximum eye-to-eye distance, inclusive.
- `across`: Full horizontal cone angle in radians.
- `up`: Full vertical cone angle in radians.

Returns: 1 when the target is in range and inside both half angles, otherwise 0.

### Cbarrel_UpdateTrackerAim

```c
s32 Cbarrel_UpdateTrackerAim(LevelActor *actor, Plan *tracker, LevelActor *candidate);
```

Picks an aim point from the kind of a candidate target and stores the resulting aim height and yaw.

Behavior:

- Uses the actor position when the plan's aimTargetFlag is 0; with a null candidate, the route cursor point or the plan's pos; for type 1615, a point beside it from approach(); otherwise the candidate position. It passes the point to CCollision_CopyProbePosition and writes aimHeight (raised by 51.2 when the point is outside the actor's room triangle) and aimYaw (horizontal angle to the point plus pi). If that call fails for a player-controlled candidate, it takes aimHeight from the point and aimYaw from the actor's yaw.

Parameters:

- `actor`: Actor that aims.
- `tracker`: Plan record; reads the aim flag and targets, writes aimHeight and aimYaw.
- `candidate`: Candidate target, or null to aim at the route point or stored position.

Returns: 1 when aimHeight and aimYaw were written, otherwise 0.

Note: CCollision_CopyProbePosition returns the input point unchanged and always succeeds, so no ground probe takes place and the failure path is never taken.

### Cbarrel_SelectCombatTarget

```c
LevelActor *Cbarrel_SelectCombatTarget(LevelActor *actor, Tracker *tracker, s32 lineOfSight, s32 combat);
```

Original bug: The sweep raises the selecting actor by the candidate's eyeHeight instead of its own.

Selects a target for an actor: its locked target, else the nearest candidate that passes the enabled tests.

Behavior:

- Returns lockedTarget at once, refreshing the aim when combat is set. Otherwise, unless a cinema sequence window blocks it (requests 10 to 60 stay allowed), it considers the tracker's self target (combat only) and the nearest player (unless definition gate bit 0x400 is set). The combat tests are a kind 1 and targetingDisabled rejection, the territory radius around homePos, and Cbarrel_UpdateTrackerAim; lineOfSight adds a collision sweep. In combat with no result and no aim, it stores the actor position and room as home.

Parameters:

- `actor`: Actor that selects a target; its header is temporarily raised for the sweep and then restored.
- `tracker`: Tracker with the locked target, self target and home position.
- `lineOfSight`: Nonzero to require an unobstructed sweep, or one that hits the candidate itself.
- `combat`: Nonzero to add self, apply the combat tests, update the aim and reset home when nothing qualifies.

Returns: The chosen actor, or null when none qualifies.

Note: The aim is rewritten for each nearer candidate that reaches the aim test, even if the sweep then rejects it.

### Weapons_PlaceGoalBeside

```c
static inline void Weapons_PlaceGoalBeside(LevelActor *actor, LevelActor *target, LevelActor *anchor, CVector3 *outPos, struct Node75 **outRoom);
```

Places a goal point next to a target, on the side facing away from an anchor actor.

Behavior:

- Takes the flattened unit direction from the anchor to the target (zero with no anchor), scales it by both actor radii plus g_goalBesideActorClearance, adds it to the target position, and writes that point and the target's room through InstHdr_CopyActorPositionAndModel.

Parameters:

- `actor`: Actor that approaches; only its radius is used.
- `target`: Actor the goal is placed beside. MUST NOT be null.
- `anchor`: Actor the goal is pushed away from, or null to place it at the target.
- `outPos`: Receives the goal position.
- `outRoom`: Receives the target's room polygon.

### Cbarrel_ResolveTrackGoal

```c
void Cbarrel_ResolveTrackGoal(LevelActor *actor, Tracker *tracker, s32 boost, BarrelTargetInfo *out);
```

Original bug: The local mode is assigned only when definition kind is not 1; for kind 1 it is read uninitialized and decides the target height offset (mode 1) and the goal height clamp (mode 2).

Resolves what a tracker is pursuing into a goal point, a heading error and distances.

Behavior:

- When the tracker team equals g_world.kind1Cursor, refreshes tracker->target (or, with flag 0x40000 and no lock, only the aim, clearing the flag on failure). Classifies the result as kind 0 to 7, picks the goal from the target, route point, home or actor, adds tracker->offset and pulls it toward the actor by the stop gap. All cases except inactive and some route slots probe a clear angle along tracker->angle and take the goal height from tracker->height. Fills every field of out, in 3D and flattened.

Parameters:

- `actor`: Actor that tracks.
- `tracker`: Tracker with target, anchor, home, offset, route slot and steering angle and height.
- `boost`: Ignored; overwritten with 0 and reused as the flag that selects the clear-angle probe.
- `out`: Receives kind, target, angle, positions, deltas and distances.

### Barrel_ClassifyAnchorTarget

```c
static inline s32 Barrel_ClassifyAnchorTarget(LevelActor *self, Tracker *ctx, LevelActor *target);
```

Classifies a prospective target into the tracking kind codes used by the target info.

Behavior:

- Returns 6 for an inactive tracker; 4 or 3 for no target (with or without a route slot); 2 for the tracker's self target; 5 for definition kind 5; 7 for type 1615; 0 when g_world.visibilityEnabled is set; 1 for a player in controller state 2 owned by self, or when self has renderFlags bit 2 and is not type 202; otherwise 0.

Parameters:

- `self`: Actor doing the tracking.
- `ctx`: Tracker supplying active, slot and self.
- `target`: Target to classify, or null.

Returns: The kind code, 0 to 7.

### Barrel_FillAnchorTargetInfo

```c
void Barrel_FillAnchorTargetInfo(LevelActor *actor, Tracker *tracker, s32 boostFlag, BarrelTargetInfo *targetInfo);
```

Refreshes the anchor target and describes where it is relative to the actor.

Behavior:

- On the tracker's team turn, unless gate bit 0x400 or flag 0x80000 without a lock forbids it, stores Cbarrel_SelectCombatTarget (line of sight, not combat) in tracker->anchor. A kind 1 actor in mode 11 whose tracked target classifies as route (4) uses that instead. With no actor target it uses the route point, home position and yaw, or own position. Writes all fields of targetInfo, with the angle wrapped.

Parameters:

- `actor`: Actor that tracks.
- `tracker`: Tracker with anchor, target, home and route state.
- `boostFlag`: Unused.
- `targetInfo`: Receives kind, target, angle, positions, deltas and 3D and flat distances.

### Weapons_ProbeHeading

```c
static inline f32 Weapons_ProbeHeading(LevelActor *actor, CVector3 point);
```

Measures the signed horizontal angle from an actor's facing to a point.

Behavior:

- Takes the arc cosine of the clamped dot product of the ground offset with the facing derived from yaw, and negates it according to which side of the facing the point lies. Writes no state.

Parameters:

- `actor`: Actor whose position and yaw are used.
- `point`: World point; only x and z matter.

Returns: Signed angle in radians within -pi to pi, or 0 when the point is at the actor's x and z.

### Barrel_FindClearAimAngle

```c
f32 Barrel_FindClearAimAngle(LevelActor *actor, CVector3 point, s32 target, f32 distance);
```

Returns a heading offset toward a point, swinging to either side when the direct move is blocked.

Behavior:

- Only when actor flag 0x200 is set and Gobjinst_ProbeActorMovement reports a hit that is not target, probes points at 30 degree steps up to 150 degrees on both sides, side order chosen from the actor address. The first clear direction is returned with 15 degrees more added on the same side and wrapped.

Parameters:

- `actor`: Actor that probes; the movement probe restores it.
- `point`: Point to aim at.
- `target`: Actor address that counts as an acceptable blocker, or 0.
- `distance`: Side probe length in multiples of the actor radius.

Returns: Signed angle relative to yaw in radians; the direct angle when unobstructed or no side is clear.

### angleTo

```c
static inline f32 angleTo(LevelActor *actor, CVector3 point);
```

Computes the signed ground-plane angle between an actor's facing and the direction to a point.

Behavior:

- Takes the arc cosine of the clamped dot product of the ground offset with the facing derived from yaw, and negates it according to which side of the facing the point lies. Writes no state.

Parameters:

- `actor`: Actor whose position0 and yaw are used.
- `point`: World point; only x and z matter.

Returns: Signed angle in radians within -pi to pi, or 0 when the point is at the actor's x and z.

### Barrel_GetFacingSide

```c
s32 Barrel_GetFacingSide(LevelActor *self, void *trackerState, LevelActor *target, f32 cone);
```

Detects an attacking target that is aiming at an actor and reports which side its aim passes.

Behavior:

- Requires, for a player target, ammo for its current weapon and button bit 0x2000; for definition kind 1, animationType of at least 4300; for kind 4, aiMode 63. Rejects when the target sits between 70 and 110 degrees off self's facing. Compares the target's aim with the direction to the nearest point of self's vertical extent above its eye height. Writes no state.

Parameters:

- `self`: Actor being threatened.
- `trackerState`: Unused.
- `target`: Possible attacker, or null.
- `cone`: Full cone angle in radians.

Returns: 0 when no threat, otherwise -1 or 1 according to the side of the target's aim that self lies on.

### Barrel_GetImpactSlot

```c
s32 Barrel_GetImpactSlot(void *actorObject);
```

Maps an actor's type to the impact effect slot used when it is hit.

Behavior:

- Switches on InstHdr_GetActorType to slots 0 to 9. For the slot 4 types, a kind 1 player returns 9 when reactionFlags has any of 0x18400, or when g_gameSettings.counters is enabled, the profile character is 11 and m_nBastilleShield is positive. Types 19, 20 and 103 give 9; unlisted types give 3.

Parameters:

- `actorObject`: Actor to classify.

Returns: Impact slot from 0 to 9.

### Barrel_SpawnActorEffect

```c
void Barrel_SpawnActorEffect(void *actor, s32 kind, Triple input, s32 spawnFlags);
```

Pointer hazard: Actor kinds other than 0 to 3 pass an uninitialized velocity and rotation to the particle system.

Spawns a particle effect group on behalf of an actor, with velocity and rotation chosen by the actor's kind.

Behavior:

- Kinds 0 and 2 use zero velocity and a fixed rotation; kind 1 uses the vector at offset 0x1C, the aim quaternion and lock-on word (spawn flags 3 for render mode 5, else 1); kind 3 uses that vector and the ground rotation. Calls Particle_SpawnEffectGroup on g_actorParticleEffectSystem at input. For a kind 1 actor of type 1036 it then decrements activeCount, not below 0.

Parameters:

- `actor`: Actor that owns and sources the effect.
- `kind`: Effect group id.
- `input`: World spawn position.
- `spawnFlags`: Unused.

### Barrel_FillDamagePacket

```c
void Barrel_FillDamagePacket(void *packet, s32 damageSource, s32 damage, f32 radius, s32 damageFlags, s32 shield);
```

Builds the five-word damage record passed to damage hooks.

Behavior:

- Writes source, damage, radius (as a float), damageFlags and shield to the packet in that order. Touches nothing else.

Parameters:

- `packet`: Destination of at least five words. MUST NOT be null.
- `damageSource`: Word identifying who caused the damage, or 0.
- `damage`: Damage amount.
- `radius`: Damage radius in world units.
- `damageFlags`: Damage type and behavior bits.
- `shield`: Shield value carried with the hit.

### Barrel_UpdateActorController

```c
void Barrel_UpdateActorController(SourceBarrelUpdateActorController *src, DestBarrelUpdateActorController *dst);
```

Runs one frame of an actor's controller, honoring its hit delay.

Behavior:

- Stops the looping sound when sound word 3 is -1. While hitDelay is nonzero it decrements it, sets g_frameElapsedTime to 0 and returns. Otherwise, for an active source with a kind, copies position, adds the elapsed time to motion.ai.modeTime, applies platform motion for flag 0x10000, runs callback and Actor_UpdateActorStateAnimation, and saves position and height (before these when kind is 2, else after).

Parameters:

- `src`: Actor being updated.
- `dst`: Its controller state record.

Note: The hit delay path zeroes the global frame time and does not restore it here.

### Barrel_ComputeTargetOffset

```c
void Barrel_ComputeTargetOffset(Player *player, ActorMotionState *motionState, CAIMovementInfo *result);
```

Measures the offset from a motion state to a player, both in 3D and on the ground plane.

Behavior:

- Writes player position minus motionState position, its unit vector and length, the same three for the vector with y zeroed, and player heading minus motionState height (not wrapped). Reads only the inputs.

Parameters:

- `player`: Player supplying position and heading.
- `motionState`: Motion state supplying the origin position and height word.
- `result`: Receives the two offsets, unit vectors, lengths and the difference.

### Cbarrel_SelectWeightedAnimation

```c
s32 Cbarrel_SelectWeightedAnimation(s32 owner, s32 trackerState, struct IntPair *table, s32 flags);
```

Picks a random animation that the given state flags allow and the actor actually has.

Behavior:

- Walks mask and id pairs up to the -1 mask, adding with weight 10 each id whose mask shares a bit with flags and that Gobjinst_ChooseAnimationVariant finds. A zero mask ends the walk once something was added. With nothing added it uses the first id. Draws from the picker, which advances the random generator.

Parameters:

- `owner`: Actor address passed to the variant lookup.
- `trackerState`: Unused.
- `table`: Pairs of mask and animation id, terminated by a mask of -1.
- `flags`: State bits matched against the masks.

Returns: The drawn id, or the table's first id when the drawn one has no variant.

### Barrel_ApplyClampedTurn

```c
void Barrel_ApplyClampedTurn(void *actor, s32 motionState, f32 turnLimit, f32 desiredTurn);
```

Turns an actor toward a wanted yaw change at a limited rate without overshooting.

Behavior:

- Clamps desiredTurn to plus or minus turnLimit, scales by g_frameElapsedTime, caps the step at desiredTurn in magnitude and adds it to the yaw through Barrel_AddActorYaw.

Parameters:

- `actor`: Actor to turn.
- `motionState`: Unused.
- `turnLimit`: Non-negative maximum turn rate, radians per unit of elapsed time.
- `desiredTurn`: Signed yaw change still wanted, in radians.

### Cbarrel_TurnTowardClearAim

```c
void Cbarrel_TurnTowardClearAim(void *actor, s32 unusedEvent, CTeamSelectTeam *target, f32 maximumTurn);
```

Steers an actor toward an unobstructed heading to a target at a limited rate.

Behavior:

- With a non-null target, gets the angle from Barrel_FindClearAimAngle using g_barrelClearAimClearance, clamps it to plus or minus maximumTurn, scales by g_frameElapsedTime, caps it at the angle itself and adds it to the yaw. Does nothing for a null target.

Parameters:

- `actor`: Actor to turn.
- `unusedEvent`: Unused.
- `target`: Record whose position at offset 0x8 is aimed at, or null.
- `maximumTurn`: Non-negative maximum turn rate, radians per unit of elapsed time.

### Cbarrel_ClassifyTrackTarget

```c
s32 Cbarrel_ClassifyTrackTarget(LevelActor *actor, RouteChaseBot *routeChaseBot, LevelActor *target);
```

Classifies a target into one of the eight tracking kind codes for a route chase bot.

Behavior:

- Returns 6 when the node is 0; 4 or 3 for no target (top byte of the first goal slot set or not); 2 for the bot's own target; 5 for definition kind 5; 7 for type 1615; 1 (only with g_world.visibilityEnabled clear) for a player in controller mode 2 owned by actor, or when actor has renderFlags bit 2 and is not type 202; otherwise 0.

Parameters:

- `actor`: Actor doing the tracking.
- `routeChaseBot`: Record supplying the node, goal slots and chased object.
- `target`: Target to classify, or null.

Returns: The kind code, 0 to 7.

### Cbarrel_TestFlaggedAimObstruction

```c
s32 Cbarrel_TestFlaggedAimObstruction(LevelActor *probingActor, void *trackerState, LevelActor *target);
```

Tests whether an actor flagged with bit 2 obstructs the aim line between two actors.

Behavior:

- Saves the first 0x50 bytes of probingActor, raises it by scaled height plus eye height, sweeps toward the similarly raised target with g_particleCollisionProbeResult, restores the bytes, then checks flags bit 2 on g_collisionProbePrimaryActor and g_collisionProbeSecondaryActor. The sweep updates collision globals.

Parameters:

- `probingActor`: Actor that aims.
- `trackerState`: Unused.
- `target`: Actor being aimed at.

Returns: 1 when either probe actor is set and has flags bit 2, otherwise 0.

### Cbarrel_TestTargetEyeObstruction

```c
s32 Cbarrel_TestTargetEyeObstruction(LevelActor *attacker, void *trackerState, LevelActor *target);
```

Original bug: The attacker is raised by its own height plus the target's eyeHeight, not its own eyeHeight.

Tests whether the line between an attacker and a target at head level is blocked.

Behavior:

- Saves the first 0x50 bytes of attacker, raises it, sweeps toward the target's position raised by its height and eyeHeight, ignores a hit on the target itself, and restores the bytes. The sweep updates collision globals.

Parameters:

- `attacker`: Actor whose line is tested.
- `trackerState`: Unused.
- `target`: Actor being sighted. MUST NOT be null.

Returns: 1 when something other than the target is hit, otherwise 0.

### Cbarrel_LockTrackerTarget

```c
void Cbarrel_LockTrackerTarget(void *ownerActor, void *trackerState, struct LevelActor *target, float lockDuration);
```

Forces a tracker onto one target for a limited time.

Behavior:

- Writes target to lockedTarget and lockDuration to targetTimer. Barrel_UpdateTrackGoals counts the timer down and releases the lock when it expires.

Parameters:

- `ownerActor`: Unused.
- `trackerState`: Tracker record to lock.
- `target`: Actor to lock onto, or null to clear the lock.
- `lockDuration`: Duration in g_frameElapsedTime units; a value of 0 or less never expires.

### Barrel_UpdateTrackGoals

```c
void Barrel_UpdateTrackGoals(LevelActor *actor, void *trackerState, BarrelTargetInfo *targetInfos, s32 updateTrackedTarget, s32 updateAnchorTarget);
```

Advances the target lock timer and rebuilds an actor's two target descriptions.

Behavior:

- Counts targetTimer down by g_frameElapsedTime and clears lockedTarget when it runs out. Fills targetInfos[1] through Cbarrel_ResolveTrackGoal and targetInfos[0] through Barrel_FillAnchorTargetInfo. A disabled slot gets kind 3, no target, the actor position and zero deltas and distances.

Parameters:

- `actor`: Actor that tracks.
- `trackerState`: Tracker record.
- `targetInfos`: Array of two: anchor description first, tracked description second.
- `updateTrackedTarget`: Nonzero to resolve the tracked goal.
- `updateAnchorTarget`: Nonzero to resolve the anchor target.

### Barrel_GetSignedAngleToPoint

```c
f32 Barrel_GetSignedAngleToPoint(void *actor, CVector3 point);
```

Returns how far an actor would have to turn to face a ground-plane point.

Behavior:

- Takes the arc cosine of the clamped dot product of the ground offset with the facing derived from yaw, and negates it according to which side of the facing the point lies. Writes no state.

Parameters:

- `actor`: LevelActor whose position0 and yaw are used.
- `point`: World point; only x and z matter.

Returns: Signed angle in radians within -pi to pi, or 0 when the point is at the actor's x and z.

### Barrel_AddActorYaw

```c
void Barrel_AddActorYaw(LevelActor *actor, f32 yawDelta);
```

Rotates an actor's heading by a delta while keeping it in the standard angle range.

Behavior:

- Adds yawDelta to actor->yaw and wraps the result with Graphu64_WrapPeriodicValue.

Parameters:

- `actor`: Actor to turn. MUST NOT be null.
- `yawDelta`: Signed yaw change in radians.

### Barrel_SpawnFlaggedEffects

```c
void Barrel_SpawnFlaggedEffects(Player *actor, s32 *emittedFlags, s32 emissionFlag, s32 primaryEffectMask, s32 secondaryEffectMask);
```

Plays the sounds selected by two effect masks, at most once per emission flag.

Behavior:

- Returns if emissionFlag is already set in emittedFlags, otherwise sets it. For each matching entry of g_barrelPrimaryFlagSoundTable and g_barrelSecondaryFlagSoundTable plays the sound at the actor position via Insthdr_PlayActorGraphSound with a random volume between the table's configured limits.

Parameters:

- `actor`: Actor that emits the sounds.
- `emittedFlags`: Word of emission flags already used; updated.
- `emissionFlag`: Bit identifying this emission.
- `primaryEffectMask`: Bits matched against the primary table.
- `secondaryEffectMask`: Bits matched against the secondary table.

### Barrel_FillWordPair

```c
void Barrel_FillWordPair(int *value, int word);
```

Initializes both words of a two-word value to the same word.

Behavior:

- Writes word to value[0] and value[1].

Parameters:

- `value`: Destination of two words. MUST NOT be null.
- `word`: Word to store.

### Barrel_ReadLoopingSequenceValue

```c
s16 Barrel_ReadLoopingSequenceValue(BarrelSequenceCursor *sequence);
```

Pointer hazard: Neither pointer is checked, and the sequence MUST end with -1 to stay in bounds.

Reads the next value of a repeating halfword sequence and advances its cursor.

Behavior:

- Returns the halfword at cur and advances cur; when the next halfword is -1, resets cur to base.

Parameters:

- `sequence`: Cursor holding the base and current pointers; cur is updated.

Returns: The halfword read, as a signed value.

### Barrel_RunDamageHook

```c
void Barrel_RunDamageHook(void *actor, struct ActorMotionState *callbackState, void *damage);
```

Forwards a damage record to an actor's damage handler when it has one.

Behavior:

- Reads the event word of callbackState as a function pointer and, when nonzero, calls it with actor, callbackState and damage. Side effects are those of the handler.

Parameters:

- `actor`: Actor that was hit.
- `callbackState`: Actor motion state holding the handler. MUST NOT be null.
- `damage`: Damage record passed through unchanged.

### Barrel_GetEyeDistanceSquared

```c
f32 Barrel_GetEyeDistanceSquared(void *candidate, CVector3 viewpoint);
```

Gives a squared distance from a viewpoint to a candidate's eyes, for nearest-target comparisons.

Behavior:

- Subtracts the candidate's position0, then its eyeHeight on y, from the viewpoint copy and returns the sum of squares. Writes no caller state.

Parameters:

- `candidate`: LevelActor being measured. MUST NOT be null.
- `viewpoint`: Position to measure from.

Returns: Squared distance in world units.

### Barrel_GetFlatDistanceSquared

```c
f32 Barrel_GetFlatDistanceSquared(LevelActor *actor, CVector3 point);
```

Gives a squared ground-plane distance between an actor and a point, ignoring height.

Behavior:

- Returns the sum of the squared x and z differences between point and actor position0.

Parameters:

- `actor`: Actor measured from. MUST NOT be null.
- `point`: Position measured to.

Returns: Squared horizontal distance in world units.

### Barrel_IgnoreEffectCallback

```c
void Barrel_IgnoreEffectCallback(void *effectActor, void *effectState, BarrelWordPair effectWords);
```

Serves as a no-op effect callback for effects that need no reaction.

Behavior:

- Returns immediately; reads and writes nothing.

Parameters:

- `effectActor`: Unused.
- `effectState`: Unused.
- `effectWords`: Unused.

### Barrel_SetLoopingSound

```c
void Barrel_SetLoopingSound(void *actor, void *stateController, s32 sixth);
```

Ensures an actor is playing the requested positional looping sound.

Behavior:

- Returns if the stored voice node already has this id; otherwise stops it, then starts the sound with SoundVoicePool_PlaySpatialSound following position0 and stores the node (possibly null). The owner key is the actor for kinds 1 and 2, resourceFlags for kind 0, else -1.

Parameters:

- `actor`: Actor that emits the sound.
- `stateController`: State record holding the sound node; updated.
- `sixth`: Sound id.

### Barrel_StopActorLoopingSound

```c
void Barrel_StopActorLoopingSound(void *actor, void *soundState);
```

Silences an actor's looping sound and forgets its voice node.

Behavior:

- When a node is stored, stops audio keyed to the owner (the actor for kinds 1 and 2, resourceFlags for kind 0, else 0), then stops the node and clears it if still set. Does nothing without a node.

Parameters:

- `actor`: Actor that owns the sound.
- `soundState`: State record holding the sound node; updated.

### Barrel_FindOffsetApproachPosition

```c
void Barrel_FindOffsetApproachPosition(void *actor, s32 trackerState, void *target, Player *player, void *positionOut, struct Node75 **modelFlagsOut);
```

Finds an approach point beside a target on the side away from a player.

Behavior:

- Takes the flattened unit direction from player to target (zero with no player), scales it by both radii plus g_barrelApproachClearance, adds it to the target position, and writes that point and the target's room through InstHdr_CopyActorPositionAndModel.

Parameters:

- `actor`: Actor that approaches; only its radius is used.
- `trackerState`: Unused.
- `target`: Actor being approached. MUST NOT be null.
- `player`: Player to stay away from, or null to use the target position.
- `positionOut`: Receives the approach position.
- `modelFlagsOut`: Receives the target's room polygon.

### Barrel_ClearTargetInfo

```c
void Barrel_ClearTargetInfo(LevelActor *actorView, void *trackerState, BarrelTargetInfo *targetInfo);
```

Resets a target description to the no-target state.

Behavior:

- Writes kind 3, a null target, zero angle, deltas and distances, the actor position as target position, and that position with y zeroed as the flat target position.

Parameters:

- `actorView`: Actor whose position0 is used.
- `trackerState`: Unused.
- `targetInfo`: Record to overwrite. MUST NOT be null.

### Barrel_SpawnEffectsFromMask

```c
void Barrel_SpawnEffectsFromMask(Player *actor, s32 trackerState, s32 effectMask, s32 *entry);
```

Plays every sound of a table that is selected by an effect mask.

Behavior:

- For each pair up to a zero mask whose mask shares a bit with effectMask, plays the sound at the actor position via Insthdr_PlayActorGraphSound with a random volume between g_barrelEffectSoundMinimumPitch and g_barrelEffectSoundMaximumPitch.

Parameters:

- `actor`: Actor that emits the sounds.
- `trackerState`: Unused.
- `effectMask`: Bits selecting table entries.
- `entry`: Pairs of mask and sound id terminated by a zero mask.

Note: Despite their names, the two limit globals are passed as the sound volume.

---

## Related

- Uses: [cbarrel_layouts](../../Include/Ai/cbarrel_layouts.md), [output](../../Include/Common/output.md), [route_chase_records](../../Include/Common/route_chase_records.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [sharedplayer](../../Include/Common/sharedplayer.md), [audio](../../Include/Engine/Audio/audio.md), [pak_load](../../Include/Menu/pak_load.md), [teammenu](../../Include/Menu/teammenu.md), [types](../../Include/types.md), [insthdr](../Engine/Instance/insthdr.md)
- Used By: [turretai_layouts](../../Include/Ai/Enemies/turretai_layouts.md), [collision_ray](../../Include/Anim/collision_ray.md), [Source/Ai/player](player.md), [events](../Engine/events.md), [Source/Engine/scene](../Engine/scene.md)
- Related Blobs: none
