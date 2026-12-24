<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Cinema/sequence.md) | [Up](../../../Home.md) | [Next](insthdr.md)

# gobjinst

Source: `Include/Engine/Instance/gobjinst.h`, `Source/Engine/Instance/gobjinst.c`

## Data

### struct BoneTwistAxis

```c
struct BoneTwistAxis
```

Twist axis of a bone.

Behavior:

- Holds the twist axis vector at offset 0x18.

### struct MenuPanelRoot

```c
struct MenuPanelRoot
```

Root record of a menu panel.

Behavior:

- Holds the panel resource and its size, the selected entry and its resource, and the window.

### struct ActorAnimationEventTable

```c
struct ActorAnimationEventTable
```

Animation event table of an actor.

Behavior:

- Holds the byte size of one record and the number of records, followed by the variable-stride model and event records.

### struct Table

```c
struct Table
```

Table of packed vertex deltas.

Behavior:

- Holds the delta count and the packed delta words that follow.

### struct ActorInstanceHeader

```c
struct ActorInstanceHeader
```

Header of an actor instance.

Behavior:

- Holds two leading words, the actor position and the remaining words of the header.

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

No docblock yet.

### struct Shared_PoseDefaultFrame

```c
struct Shared_PoseDefaultFrame
```

No docblock yet.

### struct Shared_PoseTrack

```c
struct Shared_PoseTrack
```

No docblock yet.

### struct Shared_PoseFlags

```c
struct Shared_PoseFlags
```

No docblock yet.

### struct DrawContext

```c
struct DrawContext
```

No docblock yet.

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
void GameObject_ApplyMaterialCurrents(NavActor *actor, struct ModelBlend *material, CVector3 *movement, s32 applyDirectionalCurrent);
```

Applies the push of the material under an actor to its movement.

Behavior:

- Blends the actor's current vector toward the material's current at a fixed rate and updates the actor's vertical push. A directional current adds to the movement vector. The y part either clears the vertical value or lifts it by the scaled current.

Parameters:

- `actor`: Actor whose current and vertical push are updated.
- `material`: Surface that supplies the current.
- `movement`: Movement vector that receives the push.
- `applyDirectionalCurrent`: Nonzero to add the directional current.

### GameObject_ResetActorMotion

```c
void GameObject_ResetActorMotion(void *levelActor);
```

Clears an actor's motion state.

Behavior:

- Resets the render indices, zeroes the second position and the motion angles, clears the attached, motion state and floor height fields, sets the motion index to -1 and points the floor direction up.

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

Spawns and initializes an actor with model, transforms, collision body, effects and default bounds.

Behavior:

- A new actor gets its model, transforms, collision body, effects and default bounds.

Parameters:

- `obj`: Object record to set up.

Returns: The initialized actor body.

### Gobjinst_ProbeActorMovement

```c
s32 Gobjinst_ProbeActorMovement(struct ActorInstanceHeader *actorState, CVector3 position, char **out);
```

Probes how many collisions a move would hit without keeping the move.

Behavior:

- Picks a collision query by the actor's state: player actors and active actors use the alternate query, grounded ones the portal mode query, and actors without the model flag the no-model query. It moves the actor with collision and restores its state afterward. The chosen query is returned through out when given.

Parameters:

- `actorState`: Actor to probe.
- `position`: Destination to move toward.
- `out`: Optional output for the query that was used.

Returns: The number of collisions.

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
void Gobjinst_InitializeActor(char *obj, s32 model, s32 kind, s32 surfaceType, void *info, s32 effect, s32 owner, f32 heading, CVector3 pos, s32 flags, CVector3 extent, CVector3 offset, s32 trailingUnused);
```

Fills a new actor record from a model, kind and placement data.

Behavior:

- Clears the model loaded flag. A model of -1 is looked up from the kind, and the call returns when it is missing. It resets the motion, sets the kind, model, definition, owner, yaw, position and flags, and sets the extent and offset. It sets up the animation timing and the resource key, and team-masked actors get the masked draw callback and default lighting.

