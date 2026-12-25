<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Cinema/sequence.md) | [Up](../../../Home.md) | [Next](insthdr.md)

# gobjinst

Source: `Include/Engine/Instance/gobjinst.h`, `Source/Engine/Instance/gobjinst.c`

## Data

### struct MenuPanelRoot

```c
struct MenuPanelRoot
```

Actor seen by the animated model request.

Behavior:

- A variant change MUST relocate the model section before it is requested.

### struct ActorAnimationEventTable

```c
struct ActorAnimationEventTable
```

Animation event table of an actor.

Behavior:

- Records MUST be indexed with entrySize, not with the size of a C type.

### struct Table

```c
struct Table
```

Table of packed vertex deltas.

Behavior:

- Readers MUST NOT index past count.

### struct ActorInstanceHeader

```c
struct ActorInstanceHeader
```

Header of an actor instance.

Behavior:

- Movement probes MUST restore the header they save.

### struct LitModelResourceHeader

```c
struct LitModelResourceHeader
```

Head of a lit-model resource.

Behavior:

- Layout 1 stores the model object and its vertex color block elsewhere in the resource, at offsets measured from the head. Any other layout stores the model object inline, starting at the second offset word.

### struct Shared_PoseJointRef

```c
struct Shared_PoseJointRef
```

Track keys of one joint.

Behavior:

- A key of -1 MUST select the default pose.

### struct Shared_PoseDefaultFrame

```c
struct Shared_PoseDefaultFrame
```

Default pose of one joint.

Behavior:

- Untracked joints MUST take their pose from this record.

### struct Shared_PoseTrack

```c
struct Shared_PoseTrack
```

Sampled animation used to pose a skeleton.

Behavior:

- Frame offsets MUST be prepared before a joint is sampled.

### struct Shared_PoseFlags

```c
struct Shared_PoseFlags
```

Switches of one pose build.

Behavior:

- Each switch MUST be set before the joint loop starts.

### struct DrawContext

```c
struct DrawContext
```

Arguments recorded for a cached actor draw.

Behavior:

- The draw callback MUST NOT keep a pointer to the record.

## Functions

### LitModel_Object

```c
static inline char *LitModel_Object(struct LitModelResourceHeader *header);
```

Returns the model object of a layout 1 lit model resource.

Parameters:

- `header`: Lit model resource header.

Returns: Pointer to the model object.

### LitModel_VertexColors

```c
static inline char *LitModel_VertexColors(struct LitModelResourceHeader *header);
```

Returns the vertex colour block of a layout 1 lit model resource.

Parameters:

- `header`: Lit model resource header.

Returns: Pointer to the vertex colour block.

### currentEnabled

```c
static inline s32 currentEnabled(NavActor *actor);
```

Tells whether the actor lets material currents move it.

Behavior:

- Returns 1 for the always on flags, the motion state when the optional flag is set, and 0 otherwise.

Parameters:

- `actor`: actor whose motion flags are read.

Returns: Nonzero when the current applies to the actor.

### GameObject_ApplyMaterialCurrents

```c
void GameObject_ApplyMaterialCurrents(NavActor *actor, struct RegionSet *material, CVector3 *movement, s32 applyDirectionalCurrent);
```

Applies the current of the material under an actor to its movement.

Behavior:

- Zeroes the stored current and returns for actors the material may not move. Otherwise may turn the actor's yaw, blends the stored current toward the material's directional current (or zero), adds its x and z to movement and updates the vertical part; flag 0x100 materials also add a lift to the vertical velocity.

Parameters:

- `actor`: Actor whose yaw, stored current and velocity are updated.
- `material`: Surface that supplies the current.
- `movement`: Movement vector that receives the push.
- `applyDirectionalCurrent`: Nonzero to use the material's directional current and turning.

### GameObject_ResetActorMotion

```c
void GameObject_ResetActorMotion(void *levelActor);
```

Clears an actor's motion state.

Behavior:

- Resets the render indices, zeroes position1 (velocity), the current vector, the attachment, motion state and floor height, sets the motion index to -1 and the floor direction to the upward reset constant.

Parameters:

- `levelActor`: Actor to reset.

### GameObject_MoveToXZKeepHeight

```c
void GameObject_MoveToXZKeepHeight(Shared_ParticleInstance *actor, f32 x, f32 z);
```

Moves an actor to a new x and z while keeping its height above the floor.

Behavior:

- Records the height above the polygon floor, zeroes the velocity and moves the actor with collision to the target x and z at its current y. It restores the velocity and sets y back to the floor height at the new position plus the recorded height.

Parameters:

- `actor`: Actor to move.
- `x`: Target x.
- `z`: Target z.

### body_setup

```c
static inline void *body_setup(char *obj);
```

Chooses the type operations record that initializes an actor.

Behavior:

- Returns 0 for definition kinds of 15 or more and for a player's own actor, the first definition table entry for a player's second actor part, otherwise the record of g_actorTypeOperations for the kind.

Parameters:

- `obj`: Actor with its definition set.

Returns: The operations record, or 0.

### Gobjinst_ProbeActorMovement

```c
s32 Gobjinst_ProbeActorMovement(struct ActorInstanceHeader *actorState, CVector3 position, char **out);
```

Counts the collisions a move would hit without keeping the move.

Behavior:

- Picks a collision query: the alternate one for player actors; else by the actor's active and model collision flags the alternate, portal mode, no-model-flag or default query. Moves the actor with collision and restores the actor header. Collision globals keep the probe's result.

Parameters:

- `actorState`: Actor to probe.
- `position`: Destination to move toward.
- `out`: Optional output for the query that was used.

Returns: The collision count of the move.

### Gobjinst_HasClearPathToActor

```c
s32 Gobjinst_HasClearPathToActor(struct ActorInstanceHeader *from, struct ActorInstanceHeader *to);
```

Tests whether one actor has a clear line of movement to another.

Behavior:

- Raises both positions by a scaled fraction of each actor's height, moves the first toward the second with collision and restores it. Returns whether nothing was hit.

Parameters:

- `from`: Actor that moves.
- `to`: Actor to reach.

Returns: 1 when the path is clear, otherwise 0.

### Gobjinst_HasClearInstancePath

```c
s32 Gobjinst_HasClearInstancePath(struct ActorInstanceHeader *actorState, CVector3 position, UnicolMotionSettings *collisionSettings);
```