Parameters:

- `obj`: Actor record to fill.
- `model`: Model index, or -1 to look it up from the kind.
- `kind`: Actor kind.
- `surfaceType`: Surface type id.
- `info`: Actor definition.
- `effect`: Effect id.
- `owner`: Owner reference.
- `heading`: Initial yaw.
- `pos`: Initial position.
- `flags`: Initial flags.
- `extent`: Extent vector.
- `offset`: Offset vector.
- `trailingUnused`: Unused.

### Gobjinst_ChooseAnimationVariant

```c
s32 Gobjinst_ChooseAnimationVariant(LevelActor *owner, s32 animationKind, s32 excludedEntry);
```

Chooses an animation entry of a kind, avoiding one entry.

Behavior:

- Requires a loaded model. It requests the actor's animation index resource, builds a weighted table of the entries that match the kind and are not the excluded one, and picks one. Returns -1 when nothing is available.

Parameters:

- `owner`: Actor to choose for.
- `animationKind`: Animation kind to match.
- `excludedEntry`: Entry to avoid, or -1.

Returns: The chosen entry, or -1.

### Gobjinst_LoadModel

```c
void Gobjinst_LoadModel(void *actorStorage, s32 *modelDirectory, s32 directoryBank, s32 extra);
```

Loads the animation data for an actor's model.

Behavior:

- Clears the resource handle, state and window and looks up the model's directory entry. It requests the model index resource and animation metadata and records the animation key. When a starting animation is given it sets it as pending and marks the animation changed.

Parameters:

- `actorStorage`: Actor to load for.
- `modelDirectory`: Directory of model resources.
- `directoryBank`: Directory bank to read from.
- `extra`: Animation index to start with.

### Gobjinst_UpdateActorRootDisplacement

```c
void Gobjinst_UpdateActorRootDisplacement(Actor36 *actor);
```

Advances an actor's root motion and moves it by the result.

Behavior:

- Skips actors without a loaded model and level mode 4 actors without flag 0x2000. It advances the root motion and puts the position back. For actors that are not players it moves by the root delta plus the stored displacement through the contact callback and updates movement triggers for kind 1. It then updates the ground rotation, and runs the update callback and bounding box transform when the model resource is available.

Parameters:

- `actor`: Actor to update.

### Gobjinst_UpdateActorGroundRotation

```c
void Gobjinst_UpdateActorGroundRotation(ActorModelLoadState *actor);
```

Blends an actor's rotation toward the ground orientation.

Behavior:

- For actors that are not flagged 1 and have a model, it builds the ground rotation quaternion, or the identity when the reset flag asks for it. Player actors approach it directly, and the rest interpolate at a limited blend rate.

Parameters:

- `actor`: Actor to update.

### Gobjinst_MoveActorWithContactCallback

```c
void Gobjinst_MoveActorWithContactCallback(char *actor, CVector3 *destination);
```

Moves an actor with collision and runs its contact callback.

Behavior:

- For actors with collision resources it moves with the collision info, clears the collision parameters for types 11020 to 11027, remembers the previous model on a change, dispatches link events for contacts, and calls the actor's callback with the info. Other actors are simply placed at the destination.

Parameters:

- `actor`: Actor to move.
- `destination`: Target position.

### Gobjinst_AdvanceActorRootMotion

```c
void Gobjinst_AdvanceActorRootMotion(void *actor);
```

Advances an actor's animation and applies the root movement it makes.

Behavior:

- In mode 4 it enables blending on idle tracks. It requests the animation resource, advances the root motion state, and turns the resulting translation by the actor's yaw into a position change scaled by the actor scale. Actors without a controller and with owner id 311 turn by the angle delta instead.

Parameters:

- `actor`: Actor to advance.

### Gobjinst_DispatchAnimationIntervalEvents

```c
void Gobjinst_DispatchAnimationIntervalEvents(char *obj, void *anim, f32 from, f32 to);
```

Fires the animation events whose time falls in an interval.

Behavior:

- Returns unless the actor has the event flag or the animation is its own. It selects an event mask by the actor type and walks the animation's event entries, delivering the contact effect for each event inside the interval that matches the mask.

Parameters:

- `obj`: Actor that owns the animation.
- `anim`: Animation whose events are scanned.
- `from`: Start of the interval.
- `to`: End of the interval.

### Gobjinst_BuildActorAimQuaternion

```c
CQuatern Gobjinst_BuildActorAimQuaternion(char *actor);
```

Builds the aim orientation of an actor.

Behavior:

- Player actors use the camera or controller orientation combined with the pitch. Other actors combine a yaw turn of the actor's yaw with its rotation by quaternion multiplication.

Parameters:

- `actor`: Actor to read.

Returns: The aim quaternion.

### Gobjinst_BuildAssistedAimQuaternion

```c
CQuatern Gobjinst_BuildAssistedAimQuaternion(char *actor, CVector3 point, CQuatern *assist, f32 cone);
```

Builds an aim quaternion toward a point with aim assist.

Behavior:

- Computes the direction to the point in the actor's aim frame. If the point lies within the cone it returns the turned orientation and stores the correction in assist. Otherwise it returns the plain aim and sets assist to the identity.

Parameters:

- `actor`: Actor that aims.
- `point`: Point to aim at.
- `assist`: Optional output for the assist correction.
- `cone`: Cone limit of the assist.

Returns: The aim quaternion.

### Gobjinst_ApplyImpactBoneTwist

```c
void Gobjinst_ApplyImpactBoneTwist(char *actor, ActorBoneTwistState *twistState, char *boneMatrix, CVector3 impactPosition, CVector3 impactDirection, s32 hitBoneIndex);
```

Records a twisting reaction of a bone to an impact.

Behavior:

- Does nothing when the twist state is 60 or already counts 23 or more. It finds the hit bone in the model, walks up to the first ancestor that allows a twist, and stores an axis built from the impact point and direction.

Parameters:

- `actor`: Actor that was hit.
- `twistState`: Twist state to update.
- `boneMatrix`: Bone matrices of the pose.
- `impactPosition`: Impact point.
- `impactDirection`: Impact direction.
- `hitBoneIndex`: Bone that was hit.

### Gobjinst_ApplyTimedMatrixWobble

```c
void Gobjinst_ApplyTimedMatrixWobble(s32 time, s32 flags, f32 *matrix);
```

Applies a time driven wobble rotation to a matrix.

Behavior:

- Derives a phase from the frame counter, the flags and the time and chooses an axis and angle by the mode in flags 0xC3. It rotates the matrix about its own origin by that angle.

Parameters:

- `time`: Time word that offsets the phase.
- `flags`: Mode and phase flags.
- `matrix`: Matrix to wobble.

### randVec

```c
static inline CVector3 randVec(void);
```

Builds a vector of three random whole numbers from 0 to 99.

Returns: The random vector.

### twistPart

```c
static inline void twistPart(Shared_PosePart *part, PoseMatrix cur, s32 n, s32 i);
```

Twists a bone matrix about the part's impact axis while the twist impulse plays, turning it around its own position. The first joint of the twist also counts the impulse down.

Parameters:

- `part`: Part that holds the twist axis and step.
- `cur`: Bone matrix, changed in place.
- `n`: Depth of the bone in the twisted chain, which scales the angle.
- `i`: Bone index. The root bone 0 is never twisted.

### trackPos

```c
static inline void trackPos(Shared_PoseTrack *t, s32 i, CVector3 *out);
```

Samples a joint's position from its track, or takes the default frame when the joint has no track.

Parameters:

- `t`: Pose track with its frame pair and blend.
- `i`: Joint index.
- `out`: Receives the position.

### trackRot

```c
static inline void trackRot(Shared_PoseTrack *t, s32 i, CQuatern *out, s32 slerp);
```

Samples a joint's rotation from its track, or takes the default frame when the joint has no track.

Parameters:

- `t`: Pose track with its frame pair and blend.
- `i`: Joint index.
- `out`: Receives the quaternion.
- `slerp`: Nonzero to interpolate along the arc, zero to blend the components.

### quatToMtx

```c
static inline void quatToMtx(PoseMatrix m, CQuatern *q, CVector3 *t);
```

Builds a matrix from a quaternion and a translation.

Parameters:

- `m`: Receives the matrix.
- `q`: Rotation.
- `t`: Translation.

### packMtx

```c
static inline void packMtx(u32 *out, PoseMatrix m);
```

Packs a scaled float matrix into the split fixed point layout of the display processor: whole halves first, then fractions.

Parameters:

- `out`: Receives sixteen words.
- `m`: Matrix whose elements are already scaled to 16.16.

### Gobjinst_BuildActorPose

```c
s32 Gobjinst_BuildActorPose(Shared_PoseActor *actor, void *modelPack, s32 model);
```

Builds an actor's pose matrices from its animation.

Behavior:

- Requests the animation and model resources, samples every bone's translation and rotation for the current frame pair, builds the matrices up the bone tree and stores them on the actor. It sets flag 0x200 on success and clears the handle on failure.

Parameters:

- `actor`: Actor to build for.
- `modelPack`: Model resource pack.
- `model`: Model data section.

Returns: Nonzero on success.

### Gobjinst_DrawVisibleCachedActor

```c
void Gobjinst_DrawVisibleCachedActor(SceneObject *object, struct GameplayCamera *camera);
```

Draws an actor through its cached display list.

Behavior:

- Returns for actors with no model or draw callback, and clears flag 0x200 for actors that are not flagged visible. Otherwise it requests the model resources, records the actor's draw callback output into a cached display list once and calls that list.

Parameters:

- `object`: Actor to draw.
- `camera`: Camera used to draw.

### Gobjinst_SpawnViewEffectForModel

```c
static inline void Gobjinst_SpawnViewEffectForModel(LevelActor *actor, Lookup *lookup);
```

Spawns the view effect of an actor and sizes it to the actor.

Behavior:

- A visible view effect appears on the actor with the actor's radius and height.

Parameters:

- `actor`: Actor that gets the effect.
- `lookup`: Lookup that names the model.

### spawn

```c
static inline void spawn(LevelActor *actor);
```

Spawns the view effect of an actor at a share of its height above its position.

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

Spawns the model view effect of an actor at a share of its height above its position.

Parameters:

- `actor`: Actor that owns the effect.

### Gobjinst_DrawTeamMaskedModel

```c
void Gobjinst_DrawTeamMaskedModel(LevelActor *actor, s32 unusedShadowContext, Lookup *params);
```

Draws an actor with the lit model of its team.

Behavior:

- Sets the actor's mask bit from its team, draws the shadow when asked, and requests the lit model resource paired with the actor's model. It draws the lit model, spawns the view effect when needed and unlocks the resource.

Parameters:

- `actor`: Actor to draw.
- `unusedShadowContext`: Shadow context.
- `params`: Draw settings with the model and draw flags.

### GameObject_DrawActorShadow

```c
void GameObject_DrawActorShadow(char *obj, s32 shadowContext, char *info);
```

Draws an actor's shadow.

Behavior:

- Returns for actors without a model, that cannot cast a shadow or are flagged 0x200000. A projected shadow is drawn through a ground matrix when flag 0x10000000 is set and the actor is above the ground. Otherwise a blob shadow is drawn at the shadow offset.

Parameters:

- `obj`: Actor to shadow.
- `shadowContext`: Shadow context.
- `info`: Draw settings that hold the shadow offset.

### GameObject_DrawBlobShadow

```c
void GameObject_DrawBlobShadow(struct LevelActor *actor, CVector3 *offset, s32 raised);
```

Draws a soft round shadow on the ground under an actor.

Behavior:

- Reserves a matrix, finds the ground height and sizes the blob by the actor's shadow radius, shrinking with height. It fades the alpha toward a target by half the difference each frame and draws an intensity mask.