Tests whether an actor can move to a position without touching an instance.

Behavior:

- Moves a saved copy of the actor with the given settings but with ground behavior 0 and instance behavior 1, then restores it. It reports failure when the move touched an instance or set contact flags.

Parameters:

- `actorState`: Actor to move.
- `position`: Destination.
- `collisionSettings`: Collision settings to copy and adjust.

Returns: 1 when no contact happened, otherwise 0.

### Gobjinst_ReadActorMotionIndex

```c
void Gobjinst_ReadActorMotionIndex(void *record);
```

Thin wrapper around InstHdr_GetActorMotionIndex, discarding its result.

Behavior:

- Calls InstHdr_GetActorMotionIndex on the record.

Parameters:

- `record`: Actor record.

### Gobjinst_InitializeActor

```c
void Gobjinst_InitializeActor(char *obj, s32 model, s32 kind, s32 surfaceType, void *info, s32 effect, struct Node75 *owner, f32 heading, CVector3 pos,s32 flags, CVector3 extent, CVector3 offset, s32 trailingUnused);
```

Fills an actor record from a model, type and placement data.

Behavior:

- Resolves a -1 model from kind and returns if missing. Resets motion, sets transform, flags, lighting and animation state, runs the type initializer, starts a route when given and loads the model resources. Actors with flag 8 get the team-lit draw callback and default lighting.

Parameters:

- `obj`: Actor record to fill.
- `model`: Model index, or -1 to look it up from the kind.
- `kind`: Actor type id.
- `surfaceType`: Unused.
- `info`: Actor definition.
- `effect`: Route id for the route cursor, or -1 for none.
- `owner`: Ground polygon the actor starts on, or 0.
- `heading`: Initial yaw in radians.
- `pos`: Initial position.
- `flags`: Initial actor flags.
- `extent`: Scale per axis.
- `offset`: Initial position1 (velocity).
- `trailingUnused`: Unused.

### Gobjinst_ChooseAnimationVariant

```c
s32 Gobjinst_ChooseAnimationVariant(LevelActor *owner, s32 animationKind, s32 excludedEntry);
```

Picks a random animation of a kind, avoiding one entry when possible.

Behavior:

- Requires a loaded model. Looks the kind up in the sorted kind table of the actor's animation resource and draws evenly among the matching entries other than the excluded one. When none remains it uses the first match. Advances the random seed.

Parameters:

- `owner`: Actor to choose for.
- `animationKind`: Animation kind to match.
- `excludedEntry`: Entry to avoid, or -1.

Returns: The animation index, or -1 when the model is not loaded or has no such kind.

Note: The excluded entry is still returned when it is the only match.

### Gobjinst_LoadModel

```c
void Gobjinst_LoadModel(void *actorStorage, s32 *modelDirectory, s32 directoryBank, s32 extra);
```

Loads the model and animation data of an actor.

Behavior:

- Looks up the model's directory entry, records its resource and animation keys and animation counts, runs the controller update, computes the bounds, sets flag 0x40000 and queues the starting animation. A resource that is not available leaves the flag clear.

Parameters:

- `actorStorage`: Actor to load for.
- `modelDirectory`: Directory of model resources.
- `directoryBank`: Directory bank to read from.
- `extra`: Starting animation: positive is an animation kind to pick from, else its negation is the index.

### Gobjinst_UpdateActorRootDisplacement

```c
void Gobjinst_UpdateActorRootDisplacement(SceneObject *actor);
```

Advances an actor's root motion and applies it through collision.

Behavior:

- Skips actors without a loaded model, and in world mode 4 those without flag 0x2000. Advances the root motion and restores the position. Non-player actors of a nonzero definition kind then move by the root delta plus displacement, running movement triggers for kind 1. Updates ground rotation, callback and bounds.

Parameters:

- `actor`: Actor to update.

### Gobjinst_UpdateActorGroundRotation

```c
void Gobjinst_UpdateActorGroundRotation(ActorModelLoadState *actor);
```

Turns an actor's rotation toward the ground orientation.

Behavior:

- Acts on actors without flag 1 whose definition uses ground rotation. The target is the ground rotation, or identity when the definition asks. Player actors approach it only while their motion state allows or for identity; others interpolate at one of two frame-time rates with a cap.

Parameters:

- `actor`: Actor to update.

### Gobjinst_MoveActorWithContactCallback

```c
void Gobjinst_MoveActorWithContactCallback(char *actor, CVector3 *destination);
```

Moves an actor with collision and reacts to what it touched.

Behavior:

- With flag 0x10000 and a collision resource it moves through the collision mover, dispatches leave and enter links when the ground polygon id changes and contact links for touched instances, then calls the contact callback. Other actors are placed at the destination.

Parameters:

- `actor`: Actor to move.
- `destination`: Target position.

Note: Types 11020 to 11027 have a collision parameter zeroed for the move and restored after it.

### Gobjinst_AdvanceActorRootMotion

```c
void Gobjinst_AdvanceActorRootMotion(void *actor);
```

Advances an actor's animation tracks and applies the root motion they make.

Behavior:

- Advances the current track, and the previous one while cross-fading. With flag 0x20000 the root translation, turned by the yaw and scaled, moves the actor and the yaw delta turns it; a non-player actor of type 311 only turns. World mode 4 forces blending and skips idle or flag 0x2000-less actors.

Parameters:

- `actor`: Actor to advance.

### Gobjinst_DispatchAnimationIntervalEvents

```c
void Gobjinst_DispatchAnimationIntervalEvents(char *obj, void *anim, f32 from, f32 to);
```

Fires the animation events whose frame falls in an interval.

Behavior:

- Returns unless the actor has flag 0x4000000 or anim is its own primary track. Delivers a contact effect for each event with from <= frame < to, placed by the actor transform or the bone matrix, and counts it in g_actorRootMotionSampleCount. For types 1102, 1105 and 1107 flagged effects need the bone's mask.

Parameters:

- `obj`: Actor that owns the animation.
- `anim`: Animation track whose events are scanned.
- `from`: Start frame, included.
- `to`: End frame, excluded.

### Gobjinst_BuildActorAimQuaternion

```c
CQuatern Gobjinst_BuildActorAimQuaternion(char *actor);
```

Builds the aim orientation of an actor.

Behavior:

- Players combine a quarter turn about the vertical with the weapon camera's orientation, or the player's. Definition kind 4 combines pitch and yaw with the turret plane rotation. Others combine their yaw turned by half a circle with their rotation. Writes g_turretAimSine.

Parameters:

- `actor`: Actor to read.

Returns: The aim quaternion.

### Gobjinst_BuildAssistedAimQuaternion

```c
CQuatern Gobjinst_BuildAssistedAimQuaternion(char *actor, CVector3 point, CQuatern *assist, f32 cone);
```

Builds an actor's aim orientation pulled toward the nearest actor inside an assist cone.

Behavior:

- With cone 0 returns the plain aim. Else picks, among live registered actors other than itself, the one best aligned with the aim as seen from point within half the cone, and turns the aim toward it by an angle that fades toward the cone edge. Writes g_turretAimSine when it corrects.

Parameters:

- `actor`: Actor that aims.
- `point`: Origin of the aim.
- `assist`: Optional output for the correction, identity when none.
- `cone`: Full cone angle in degrees.

Returns: The aim quaternion.

### Gobjinst_ApplyImpactBoneTwist

```c
void Gobjinst_ApplyImpactBoneTwist(char *actor, ActorBoneTwistState *twistState, char *boneMatrix, CVector3 impactPosition, CVector3 impactDirection, s32 hitBoneIndex);
```

Starts a twisting reaction of a bone chain to an impact.

Behavior:

- Does nothing in AI mode 60, with a flinch countdown of 23 or more, or for a bone flagged to not twist. Stores the hit bone and three ancestors, sets the countdown to 25 and stores a unit flinch axis built from the impact point and direction about the bone's origin.

Parameters:

- `actor`: Actor that was hit.
- `twistState`: AI state of the actor to update.
- `boneMatrix`: Float matrix of the hit bone.
- `impactPosition`: Impact point.
- `impactDirection`: Impact direction.
- `hitBoneIndex`: Bone that was hit.

### Gobjinst_ApplyTimedMatrixWobble

```c
void Gobjinst_ApplyTimedMatrixWobble(s32 time, s32 flags, f32 *matrix);
```

Rotates a matrix by a time driven sway about its own origin.

Behavior:

- Derives a phase from the frame counter, the flags and the seed, reads the sway table and rotates the matrix by the axis and angle of the mode in flags 0xC3 (2, 0x82, 0x40 or 1). Other modes change nothing.

Parameters:

- `time`: Per-instance phase seed; only the low 16 bits are used, the pose builder passes the actor address.
- `flags`: Part flags that hold the mode and phase bits.
- `matrix`: Float matrix to rotate.

### randVec

```c
static inline CVector3 randVec(void);
```

Builds a vector of three random whole numbers from 0 to 99.

Behavior:

- Draws three values, advancing the random seed.

Returns: The random vector.

### twistPart

```c
static inline void twistPart(Shared_PosePart *part, PoseMatrix cur, s32 n, s32 i);
```

Twists one bone matrix of a chain about the impact axis.

Behavior:

- Rotates the matrix about its own position by the twist curve value of the remaining step, scaled by the chain weight (5 counts as -2). The first chain bone also lowers the step. Bone 0 is not twisted.

Parameters:

- `part`: Part that holds the twist axis, step and chain.
- `cur`: Bone matrix, changed in place.
- `n`: Chain weight of the bone.
- `i`: Bone index.

### trackPos

```c
static inline void trackPos(Shared_PoseTrack *t, s32 i, CVector3 *out);
```

Samples a joint's position from its track, or takes its default frame.

Behavior:

- Blends the track's two position frames linearly; a joint index of -1 copies the default position.

Parameters:

- `t`: Pose track with its frame pair and blend.
- `i`: Joint index.
- `out`: Receives the position.

### trackRot

```c
static inline void trackRot(Shared_PoseTrack *t, s32 i, CQuatern *out, s32 slerp);
```

Samples a joint's rotation from its track, or takes its default frame.

Behavior:

- A joint without a track takes the packed default quaternion divided by 32767. Otherwise it blends the two rotation frames, along the arc or per component.

Parameters:

- `t`: Pose track with its frame pair and blend.
- `i`: Joint index.
- `out`: Receives the quaternion.
- `slerp`: Nonzero to interpolate along the arc.

### quatToMtx

```c
static inline void quatToMtx(PoseMatrix m, CQuatern *q, CVector3 *t);
```

Builds a matrix from a quaternion and a translation.

Behavior:

- Writes all sixteen elements of m from q and t.

Parameters:

- `m`: Receives the matrix.
- `q`: Unit rotation.
- `t`: Translation.

### packMtx

```c
static inline void packMtx(u32 *out, PoseMatrix m);
```

Pointer hazard: Converts negative floats straight to u32, which relies on MIPS wrapping; a native port MUST convert through a signed or bit level helper.

Packs a scaled float matrix into the fixed point layout of the display processor.

Behavior:

- Writes the integer halves of the first three columns to words 0 to 7 and the fraction halves to words 8 to 15, with a fourth column of 0, 0, 0, 1.

Parameters:

- `out`: Receives sixteen words.
- `m`: Matrix whose elements are already scaled by 65536.

Note: The direct float to u32 casts are kept to match the ROM.

### Gobjinst_BuildActorPose

```c
s32 Gobjinst_BuildActorPose(Shared_PoseActor *actor, void *modelPack, s32 model);
```

Pointer hazard: The stack holds 129 matrices, one of them the root; a model MUST NOT have more than 128 bones.

Builds an actor's bone matrices for the current animation frame.

Behavior:

- Reserves one matrix per bone, samples and cross-fades the tracks, runs the bone callback, chains the parents and applies twists, sway and cheat scaling. Updates pose timing, vertical offset, effects and lighting and sets flag 0x200. On failure it clears the actor's matrix pointer.

Parameters:

- `actor`: Actor to build for.
- `modelPack`: Model resource pack.
- `model`: Model data section passed to the bone callback.

Returns: 1 on success, 0 when matrices or the animation are unavailable.

### Gobjinst_DrawVisibleCachedActor

```c
void Gobjinst_DrawVisibleCachedActor(SceneObject *object, struct GameplayCamera *camera);
```

Draws an actor through a display list built once and cached on it.

Behavior:

- Skips unloaded actors, and clears flag 0x200 for those without flag 0x2000. Culls by view mask, clip box and frustum except for flag 0x200000 actors. Calls the cached list, or builds the pose and records the draw callback into a new list on g_displayListCursor.

Parameters:

- `object`: Actor to draw.
- `camera`: Camera used to cull and draw.

### Gobjinst_SpawnViewEffectForModel

```c
static inline void Gobjinst_SpawnViewEffectForModel(LevelActor *actor, Lookup *lookup);
```

Spawns the view effect of an actor's model and sizes it to the actor.

Behavior:

- When the view effect is on and the model is flagged 0x8000, spawns effect group 148 at part of the actor's height and sizes it from its radius and height.

Parameters:

- `actor`: Actor that gets the effect.
- `lookup`: Draw settings that name the model resource.

### spawn

```c
static inline void spawn(LevelActor *actor);
```

Spawns effect group 148 for an actor at a share of its height above its position.

Behavior:

- Adds the effect to the actor particle effect system with the actor's velocity and rotation.

Parameters:

- `actor`: Actor that owns the effect.

### Gobjinst_DrawActorModelWithViewEffects

```c
void Gobjinst_DrawActorModelWithViewEffects(LevelActor *actor, void *context, Lookup *lookup);
```

Draws an actor's model with shadow and view effect.

Behavior:

- Draws the shadow when asked, draws the model resource with the actor's matrices and lighting, and spawns the view effect for the model. It clears the model fill flag afterward.

Parameters:

- `actor`: Actor to draw.
- `context`: Shadow context.
- `lookup`: Draw settings with the model and draw flags.

### Gobjinst_DrawActorPartsWithViewEffects

```c
void Gobjinst_DrawActorPartsWithViewEffects(LevelActor *actor, Player *player, s32 animationContext, Draw *params);
```

Draws an actor's model parts with shadow and view effect.

Behavior:

- Draws the shadow when asked and draws the model parts. When the model has a view effect flagged 0x8000 it spawns the effect and sizes it from the actor's radius and height. It clears the model fill flag afterward.

Parameters:

- `actor`: Actor to draw.
- `player`: Player view that supplies the parts context.
- `animationContext`: Shadow context.
- `params`: Draw settings with the model and draw flags.

### spawn_blend_effect

```c
static inline void spawn_blend_effect(TintedPlayerRenderActor *actor);
```

Spawns the blended view effect of an actor at a share of its height above its position.

Behavior:

- Adds effect group 148 to the actor particle effect system.

Parameters:

- `actor`: Actor that owns the effect.

### Gobjinst_DrawBlendPartsWithViewEffects

```c
void Gobjinst_DrawBlendPartsWithViewEffects(TintedPlayerRenderActor *actor, s32 drawView, s32 animationContext, Lookup *params);
```

Draws an actor's blended model parts with shadow and view effect.

Behavior:

- Draws the shadow when asked and draws the blend parts with the actor's pose matrices. When the model has a view effect flagged 0x8000 it spawns the blend effect and sizes it from the actor's radius and height. It clears the model fill flag afterward.

Parameters:

- `actor`: Actor to draw.
- `drawView`: View to draw into.
- `animationContext`: Shadow context.
- `params`: Draw settings with the model and draw flags.

### spawn_gobjinst_drawteammaskedmodel

```c
static inline void spawn_gobjinst_drawteammaskedmodel(LevelActor *actor);
```

Spawns the team model view effect of an actor at a share of its height above its position.

Behavior:

- Adds effect group 148 to the actor particle effect system.

Parameters:

- `actor`: Actor that owns the effect.

### Gobjinst_DrawTeamMaskedModel

```c
void Gobjinst_DrawTeamMaskedModel(LevelActor *actor, s32 unusedShadowContext, Lookup *params);
```

Draws an actor with a lit model built and cached for that actor.

Behavior:

- Sets the mask bit of its team and draws the shadow when asked. When drawing the model it requests the lit resource keyed by the actor, animates its vertex colors when the layout needs it, draws, spawns the view effect and unlocks the resource.

Parameters:

- `actor`: Actor to draw.
- `unusedShadowContext`: Passed to the shadow draw, which does not use it.
- `params`: Draw settings with the model and draw flags.

### GameObject_DrawActorShadow

```c
void GameObject_DrawActorShadow(char *obj, s32 shadowContext, char *info);
```

Original bug: The light strength sums the squares of diffuse channels 0, 1 and 1; channel 2 is left out.

Draws an actor's shadow.

Behavior:

- Skips actors off any ground, unable to cast a shadow or flagged 0x200000. With flag 0x10000000 it builds once a projected shadow matrix from the actor and dynamic lights, when above ground, and draws the shadow model with it. Otherwise draws a blob shadow.

Parameters:

- `obj`: Actor to shadow.
- `shadowContext`: Unused.
- `info`: Draw settings; supply the shadow model and the blob offset.

### GameObject_DrawBlobShadow

```c
void GameObject_DrawBlobShadow(struct LevelActor *actor, CVector3 *offset, s32 raised);
```

Draws a soft round shadow on the ground under an actor.

Behavior:

- Reserves a matrix (does nothing when the pool is full), sizes the blob from the shadow radius, shrinking with height, moves the actor's shadow alpha halfway toward a height based target and draws an intensity mask.

Parameters:

- `actor`: Actor to shadow.
- `offset`: Offset of the blob from the actor.
- `raised`: Nonzero draws the smaller variant lifted 15.36 above the ground.

### Gobjinst_FindNearestBoneBounds

```c
s32 Gobjinst_FindNearestBoneBounds(char *obj, CVector3 point, ModelBoneRecord *out);
```

Finds the hit box of an actor's bones nearest to a point.

Behavior:

- Uses the current bone matrices, else the previous ones. Among boxes sharing a bit with the actor's mask it copies the one whose center is nearest the point; player actors outside local mode get factor 1. Writes out only when found.

Parameters:

- `obj`: Actor to search.
- `point`: Point to measure from.
- `out`: Receives the nearest box.

Returns: 1 when a box was found, otherwise 0.

### Gobjinst_DispatchActorTypeUpdate

```c
void Gobjinst_DispatchActorTypeUpdate(char *actor);
```

Calls the update callback of an actor's type.

Behavior:

- Selects the type record of the definition kind (none for a player's own actor, the first definition table entry for its second part) and calls its callback when present. Flag 0x08000000 actors also count the update.

Parameters:

- `actor`: Actor to update.

### Gobjinst_InitializePlacedActor

```c
void Gobjinst_InitializePlacedActor(void *actorStorage, LevelPlacedActorRecord *placement, struct Node75 *mode, s32 index);
```

Original bug: The saved state bit lookup reads the actor flags before the actor is initialized; its result only feeds an unused parameter.

Initializes an actor from its level placement record.

Behavior:

- Resolves the definition and optional ground record, converts the placement's 16-bit angle to radians and calls Gobjinst_InitializeActor with the placement's model, type, route, position, flags and scale.

Parameters:

- `actorStorage`: Storage the actor is built in.
- `placement`: Level placement record.
- `mode`: Unused.
- `index`: Unused.

### Gobjinst_UpdateModelBounds

```c
void Gobjinst_UpdateModelBounds(void *actorStorage, int model);
```

Updates an actor and recomputes its bounding box.

Behavior:

- Calls the actor's update callback and transforms the model's bounding box by the actor matrix.

Parameters:

- `actorStorage`: Actor to update.
- `model`: Model bounding box source.

### Gobjinst_BuildActorTransform

```c
void Gobjinst_BuildActorTransform(void *levelActor);
```

Builds the world transform of an actor.

Behavior:

- Combines yaw with the actor rotation, or with the direction tilt during a cinema window, scales, clamps position0 to length 20000 in place, translates and swaps the up and forward axes. Writes g_turretAimSine.

Parameters:

- `levelActor`: Actor to build for.

### Gobjinst_NoOperation

```c
void Gobjinst_NoOperation(void);
```

Does nothing.

Behavior:

- Returns at once.

### Gobjinst_QueueAnimation

```c
void Gobjinst_QueueAnimation(void *actorStorage, unsigned int animationIndex);
```

Queues an animation on an actor.

Behavior:

- Stores the index as the next animation, clears the pending flag and marks the animation changed when it differs from the current one.

Parameters:

- `actorStorage`: Actor to update.
- `animationIndex`: Animation to queue.

### Gobjinst_RestartAnimation

```c
void Gobjinst_RestartAnimation(void *actorAnimationState);
```

Restarts an actor's current animation.

Behavior:

- Marks the animation changed, resets its time and pending flag and updates the actor flags.

Parameters:

- `actorAnimationState`: Actor to restart.

### Gobjinst_RequestAnimationKind

```c
s32 Gobjinst_RequestAnimationKind(void *a, s32 c, s32 flag);
```

Requests a random animation of a kind.

Behavior:

- Chooses an animation variant of the kind and queues it. Returns 0 when none is available.

Parameters:

- `a`: Actor to animate.
- `c`: Animation kind.
- `flag`: Nonzero to allow the request while blending.

Returns: Nonzero when an animation was queued.

### Gobjinst_RequestAnimationIndex

```c
s32 Gobjinst_RequestAnimationIndex(void *levelActor, s32 animationIndex, s32 allowDuringBlend);
```

Requests a specific animation of an actor.

Behavior:

- Refuses a negative index, and refuses while blending unless allowed. Otherwise it queues the animation.

Parameters:

- `levelActor`: Actor to animate.
- `animationIndex`: Animation to queue.
- `allowDuringBlend`: Nonzero to allow the request while blending.

Returns: Nonzero when the animation was queued.

### Gobjinst_ChooseAvailableAnimationKind

```c
s32 Gobjinst_ChooseAvailableAnimationKind(void *actor, s16 *callback, s32 excludedAnimation);
```

Draws a weighted animation kind among those that the actor has.

Behavior:

- Keeps each listed kind that Gobjinst_ChooseAnimationVariant can satisfy and draws one by weight, advancing the random seed.

Parameters:

- `actor`: Actor to choose for.
- `callback`: Pairs of kind and weight, ended by a kind of -1.
- `excludedAnimation`: Animation entry to avoid.

Returns: The chosen kind, or -1 when none is available.

### Gobjinst_BuildAnimatedPose

```c
s32 Gobjinst_BuildAnimatedPose(void *actorStorage, s32 resourceRequestMode);
```

Requests an actor's resources and builds its pose.

Behavior:

- Does nothing without flag 0x40000. Requests the model and variant resources, calls Gobjinst_BuildActorPose and unlocks both.

Parameters:

- `actorStorage`: Actor to build for.
- `resourceRequestMode`: Nonzero loads the model resource synchronously.

Returns: The result of the pose build, or 0.

Note: It branches on an uninitialized local, but both branches make the same request.

### Gobjinst_RotatePoseMatrixBuffers

```c
void Gobjinst_RotatePoseMatrixBuffers(void *actorRenderState);
```

Retires the current pose matrices to the previous slot.

Behavior:

- Moves the pose matrix pointer to the previous pointer, clears the current pointer and two related words and clears flag 0x200.

Parameters:

- `actorRenderState`: Actor to update.

### Gobjinst_DrawMaskedModel

```c
void Gobjinst_DrawMaskedModel(void *actor, void *unusedShadowContext, void *renderSettings);
```

Draws an actor's model with its team mask.

Behavior:

- For actors with a team it sets the mask bit, draws the shadow when asked, draws the model resource with the actor's lighting and spawns the view effect.

Parameters:

- `actor`: Actor to draw.
- `unusedShadowContext`: Shadow context.
- `renderSettings`: Draw settings.

### Gobjinst_DrawMaskedModelWithLighting

```c
void Gobjinst_DrawMaskedModelWithLighting(void *actor, void *unusedShadowContext, void *renderSettings, Shared_ParticleLighting *lighting);
```

Draws an actor's team masked model with given lighting.

Behavior:

- Copies the lighting into the actor's current lighting slot and then draws as Gobjinst_DrawMaskedModel does.

Parameters:

- `actor`: Actor to draw.
- `unusedShadowContext`: Shadow context.
- `renderSettings`: Draw settings.
- `lighting`: Lighting block to copy.

### Gobjinst_DrawModelWithProjection

```c
void Gobjinst_DrawModelWithProjection(void *actor, Camera *camera, f32 *transform, u8 layer);
```

Draws a model of an actor's pose under a replaced projection matrix.

Behavior:

- Does nothing without pose matrices or a free matrix. Loads transform times the camera matrix as the projection, draws the settings' model with the actor's pose and lighting and restores the camera projection.

Parameters:

- `actor`: Actor that supplies pose and lighting.
- `camera`: Draw settings that hold the camera and the model to draw.
- `transform`: Matrix applied before the camera matrix.
- `layer`: Intensity value passed to the model draw, the shadow alpha.

### Gobjinst_GetActorOffsetPositionAndModel

```c
void Gobjinst_GetActorOffsetPositionAndModel(char *actor, CVector3 offset, void *positionOut, struct Node75 **modelOut);
```

Computes the world position and ground polygon of an offset from an actor.

Behavior:

- Player actors mirror x and z and, with a weapon camera, transform the offset by its view matrix. Otherwise the offset is turned by the aim and added to the position. InstHdr_CopyActorPositionAndModel writes the outputs.

Parameters:

- `actor`: Actor to offset from.
- `offset`: Local offset.
- `positionOut`: Receives the position.
- `modelOut`: Receives the ground polygon.

### Gobjinst_TransformVectorByActorAim

```c
CVector3 *Gobjinst_TransformVectorByActorAim(CVector3 *outVector, void *actor, CVector3 localVector);
```

Rotates a local vector by an actor's aim.

Behavior:

- Builds the aim quaternion and its matrix and transforms the vector by it.

Parameters:

- `outVector`: Receives the rotated vector.
- `actor`: Actor whose aim is used.
- `localVector`: Vector to rotate.

Returns: The output vector.

### Gobjinst_TestActorTriangleVerticalClearance

```c
s32 Gobjinst_TestActorTriangleVerticalClearance(Shared_CollisionActor *actor);
```

Tests whether an actor is level with its collision triangle and heads along its normal.

Behavior:

- Returns 1 when the actor's y lies within the triangle's height range and the triangle's edge cross product points against the reverse of the heading. Updates the region edge cross cache.

Parameters:

- `actor`: Actor to test.

Returns: 1 when both hold, otherwise 0, also with no collision triangle.

### Gobjinst_GetActorOffsetDefault

```c
float Gobjinst_GetActorOffsetDefault(void);
```

Returns the default actor offset value.

Behavior:

- Returns g_actorDefaultOffsetValue.

Returns: The constant.

### Gobjinst_UpdateActorController

```c
void Gobjinst_UpdateActorController(LevelActor *base);
```

Updates the actor controller of a barrel-style actor, passing the actor and its behaviour flags.

Behavior:

- Calls Barrel_UpdateActorController with the actor's behavior flags.

Parameters:

- `base`: Actor to update.

### Gobjinst_SetAttachmentEffectBitTwo

```c
void Gobjinst_SetAttachmentEffectBitTwo(void *object, int enabled);
```

Sets or clears the attachment effect bit of an actor's render flags.

Behavior:

- Sets render flag 0x2 when enabled is nonzero and clears it otherwise.

Parameters:

- `object`: Actor to update.
- `enabled`: Nonzero to set the bit.

### Gobjinst_GetModelRenderMode

```c
s32 Gobjinst_GetModelRenderMode(void *typedActor);
```

Returns the render mode of an actor's animated model.

Behavior:

- Requests the model variant for the actor's team, reads the render mode of its metadata section and unlocks the resource. Returns -1 when unavailable.

Parameters:

- `typedActor`: Actor to read.

Returns: The render mode, or -1.

### Gobjinst_GetRootMeanSquareScale

```c
f32 Gobjinst_GetRootMeanSquareScale(void *target);
```

Returns the root mean square of an actor's three scale values.

Behavior:

- Computes the square root of the mean of the squared scales.

Parameters:

- `target`: Actor to read.

Returns: The scale.

### Gobjinst_GetModelParticleScale

```c
f32 Gobjinst_GetModelParticleScale(void *actor);
```

Returns the particle scale of an actor's model.

Behavior:

- Starts from a default and, for actors with a loaded model, reads the particle scale from the model resource header.

Parameters:

- `actor`: Actor to read.

Returns: The particle scale.

### Gobjinst_RequestAnimatedModelVariant

```c
void **Gobjinst_RequestAnimatedModelVariant(MenuPanelRoot *actor, s32 variantIndex);
```

Requests the model variant resource of an actor.

Behavior:

- When the variant differs from the selected one, locates it (index modulo the variant count) and records it. Then requests that resource from the cache without forcing a synchronous load.

Parameters:

- `actor`: Actor that owns the resource.
- `variantIndex`: Variant to request.

Returns: The referenced resource, or 0 for a negative index or while it is unavailable.

Note: The caller MUST release a returned resource with Cache_UnlockResource.

### Gobjinst_EuropeExtendedNoOperation

```c
void Gobjinst_EuropeExtendedNoOperation(void);
```

Does nothing in the extended EU build.

Behavior:

- Returns at once.

### Gobjinst_EuropeExtendedAlternateNoOperation

```c
void Gobjinst_EuropeExtendedAlternateNoOperation(void);
```

Does nothing in the extended EU build, alternate entry.

Behavior:

- Returns at once.

### Gobjinst_EuropeNoOperation

```c
void Gobjinst_EuropeNoOperation(void);
```

Does nothing in the EU build.

Behavior:

- Returns at once.

### Gobjinst_EuropeAlternateNoOperation

```c
void Gobjinst_EuropeAlternateNoOperation(void);
```

Does nothing in the EU build, alternate entry.

Behavior:

- Returns at once.

### Gobjinst_NoOperationAnimationHookUs

```c
void Gobjinst_NoOperationAnimationHookUs(void);
```

Animation hook that does nothing in the US build.

Behavior:

- Returns at once.

### Gobjinst_NoOperationAnimationHook

```c
void Gobjinst_NoOperationAnimationHook(void);
```

Animation hook that does nothing.

Behavior:

- Returns at once.

### Gobjinst_NoOperationAnimationHookAlternateUs

```c
void Gobjinst_NoOperationAnimationHookAlternateUs(void);
```

Perform no operation.

Behavior:

- Returns at once.

### Gobjinst_GetAnimationRootOffset

```c
void *Gobjinst_GetAnimationRootOffset(Triple *outOffset, void *actor, CGameAnimateState_t *anim);
```

Computes the scaled root offset of an animation at its current time.

Behavior:

- Samples the root vector track, swaps y and z, rotates it by the actor's yaw and scales it by the actor's scale.

Parameters:

- `outOffset`: Receives the offset.
- `actor`: Actor that owns the animation.
- `anim`: Animation to sample.

Returns: Pointer to the offset.

### Gobjinst_SpawnStandingAnimationEffects

```c
void Gobjinst_SpawnStandingAnimationEffects(char *obj, void *anim);
```

Fires the standing effects of an animation.

Behavior:

- Walks the animation's event entries and delivers a contact effect at the transformed local position for events of effect 6 or 7.

Parameters:

- `obj`: Actor that owns the animation.
- `anim`: Animation whose events are read.

### Gobjinst_GetAnimationSectionDelta

```c
s32 Gobjinst_GetAnimationSectionDelta(LevelActor *actor, s32 deltaIndex);
```

Reads an entry of an actor's animation delta table.

Behavior:

- Requests the actor's animation resource and returns the delta at the index, or -1 when unavailable.

Parameters:

- `actor`: Actor to read.
- `deltaIndex`: Entry of the delta table.

Returns: The delta, or -1.

### Gobjinst_ReturnUnusedAnimationStatus

```c
int Gobjinst_ReturnUnusedAnimationStatus(void);
```

Returns a fixed animation status.

Behavior:

- Returns a constant.

Returns: The constant.

### Gobjinst_ApplyHorizontalAnimationRootOffset

```c
void Gobjinst_ApplyHorizontalAnimationRootOffset(LevelActor *actor, CGameAnimateState_t *animation);
```

Moves an actor by the horizontal root offset of its animation.

Behavior:

- Samples the root track at time zero and at the current time, takes the x and z difference, rotates it by the yaw and scales it. It places the actor at that offset from its position through InstHdr_CopyActorPositionAndModel.

Parameters:

- `actor`: Actor to move.
- `animation`: Animation to sample.

### Gobjinst_SpawnAnimatedModelViewEffect

```c
void Gobjinst_SpawnAnimatedModelViewEffect(LevelActor *actor, Lookup *lookup);
```

Spawns the view effect of an animated model.

Behavior:

- When the view effect is on and the model flags 0x8000, it spawns effect group 148 at the actor's mid height and sizes it from the actor's radius and height.

Parameters:

- `actor`: Actor that owns the model.
- `lookup`: Lookup of the model resource.

### Gobjinst_DispatchAttachmentEffects

```c
void Gobjinst_DispatchAttachmentEffects(void *actor, void *modelPack, s32 attachmentMaskIndex, s32 boneMatrices);
```

Dispatches the attachment effects of a model part.

Behavior:

- Does nothing unless the actor's mask has the bit of the index. Otherwise passes the pack's attachment table and the bone matrices to Ghot_DispatchAttachmentEffects when the table has entries.

Parameters:

- `actor`: Actor that owns the attachments.
- `modelPack`: Model pack.
- `attachmentMaskIndex`: Bit index into the actor's mask.
- `boneMatrices`: Address of the bone matrices.

### Gobjinst_GetActorTypeEntry

```c
void *Gobjinst_GetActorTypeEntry(char *actorStorage);
```

Returns the type operations record of an actor.

Behavior:

- Returns 0 for definition kinds of 15 or more and for a player's own actor, the definition table for a player's second actor part, otherwise the record of g_actorTypeOperations.

Parameters:

- `actorStorage`: Actor to look up.

Returns: The record, possibly 0.

### Gobjinst_ApplyBoneTwistImpulse

```c
void Gobjinst_ApplyBoneTwistImpulse(s32 operationContext, Shared_PosePart *source,Matrix *body, s32 owner, s32 kind);
```

Twists one bone matrix of a chain about the impact axis.

Behavior:

- Does nothing for bone 0. Rotates the matrix about its own position by the twist curve value of the remaining step times the chain weight (5 counts as -2). The first chain bone also lowers the step.

Parameters:

- `operationContext`: Unused.
- `source`: Part twist state with axis, step and chain.
- `body`: Float matrix of the bone, changed in place.
- `owner`: Bone index.
- `kind`: Chain weight of the bone.

### Gobjinst_InterpolatePoseTranslation

```c
void Gobjinst_InterpolatePoseTranslation(void *outVector, f32 t, void *a, void *b);
```

Lerp a 3-component vector: out = a + t * (b - a).

Behavior:

- Writes start plus t times the difference for each component.

Parameters:

- `outVector`: Receives the result.
- `t`: Blend factor.
- `a`: Start translation.
- `b`: End translation.

### Gobjinst_InterpolatePoseRotation

```c
void Gobjinst_InterpolatePoseRotation(void *cQuatern, f32 t, void *a, void *b);
```

Lerp a 4-component vector: out = a + t * (b - a).

Behavior:

- Writes left plus t times the difference for each of the four components without normalizing.

Parameters:

- `cQuatern`: Receives the result.
- `t`: Blend factor.
- `a`: Start quaternion.
- `b`: End quaternion.

### Gobjinst_SampleBoneTranslation

```c
void Gobjinst_SampleBoneTranslation(void *poseTrack, s32 boneIndex, void *outTranslation);
```

Samples the translation of a bone for the current frame pair.

Behavior:

- A translation index of -1 returns the bone's initial position. Otherwise it blends the first and next translation frames by the frame blend.

Parameters:

- `poseTrack`: Animation frame selection.
- `boneIndex`: Bone to sample.
- `outTranslation`: Receives the translation.

### Gobjinst_SampleBoneRotation

```c
void Gobjinst_SampleBoneRotation(void *poseTrack, s32 boneIndex, CQuatern *outRotation);
```

Samples the rotation of a bone for the current frame pair.

Behavior:

- A rotation index of -1 returns the bone's initial orientation scaled to floats. Otherwise it blends the first and next rotation frames linearly by the frame blend.

Parameters:

- `poseTrack`: Animation frame selection.
- `boneIndex`: Bone to sample.
- `outRotation`: Receives the rotation.

### Gobjinst_SampleInterpolatedBoneRotation

```c
void Gobjinst_SampleInterpolatedBoneRotation(AnimInfo *animation, s32 boneIndex, CQuatern *rotationOut);
```

Samples the rotation of a bone along the quaternion arc.

Behavior:

- A rotation index of -1 returns the bone's initial orientation scaled to floats. Otherwise it interpolates the first and next rotation frames along the arc by the frame blend.

Parameters:

- `animation`: Animation frame selection.
- `boneIndex`: Bone to sample.
- `rotationOut`: Receives the rotation.

### Gobjinst_FloatToUnsignedFlaggedWord

```c
static inline s32 Gobjinst_FloatToUnsignedFlaggedWord(f32 value, f32 threshold);
```

Converts a float to a word, handling values beyond the signed range.

Behavior:

- Below the threshold returns the value truncated; otherwise truncates value minus threshold and sets the top bit.

Parameters:

- `value`: Value to convert.
- `threshold`: Two to the 31.

Returns: The converted word.

### Gobjinst_PackAffineMatrixWords

```c
void Gobjinst_PackAffineMatrixWords(f32 *src, FixedPointMatrix *dst);
```

Pointer hazard: Out of range or NaN elements can fault in a native port; convert at bit level there.

Packs the affine part of a pre-scaled float matrix into fixed point matrix words.

Behavior:

- Truncates the twelve elements outside the fourth column to words and splits them into the upper and lower halfword arrays, writing a fourth column of 0, 0, 0, 1.

Parameters:

- `src`: Float matrix already scaled by 65536.
- `dst`: Fixed point matrix.

Note: The direct float-to-integer casts are kept to match the ROM.

### GameObject_BuildQuaternionTranslationMatrix

```c
void GameObject_BuildQuaternionTranslationMatrix(f32 *m, f32 *q, f32 *t);
```

Builds a matrix from a quaternion and a translation.

Behavior:

- Fills the rotation part from the quaternion products, copies the translation into elements 12 to 14 and sets the last column to 0, 0, 0 and the homogeneous unit.

Parameters:

- `m`: Matrix to fill.
- `q`: Quaternion.
- `t`: Translation.

### GameObject_BuildLitActorResource

```c
void GameObject_BuildLitActorResource(void *levelActor, int **resourcePair);
```

Builds the lit model of an actor as the post-load step of its resource.

Behavior:

- Builds a lit model from the pair's model with the actor's bounds and pose matrices and makes it the first resource of the pair.

Parameters:

- `levelActor`: Actor to build for.
- `resourcePair`: Resource pair to update.

### InstHdr_CanActorReceiveInteraction

```c
s32 InstHdr_CanActorReceiveInteraction(InteractionActor *actor);
```

Tells whether an actor can take part in an interaction, by its definition kind and flags.

Behavior:

- Kind 11 refuses a linked player in local mode, else accepts; 8 accepts; 0 and 12 test definition flag 2 or 1; 2 needs actor flag 0x10000; 4, 5, 7, 10 need 0x2000 and 0x10000; 1 needs 0x2000 and an attachment without 0x10000. Kinds 2, 1, 4, 5, 7, 10 need actor kind 1.

Parameters:

- `actor`: Actor to test.

Returns: Nonzero when the interaction is allowed, otherwise 0.

### Gobjinst_GetActorHeight

```c
f32 Gobjinst_GetActorHeight(LevelActor *actor);
```

Returns an actor's height by its definition kind.

Behavior:

- Inactive kind 1 actors use the inactive height. Definition kind 11 players use their state height; kind 8 with flag 1 gives 122.88, kind 6 gives 102.4, other kinds read a definition field. Reads only.

Parameters:

- `actor`: Actor to read.

Returns: The height, or 0 for an unlisted kind.

### Gobjinst_GetActorRadius

```c
f32 Gobjinst_GetActorRadius(LevelActor *actor);
```

Returns an actor's collision radius by its definition kind.

Behavior:

- Active player actors use the player radius. A kind 2 shape in mode 2 uses the largest of width, height and depth times a scale, else its height. Other kinds read a definition field. Reads only.

Parameters:

- `actor`: Actor to read.

Returns: The radius, or 0 for an unlisted kind.

### Gobjinst_BuildTargetAimOrientation

```c
CQuatern Gobjinst_BuildTargetAimOrientation(char *actor, CVector3 point);
```

Builds the orientation that turns an actor's aim toward a target.

Behavior:

- Takes the kind 1 actor's aim and lock-on target, else +z, falling back to the nearest player to the point. Turns toward three quarters of the target's height seen from point, composed with the aim for kind 1. Writes g_turretAimSine.

Parameters:

- `actor`: Actor that aims, or 0.
- `point`: Origin of the aim.

Returns: The orientation, identity when there is no target.

### Gobjinst_BuildActorDirectionTilt

```c
CQuatern Gobjinst_BuildActorDirectionTilt(LevelActor *input);
```

Builds the tilt orientation from an actor's direction state.

Behavior:

- Takes the stored direction for states 1 to 3, else a fixed vertical one, and returns the rotation about up cross direction by the scaled angle between them. Writes g_turretAimSine.

Parameters:

- `input`: Actor direction input.

Returns: The tilt quaternion.

---

## Related

- Uses: [Include/Ai/player_layouts](../../../Include/Ai/player_layouts.md), [collision_sweep_views](../../../Include/Camera/collision_sweep_views.md), [actorresourceheader](../../../Include/Common/actorresourceheader.md), [animation_pool](../../../Include/Common/animation_pool.md), [game_player_and_menu_state](../../../Include/Common/game_player_and_menu_state.md), [level_actor](../../../Include/Common/level_actor.md), [object_instance_transform_and_render_views](../../../Include/Common/object_instance_transform_and_render_views.md), [output](../../../Include/Common/output.md), [probe](../../../Include/Common/probe.md), [shared_particleinstance](../../../Include/Common/shared_particleinstance.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [vector](../../../Include/Common/vector.md), [vector4f](../../../Include/Common/vector4f.md), [gobjinst_layouts](../../../Include/Engine/Instance/gobjinst_layouts.md), [material_color_and_fog_views](../../../Include/Render/material_color_and_fog_views.md), [player_controller_reset_views](../../../Include/Render/player_controller_reset_views.md), [contact_effect](../../../Include/System/contact_effect.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md), [compressed_motion](../Anim/compressed_motion.md), [Source/Engine/Cache/cache](../Cache/cache.md), [events](../events.md), [ghot](../ghot.md), [gregion](../gregion.md), [Source/Engine/session](../session.md)
- Used By: [frontend_address_symbols](../../../Include/Frontend/frontend_address_symbols.md), [frontend_symbols](../../../Include/frontend_symbols.md), [events](../events.md), [particle](../particle.md)
- Related Blobs: none