Parameters:

- `actor`: Actor to shadow.
- `offset`: Offset of the blob from the actor.
- `raised`: Nonzero to draw the raised variant.

### Gobjinst_FindNearestBoneBounds

```c
s32 Gobjinst_FindNearestBoneBounds(char *obj, CVector3 point, Box70 *out);
```

Finds the bone box nearest to a point.

Behavior:

- Uses the pose matrices, or the previous ones when there are none, and returns 0 when neither exists. It scans the model's bone boxes for the nearest to the point, copies the best box to the output and sets its factor to 1 for player actors outside local mode.

Parameters:

- `obj`: Actor to search.
- `point`: Point to measure from.
- `out`: Receives the nearest box.

Returns: 1 when a box was found, otherwise 0.

### Gobjinst_DispatchActorTypeUpdate

```c
void Gobjinst_DispatchActorTypeUpdate(char *actor);
```

Calls the update handler of an actor's type.

Behavior:

- Looks up the type operation table entry from the definition kind, with a special entry for some kinds, and calls its callback with the actor's behavior flags. Actors flagged 0x08000000 also count the update.

Parameters:

- `actor`: Actor to update.

### Gobjinst_InitializePlacedActor

```c
void Gobjinst_InitializePlacedActor(void *actorStorage, LevelPlacedActorRecord *placement, s32 mode, s32 index);
```

Initializes an actor from its level placement record: resolves the actor definition and model records, scales the amount, looks up the saved state bit and hands everything to Gobjinst_InitializeActor.

Behavior:

- Resolves the actor definition and the optional model record, scales the placement amount and calls Gobjinst_InitializeActor with the placement's kind, variant, id, owner, position, flags and extent.

Parameters:

- `actorStorage`: Storage the actor is built in.
- `placement`: Level placement record.
- `mode`: Initialization mode.
- `index`: Placement index.

Note: Retail bug: the saved state bit lookup reads actor->flags from the actor storage before Gobjinst_InitializeActor has written it.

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

- Uses the actor rotation, replaced by the direction tilt while a cinema sequence is in its window. It combines the yaw and rotation, applies the scale, limits the position length to 20000, translates and swaps the up and forward axes.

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

Chooses a weighted animation kind among those that the actor has.

Behavior:

- Walks the list of kind and weight pairs ended by -1, keeps the kinds that have a usable variant outside the excluded one and picks one by weight.

Parameters:

- `actor`: Actor to choose for.
- `callback`: List of kind and weight pairs ended by -1.
- `excludedAnimation`: Entry to avoid.

Returns: The chosen kind.

### Gobjinst_BuildAnimatedPose

```c
s32 Gobjinst_BuildAnimatedPose(void *actorStorage, s32 resourceRequestMode);
```

Builds the pose of an animated actor.

Behavior:

- Does nothing without a loaded model. It requests the animation resource and the model pack and calls Gobjinst_BuildActorPose, then unlocks both.

Parameters:

- `actorStorage`: Actor to build for.
- `resourceRequestMode`: Selects how the resource is requested.

Returns: The result of the pose build.

### Gobjinst_RotatePoseMatrixBuffers

```c
void Gobjinst_RotatePoseMatrixBuffers(void *actorRenderState);
```

Moves the current pose buffer to the previous slot.

Behavior:

- Stores the pose matrices as the previous pose matrices, clears the current pointers and clears flag 0x200.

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

Draws an actor's model with a replaced projection matrix.

Behavior:

- Reserves a matrix, multiplies the transform with the camera's matrix, packs it as the projection, draws the model and restores the camera projection.

Parameters:

- `actor`: Actor to draw.
- `camera`: Camera used.
- `transform`: Projection transform.
- `layer`: Intensity layer value.

### Gobjinst_GetActorOffsetPositionAndModel

```c
void Gobjinst_GetActorOffsetPositionAndModel(char *actor, CVector3 offset, void *positionOut, s32 *modelOut);
```

Computes the world position of an offset from an actor.

Behavior:

- Player actors with a camera transform the mirrored offset through the camera. Other actors rotate the offset by the aim and add it to the position. The result and its model are written through InstHdr_CopyActorPositionAndModel.

Parameters:

- `actor`: Actor to offset from.
- `offset`: Local offset.
- `positionOut`: Receives the position.
- `modelOut`: Receives the model.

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

Tests whether the triangle under an actor leaves vertical clearance.

Behavior:

- Uses the actor's collision node, compares the heights of its edge points and checks the facing of the edge against the actor's angle.

Parameters:

- `actor`: Actor to test.

Returns: 1 when the clearance test passes, otherwise 0.

### Gobjinst_GetActorOffsetDefault

```c
float Gobjinst_GetActorOffsetDefault(void);
```

Return the global float at g_actorDefaultOffsetValue.

Behavior:

- Returns a constant.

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

Set or clear the attachment effect flag (bit two of the effect flags).

Behavior:

- Sets bit 2 when enabled is nonzero and clears it otherwise.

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

Requests the model variant of an animated actor.

Behavior:

- Returns null for a negative index. When the variant differs from the selected one it locates the variant in the model list and records it. It then requests the selected variant resource from the cache.

Parameters:

- `actor`: Actor that owns the resource.
- `variantIndex`: Variant to request.

Returns: The resource handle, or null when unavailable.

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

Dispatches the attachment effects of a model.

Behavior:

- Does nothing unless the actor's pack flag bit for the mask index is set. It reads the attachment table of the model pack and passes its entries with the bone matrices to Ghot_DispatchAttachmentEffects.

Parameters:

- `actor`: Actor that owns the attachments.
- `modelPack`: Model pack.
- `attachmentMaskIndex`: Bit index in the actor's flags.
- `boneMatrices`: Bone matrices.

### Gobjinst_GetActorTypeEntry

```c
void *Gobjinst_GetActorTypeEntry(char *actorStorage);
```

Returns the actor definition table when the actor is a player weapon.

Behavior:

- Returns null for kinds of 15 or more. For kind 11 it scans the players for one whose weapon is this actor and returns the definition table, otherwise null.

Parameters:

- `actorStorage`: Actor to test.

Returns: The definition table, or null.

### Gobjinst_ApplyBoneTwistImpulse

```c
void Gobjinst_ApplyBoneTwistImpulse(s32 operationContext, Shared_PosePart *source,BodyGobjinstApplyBoneTwistImpulse *body, s32 owner, s32 kind);
```

Applies a twist impulse from a source to a body matrix.

Behavior:

- Does nothing without an owner. It scales a strength by the source charges, reverses it for kind 5 and rotates the body matrix about the source position. It uses one charge when the source belongs to the owner.

Parameters:

- `operationContext`: Unused context word.
- `source`: Source of the impulse.
- `body`: Body matrix to rotate.
- `owner`: Owner reference.
- `kind`: Impulse kind.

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

Converts a float to a word: a value at or above the threshold is lowered by it and flagged with the top bit, which stores it as an unsigned integer.

Parameters:

- `value`: Value to convert.
- `threshold`: Two to the 31, the first value a signed word cannot hold.

Returns: The converted word.

### Gobjinst_PackAffineMatrixWords

```c
void Gobjinst_PackAffineMatrixWords(f32 *src, FixedPointMatrix *dst);
```

Packs a float matrix into the fixed-point matrix words.

Behavior:

- Converts each of the elements to a 16.16 value, with the unsigned threshold test for large values, and splits them into the upper integer and lower fraction halves of the destination.

Parameters:

- `src`: Float matrix.
- `dst`: Fixed-point matrix.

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

Builds the lit model of an actor and stores it in a resource pair.

Behavior:

- Builds a lit model from the pair's model with the actor's bounds and animation matrices and replaces the first resource of the pair with it.

Parameters:

- `levelActor`: Actor to build for.
- `resourcePair`: Resource pair to update.

### InstHdr_CanActorReceiveInteraction

```c
s32 InstHdr_CanActorReceiveInteraction(InteractionActor *actor);
```

Tells whether an actor can take part in an interaction, by the kind of its descriptor: some kinds always can, others test the descriptor flags, the actor flags or the flags of the attached link, and local play can refuse kind 11.

Behavior:

- Decides by the definition kind. Kind 11 refuses local linked player actors and accepts the rest. Kind 8 accepts. Kinds 0 and 12 test a definition flag. Kinds 2, 4, 5, 7 and 10 need a kind 1 actor with the right flags. Kind 1 tests the attached link.

Parameters:

- `actor`: Actor whose interaction descriptor is read.

Returns: Nonzero when the interaction is allowed, else 0.

### Gobjinst_GetActorHeight

```c
f32 Gobjinst_GetActorHeight(Actor_u1 *actor);
```

Returns an actor's height.

Behavior:

- Inactive kind 1 actors use the inactive height. Otherwise the height is read from the definition by its kind, with a fixed 122.88 for some kind 8 definitions, the player state height for local players, and zero for unknown kinds.

Parameters:

- `actor`: Actor to read.

Returns: The height.

### Gobjinst_GetActorRadius

```c
f32 Gobjinst_GetActorRadius(Actor_u1 *actor);
```

Returns an actor's radius.

Behavior:

- Reads the radius from the definition by its kind. An active player actor returns the player radius, and a mode 2 collision shape returns the larger of its width and height scaled. Unknown kinds return zero.

Parameters:

- `actor`: Actor to read.

Returns: The radius.

### Gobjinst_BuildTargetAimOrientation

```c
CQuatern Gobjinst_BuildTargetAimOrientation(char *actor, CVector3 point);
```

Builds the orientation that aims an actor at a point.

Behavior:

- For kind 1 actors it starts from the aim quaternion, uses the lock-on target when there is one, and computes the axis and angle to the point. It returns the turn combined with the aim, or the turn alone for other actors.

Parameters:

- `actor`: Actor that aims, may be null.
- `point`: Point to aim at.

Returns: The orientation.

### Gobjinst_BuildActorDirectionTilt

```c
CQuatern Gobjinst_BuildActorDirectionTilt(ActorDirectionTiltInput *input);
```

Builds the tilt orientation from an actor's direction state.

Behavior:

- Uses the input's state to pick the source of the direction, computes an axis and angle scaled by the aim angle constant and returns the quaternion of that rotation.

Parameters:

- `input`: Actor direction input.

Returns: The tilt quaternion.

---

## Related

- Uses: [collision_sweep_views](../../../Include/Camera/collision_sweep_views.md), [actorresourceheader](../../../Include/Common/actorresourceheader.md), [animation_pool](../../../Include/Common/animation_pool.md), [game_player_and_menu_state](../../../Include/Common/game_player_and_menu_state.md), [level_actor](../../../Include/Common/level_actor.md), [object_instance_transform_and_render_views](../../../Include/Common/object_instance_transform_and_render_views.md), [output](../../../Include/Common/output.md), [probe](../../../Include/Common/probe.md), [shared_particleinstance](../../../Include/Common/shared_particleinstance.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [vector](../../../Include/Common/vector.md), [vector4f](../../../Include/Common/vector4f.md), [gobjinst_layouts](../../../Include/Engine/Instance/gobjinst_layouts.md), [material_color_and_fog_views](../../../Include/Render/material_color_and_fog_views.md), [player_controller_reset_views](../../../Include/Render/player_controller_reset_views.md), [contact_effect](../../../Include/System/contact_effect.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md), [compressed_motion](../Anim/compressed_motion.md), [Source/Engine/Cache/cache](../Cache/cache.md), [events](../events.md), [ghot](../ghot.md), [gregion](../gregion.md), [Source/Engine/session](../session.md)
- Used By: [frontend_address_symbols](../../../Include/Frontend/frontend_address_symbols.md), [frontend_symbols](../../../Include/frontend_symbols.md), [events](../events.md), [particle](../particle.md)
- Related Blobs: none
