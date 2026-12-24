<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mattable.md) | [Up](../../Home.md) | [Next](ppdecom.md)

# particle

Source: `Include/Engine/particle.h`, `Source/Engine/particle.c`

## Data

### struct ParticleAttachmentState

```c
struct ParticleAttachmentState
```

Collision state of the actor a particle is attached to.

Behavior:

- Holds the current actor, the scene vector that starts at offset 8, the draw frame selector at offset 0x14, the mode byte, and the point, material, space and typed hit results with their positions, the surface hit kind, the direction and the hit point.

### struct ParticleActionPair

```c
struct ParticleActionPair
```

Effect action arguments.

Behavior:

- Holds the pair either as two words or as two signed halfword controls followed by a word. Effect arguments use the same two-word ABI.

### struct EmitterActionTable

```c
struct EmitterActionTable
```

Per-surface action table of an emitter model.

Behavior:

- Holds, for each of 14 surface kinds, the action parameters and the animation, effect and sound numbers.

### struct ParticleContactState

```c
struct ParticleContactState
```

Shared scratch record of the last particle contact.

Behavior:

- Holds where the contact happened, a second point that is the far end of a trail, and the surface normal.

## Functions

### particleCameraScale

```c
static inline f32 particleCameraScale(struct Shared_Particle *particle, f32 distFromCamera, struct GameplayCamera *camera);
```

Returns the size scale of a particle seen through a camera. A descriptor with flag 4 scales with distance, ramping between PARTICLE_DEPTH_RAMP_START and PARTICLE_DEPTH_RAMP_END (others use 1), then the result is corrected for the camera's vertical field of view against the 47.5 degree default.

Parameters:

- `particle`: Particle whose descriptor supplies the scaling.
- `distFromCamera`: Distance from the camera, at least 0.
- `camera`: Camera supplying the vertical field of view.

Returns: Scale factor for the particle's size. Particle_CameraScale is the out-of-line copy and Particle_BuildMatrix inlines it, as the release build did. What pins the text: the original's debug build. Its read-only data survives in the eu and eu-x ROMs (eu rom 0x14EF58, eu-x 0x143F58): this function's assert strings "DistFromCamera >= 0.0f", "pEffect" and "pCamera", in that order, then its float pool, one word per float literal the -O0 code loads: 16 16 2032 1 | 16 16 2032 1 | 16 2032 16 2032 | 0.001 | 1 | 47.5 4 47.5. This text compiled at -O0 gives exactly those bytes, strings included: the three asserts on entry, the clamp (MAX before the division, MIN with 1 outside, each macro evaluating its operand twice), a second statement that evaluates (distance - 16) / 2032 twice, the 0.001 factor, the else 1, and the field-of-view tail with its division by 4. The release units are built with -ffast-math (config.toml): only that flag turns these divisions into the ROM's reciprocal multiplies (1/2032, 0.25, 1/47.5) and its scale * (1/47.5) * (...) order. The second farness line has no reader: farness is not read after the lerp, and the release build deletes it after register allocation; its compare keeping the distance live until then is why the distance sits in $f5. Nothing in either build read it: the release keeps no trace of its value, its debug build adds no string or literal after it (so no assert or trace used it), its 2032 appears nowhere else in any ROM (no shared macro), and writing it into the distance instead (where the entry assert would cover it) makes gcc copy the argument where Particle_BuildMatrix inlines this function, which the ROM does not do.

Note: Retail dead code: the second farness assignment is never read, and the release build deletes it.

### Particle_FinishActorEffects

```c
void Particle_FinishActorEffects(Shared_Particle *actor);
```

Runs the end-of-life work of an effect particle before it is released.

Behavior:

- For types 1044 and 1069 the owning player's pending ammo reward is cleared, with type 1069 first granting the reward to an active player, and the player's effect reset flag is raised. It then stops the particle's sound and stops any looping sound slots 11 and 13 that the description defines.

Parameters:

- `actor`: Particle that is finishing.

### offset_x

```c
static inline f32 offset_x(Shared_Particle *actor);
```

Reads the sideways sprite offset of a particle. A particle that draws a model has none.

Parameters:

- `actor`: Particle to read.

Returns: The horizontal offset.

### offset_y

```c
static inline f32 offset_y(Shared_Particle *actor);
```

Reads the upward sprite offset of a particle. A particle that draws a model has none.

Parameters:

- `actor`: Particle to read.

Returns: The vertical offset.

### Particle_SpawnChildEffect

```c
void Particle_SpawnChildEffect(Shared_Particle *actor, s32 model, s32 spawnMode, s32 flags);
```

Spawns a child effect group at the particle's position.

Behavior:

- Aims along the particle velocity, or at zero when description flag 0x10 is set, and builds the facing quaternion. When the particle has an attachment offset it moves the spawn point by that offset transformed through the parent. It then spawns the effect group with the particle's owner and target and its inherited flags.

Parameters:

- `actor`: Particle that spawns the child.
- `model`: Effect to spawn.
- `spawnMode`: Spawn mode passed to the group.
- `flags`: Extra spawn flags combined with the particle's own.

### Particle_UpdateSineMotion

```c
void Particle_UpdateSineMotion(Shared_Particle *particle, f32 amplitudeScale);
```

Adds the sine wave wobble to a particle's velocity for one frame.

Behavior:

- Scales the amplitude by the fade-in progress and the caller's scale. For each enabled axis it removes last frame's sine offset from the velocity, advances the wave angle by its speed and adds the new offset along the axis. The side axes are built from the travel direction.

Parameters:

- `particle`: Particle to update.
- `amplitudeScale`: Multiplier on the wave amplitude.

### makeImpulse

```c
static inline void makeImpulse(CVector3 *input,f32 scale,CVector3 *out);
```

Scales a direction into an impulse.

Parameters:

- `input`: Direction.
- `scale`: Strength of the impulse.
- `out`: Receives the impulse.

### addImpulse

```c
static inline void addImpulse(CVector3 *v,CVector3 *impulse);
```

Adds an impulse to a velocity.

Parameters:

- `v`: Velocity, changed in place.
- `impulse`: Impulse to add.

### Particle_SteerSoundTrackingParticle

```c
void Particle_SteerSoundTrackingParticle(void *particle);
```

Steers a particle toward the nearest sound or tracking point.

Behavior:

- Turns the heading toward a target point by a blend rate through quaternions, and applies the description's acceleration along the new heading. The speed is clamped to the description's limit and the sine wobble is applied last.

Parameters:

- `particle`: Particle to steer.

### Particle_SteerHoming

```c
void Particle_SteerHoming(Shared_Particle *particle);
```

Steers a homing particle toward its target.

Behavior:

- Builds the direction to the target, turns the current heading toward it by a rate that depends on distance, applies the description's acceleration along the heading and clamps the speed to the limit. It may start a looping sound for the homing state. The sine wobble is applied last.

Parameters:

- `particle`: Particle to steer.

### Particle_SteerToward

```c
void Particle_SteerToward(Shared_Particle *particle, CVector3 *goal);
```

Steers a particle toward a goal point.

Behavior:

- Snaps to the goal when it is within 51.2 units. Otherwise it turns the heading toward the goal by a blend rate, adds the acceleration along the new heading, clamps the speed to the description's limit and applies the sine wobble.

Parameters:

- `particle`: Particle to steer.
- `goal`: Point to steer toward.

### is_group_a

```c
static inline s32 is_group_a(Shared_Particle *actor);
```

Tests whether a particle is of type 2, 86, 273 or 294, the first group of the collision report.

Parameters:

- `actor`: Particle to test.

Returns: 1 when it belongs to the group, otherwise 0.

### is_group_b

```c
static inline s32 is_group_b(Shared_Particle *actor);
```

Tests whether a particle is of type 5, 6, 7, 9, 17, 19, 26, 257 or 272, the second group of the collision report.

Parameters:

- `actor`: Particle to test.

Returns: 1 when it belongs to the group, otherwise 0.

### is_group_c

```c
static inline s32 is_group_c(Shared_Particle *actor);
```

Tests whether a particle is of type 8, 13 or 18, the third group of the collision report.

Parameters:

- `actor`: Particle to test.

Returns: 1 when it belongs to the group, otherwise 0.

### Particle_UpdateTargetedAcceleration

```c
void Particle_UpdateTargetedAcceleration(Shared_Particle *particle);
```

Applies a particle's acceleration, homing on its target when it has one.

Behavior:

- After the first frame, a particle with a target steers toward the target position. Otherwise it adds the description's acceleration along its direction and clamps the speed to the limit. The sine wobble is applied last.

Parameters:

- `particle`: Particle to update.

### Particle_UpdateTypedMotion

```c
void Particle_UpdateTypedMotion(Shared_Particle *particle);
```

Moves a particle according to its motion type.

Behavior:

- Steers by the particle type, turning some types toward a target through quaternion blends and accelerating the rest along their direction. The speed is clamped to the description's limit and the sine wobble is applied unless the particle flags 0x30000 are set.

Parameters:

- `particle`: Particle to update.

### Particle_DispatchOwnerContactLinks

```c
void Particle_DispatchOwnerContactLinks(Shared_Particle *actor);
```

Raises link events on the current actor when a particle touches it.

Behavior:

- Requires the current actor to be of kind 1. For a particle owned by a player-controlled actor, the three particle groups dispatch links 8, 4 and 16. Otherwise, for kind 1 or 4 definitions, they dispatch links 128, 64 and 256.

Parameters:

- `actor`: Particle that made contact.

### Particle_GetPlayerTargetDistanceSquared

```c
static inline f32 Particle_GetPlayerTargetDistanceSquared(Shared_Particle *particle, Player *player);
```

Squared distance from the particle to a player's position.

Behavior:

- The target is raised by half the player's height unless the particle is type 0x40F.

Parameters:

- `particle`: Particle that measures the distance.
- `player`: Player that is the target.

Returns: Squared distance to the target.

### Particle_Update

```c
void Particle_Update(Shared_Particle *particle);
```

Advances one particle by a frame.

Behavior:

- Does nothing while the particle's time is negative. It ages the particle, applies motion and growth, updates its colors and fade, moves it with collision and handles the contacts that result: material hits, actor hits and bounces. It releases the particle when its life ends and spawns trail segments for particles that leave a trail.

Parameters:

- `particle`: Particle to update.

### Particle_HandleInitialMaterialContact

```c
void Particle_HandleInitialMaterialContact(Shared_Particle *particle);
```

Handles a particle's first wall contact.

Behavior:

- Skips the effects when the particle flag 0x400 is set and the description flag 0x800 is set. Otherwise it reads the surface kind under the contact, spawns the surface's particle, contact effect and sound, scales the spin by the ground friction and sets flag 0x400. A wall behavior of 1 releases the particle.

Parameters:

- `particle`: Particle that hit the wall.

### Particle_HandleTypedContact

```c
void Particle_HandleTypedContact(Shared_Particle *particle);
```

Handles a particle contact that carries a contact mode.

Behavior:

- Maps the global contact mode to a surface kind, spawns the surface's particle, contact effect and sound at the tertiary contact point, and sets flag 0x200. Description flag 0x20000 releases the particle.

Parameters:

- `particle`: Particle that made contact.

### Particle_HandleSelectedSurfaceContact

```c
void Particle_HandleSelectedSurfaceContact(Shared_Particle *particle);
```

Handles a particle's ground contact with a surface choice.

Behavior:

- Reads the surface kind from the polygon, the slope variant when the slope flag is set, and spawns the surface's particle, contact effect and sound. It scales the spin by the ground friction and sets flag 0x200. A ground behavior of 1 releases the particle.

Parameters:

- `particle`: Particle that hit the ground.

### Particle_HandleMaterialContact

```c
void Particle_HandleMaterialContact(Shared_Particle *particle);
```

Handles a particle's ground contact.

Behavior:

- Reads the surface kind under the contact and spawns that surface's particle, contact effect and sound. It scales the spin by the ground friction and sets flag 0x200. A ground behavior of 1 releases the particle.

Parameters:

- `particle`: Particle that hit the ground.

### attachParticle

```c
static __inline__ void attachParticle(Shared_Particle *particle, f32 *transform, s32 action);
```

Fixes a particle to the actor it struck by storing its position and direction in the space of the struck bone.

Parameters:

- `particle`: Particle to attach.
- `transform`: Transform of the bone, or null to read the actor's own matrix.
- `action`: Surface action. Action 2 makes type 86 move against its direction.

### Particle_DispatchSurfaceContact

```c
static inline void Particle_DispatchSurfaceContact(Shared_Particle *actor);
```

Runs the surface contact event of a particle: its contact effect, its child particle and its sound, each when the descriptor names one.

Parameters:

- `actor`: Particle that touched a surface.

### Particle_HitTarget

```c
void Particle_HitTarget(void *particle);
```

Handles a particle hitting an actor.

Behavior:

- Picks the behavior mode from the wall or instance setting and works out the impact slot of the current actor. It then fires the matching contact effect, child effect and sound, attaches the particle to the hit actor when the impact asks for it, and releases the particle when the mode is 1 or the effect flags say so.

Parameters:

- `particle`: Particle that hit an actor.

### Particle_ApplyImpactResponse

```c
void Particle_ApplyImpactResponse(Shared_Particle *particle);
```

Applies the response of a particle that hit the current actor.

Behavior:

- Looks up the impact slot of the actor and picks the surface or default event slot. It delivers the contact effect, spawns the child effect and plays the sound for that slot. Local controlled hits take a separate event path. Particles with flags 0x30000 are kept, and others with wall behavior 1 are released.

Parameters:

- `particle`: Particle that hit the actor.

### Particle_ParentTransform

```c
f32 *Particle_ParentTransform(Shared_Particle *particle, GameplayCamera *camera);
```

Returns the matrix that orients a particle for its alignment space.

Behavior:

- Travel alignment builds a direction matrix from the particle direction. The billboard spaces return the camera's face-screen matrices and fail with null when there is no camera. Floor alignments build matrices from the polygon height or slope, and edge alignments from the triangle edge angle. Other spaces return null.

Parameters:

- `particle`: Particle to orient.
- `camera`: Camera used for billboards, may be null.

Returns: A matrix, or null when the space needs none.

### Particle_Attach

```c
void Particle_Attach(Shared_Particle *particle, CVector3 *outPosition, CVector3 *outDirection);
```

Computes the particle's current position and direction, following its attached actor.

Behavior:

- For a particle with the attached flag it selects the transform of the target, from the type specific bone or the owner, and transforms the stored attachment position into the world. The result is written to the particle position and to the optional outputs.

Parameters:

- `particle`: Particle to resolve.
- `outPosition`: Optional output for the world position.
- `outDirection`: Optional output for the direction.

### Particle_BuildMatrix

```c
void Particle_BuildMatrix(Shared_Particle *particle, FixedPointMatrix *out, GameplayCamera *camera, f32 depth);
```

Builds the fixed-point draw matrix of a particle.

Behavior:

- Combines the particle's orientation from its alignment space with its spin, size and offset. It adds the wobble and quiver effects, resting-on-floor lift, and camera depth scaling. The final matrix is clamped to the fixed-point range and converted.

Parameters:

- `particle`: Particle to build.
- `out`: Receives the fixed-point matrix.
- `camera`: Camera used for billboard alignment, may be null.
- `depth`: Distance from the camera.

### Particle_DrawGroundShadow

```c
void Particle_DrawGroundShadow(Shared_Particle *actor, GameplayCamera *view);
```

Draws a shadow blob of a particle on the ground below it.

Behavior:

- Reserves a matrix, finds the floor under the particle and returns early when there is none. It fades the shadow by the height and the particle's health, orients it to the slope and draws it as an intensity mask in two-cycle mode.

Parameters:

- `actor`: Particle that casts the shadow.
- `view`: Camera used to draw.

### Particle_DrawModel

```c
void Particle_DrawModel(Shared_Particle *particle, GameplayCamera *view);
```

Queues the model of a model particle.

Behavior:

- Reuses the particle's matrix in weapon view, or builds a fresh one from the camera depth. It requests the model resource from the cache, queues the model instance with the particle's lighting and unlocks the resource.

Parameters:

- `particle`: Particle with a model.
- `view`: Camera used to draw.

### Particle_IsSpriteOccluded

```c
static inline s32 Particle_IsSpriteOccluded(Shared_Particle *particle, GameplayCamera *view);
```

Tests whether geometry hides a particle from a view by moving a probe from the camera to the particle.

Parameters:

- `particle`: Particle to test.
- `view`: View that looks at it.

Returns: Nonzero when something is in the way.

### Particle_GetSpriteViewMode

```c
static inline s32 Particle_GetSpriteViewMode(Shared_Particle *particle);
```

Chooses the view mode of a particle whose descriptor has flag 0x2000000.

Parameters:

- `particle`: Particle to draw.

Returns: 2 when the particle has flag 2, 1 for others in sprite view mode 2, otherwise 0.

### Particle_GetNonnegativeScaledSpriteSize

```c
static inline s32 Particle_GetNonnegativeScaledSpriteSize(f32 value, f32 div);
```

Divides a sprite size by a view scale and keeps it from going negative.

Parameters:

- `value`: Sprite size.
- `div`: Divisor of the view.

Returns: The scaled size, or 0 for a negative one.

### Particle_DrawSprite

```c
void Particle_DrawSprite(Shared_Particle *particle, GameplayCamera *view);
```

Draws a particle as a camera-facing textured sprite.

Behavior:

- Picks the texture frame from the animation, time and mode, and sets the combine, environment and primitive colors with the particle alpha and fade. It places the quad from the particle matrix and draws two triangles, optionally shifting the texture coordinates.

Parameters:

- `particle`: Particle to draw.
- `view`: Camera used to draw.

### Particle_RecycleReleasedEffects

```c
void Particle_RecycleReleasedEffects(EffectSystem *recycleSystem);
```

Moves released effects back to the free list.

Behavior:

- Walks the three effect lists. Each effect no longer flagged active is cleared, removed from its list and group list and prepended to the free list.

Parameters:

- `recycleSystem`: Effect system to clean.

### effect_spawn_random_count

```c
static inline s32 effect_spawn_random_count(s32 range);
```

Picks a random count from zero up to a limit.

Parameters:

- `range`: Highest count.

Returns: The count, or 0 when the limit is zero.

### effect_spawn_find_owned

```c
static inline Shared_Particle *effect_spawn_find_owned(IntrusiveList *list, void *ownerId, Shared_ParticleDesc *entry);
```

Finds a live effect of an owner.

Parameters:

- `list`: Effect list to search.
- `ownerId`: Address that identifies the owner.
- `entry`: Descriptor to match, or null to accept any.

Returns: The effect, or null when there is none.

### effect_spawn_allocate

```c
static inline Shared_Particle *effect_spawn_allocate(EffectSystem *sys, u8 index);
```

Takes a free particle for a priority list. When none is free it releases the last particle of the first list, up to its own, that has one.

Parameters:

- `sys`: Effect system.
- `index`: Priority list that receives the particle.

Returns: The particle, or null when none could be freed.

### effect_spawn_aim

```c
static inline void effect_spawn_aim(Shared_Particle *effect, EffectTarget *aimTarget, CVector3 *vel, s32 sourceType);
```

Aims a new effect at its target and fixes it to the target's bone when the target names one.

Parameters:

- `effect`: Effect to aim.
- `aimTarget`: Target with its position, team and matrix index.
- `vel`: Receives the velocity.
- `sourceType`: Type of the source that spawned the effect.

### Particle_SpawnEffectGroup

```c
s32 Particle_SpawnEffectGroup(EffectSystem *sys, void *source, void *owner, s32 *refCount, s32 followTarget, s32 kind, CVector3 inheritedVelocity, CQuatern rotation, CVector3 pos, CVector3 *aim, s32 requestedMode, s32 spawnFlags);
```

Spawns every particle of an effect group.

Behavior:

- Resolves the group's description from the kind, picks the count and spawn mode, and allocates that many particles. Each new particle gets its position, velocity, rotation, size, colors, life and timing from the description with random spread, aimed at the optional aim point. It attaches ribbons, lights and sounds and registers the owner reference.

Parameters:

- `sys`: Effect system that receives the particles.
- `source`: Particle or actor that triggers the group.
- `owner`: Owner of the effects.
- `refCount`: Optional owner reference counter to bump.
- `followTarget`: Target the particles follow.
- `kind`: Effect group id.
- `inheritedVelocity`: Velocity added to each particle.
- `rotation`: Facing of the group.
- `pos`: Spawn position.
- `aim`: Optional aim point.
- `requestedMode`: Requested spawn mode.
- `spawnFlags`: Flags merged into each particle.

Returns: The number of particles spawned.

### Particle_MarkCrowdedActor

```c
void Particle_MarkCrowdedActor(s32 particleContext, Shared_Particle *actor, Shared_Particle **others, s32 count);
```

Marks an effect for removal when another body is crowding it.

Behavior:

- Sets the actor's life to 1 when any live kind 1 object or any other player is within 256 units of it. It also does so when another effect of type 12 or 34 is within 512 units.

Parameters:

- `particleContext`: Unused context word.
- `actor`: Effect to test.
- `others`: Other effects in the batch.
- `count`: Number of others.

### Particle_Free

```c
static __inline__ void Particle_Free(EffectSystem *world, Shared_Particle *p);
```

Frees a particle: runs its end effects, returns its swooshes and light, drops its owner's count and moves it to the free list.

Parameters:

- `world`: Effect system.
- `p`: Particle to free.

### Particle_UpdateSystem

```c
void Particle_UpdateSystem(EffectSystem *world);
```

Updates every effect list of a system for one frame.

Behavior:

- Steps each list's particles, collecting the ones that collide and the ones that moved. It runs contact handling and nearby-object marking on them, applies the per-type events for effect types such as 12 and 34, and saves and restores the frame time around the pass.

Parameters:

- `world`: Effect system to update.

### Particle_DrawRenderList

```c
void Particle_DrawRenderList(EffectSystem *world, GameplayCamera *view);
```

Draws every particle in the world's group list: culls each against the view clip bounds and frustum, builds missing matrices, draws the model or sprite plus ground shadow and queues ribbon samples.

Behavior:

- Culls each particle against the view clip bounds and frustum, builds missing matrices, draws the model or sprite plus the ground shadow, and queues ribbon samples. The render state is set before the loop and restored after it.

Parameters:

- `world`: The effect system whose group list is drawn.
- `view`: The gameplay camera that supplies the clip bounds and planes.

### Particle_ReleaseOwnerEmitters

```c
void Particle_ReleaseOwnerEmitters(EffectSystem *world, s32 owner);
```

Releases all emitter effects of an owner with their end effects.

Behavior:

- Walks list 1 for type 1054 effects flagged active and owned by the owner. Each clears its flag, plays the end contact effect, child effect and sound, and is released. If any were released it plays the flat sound 2330 twice.

Parameters:

- `world`: Effect system to search.
- `owner`: Owner address to match.

### Particle_RetireOwnedActors

```c
void Particle_RetireOwnedActors(EffectSystem *world, void *owner);
```

Retires every emitter effect attached to a target.

Behavior:

- Walks list 1 for type 1054 or 1007 effects flagged active whose target is the owner. Each plays its end contact effect, child effect and sound and is then released to the free list.

Parameters:

- `world`: Effect system to search.
- `owner`: Target to match.

### Particle_HasKindOneEntry

```c
s32 Particle_HasKindOneEntry(Shared_ParticleInstance *obj);
```

Tests whether a particle type is listed as a kind 1 weapon effect.

Behavior:

- Searches the first and second effect slots of all 22 weapon infos for an entry with the particle's type and kind 1.

Parameters:

- `obj`: Particle instance to test.

Returns: 1 when found, otherwise 0.

### Particle_HasKindZeroEntry

```c
s32 Particle_HasKindZeroEntry(Shared_ParticleInstance *obj);
```

Tests whether a particle type is a kind 0 weapon effect.

Behavior:

- Returns 1 for type 1063. Otherwise it searches the first and second effect slots of all 22 weapon infos for an entry with the particle's type and kind 0.

Parameters:

- `obj`: Particle instance to test.

Returns: 1 when found, otherwise 0.

### Particle_HasKindTwoEntry

```c
s32 Particle_HasKindTwoEntry(Shared_ParticleInstance *obj);
```

Tests whether a particle type is listed as a kind 2 weapon effect.

Behavior:

- Searches the first and second effect slots of all 22 weapon infos for an entry with the particle's type and kind 2.

Parameters:

- `obj`: Particle instance to test.

Returns: 1 when found, otherwise 0.

### Particle_HandlePlayerContact

```c
void Particle_HandlePlayerContact(Shared_Particle *particle, Player *player);
```

Handles a particle reaching a player.

Behavior:

- Type 1039 plays a sound, starts a damage timer, starts event clips and sets the player's glow. Then it delivers the contact effect, child effect and sound of the surface event slot, and releases the particle and stops its sound.

Parameters:

- `particle`: Particle that touched the player.
- `player`: Player touched.

### Particle_EncodeRenderLayer

```c
void Particle_EncodeRenderLayer(Shared_Particle *actor, s32 *renderFlags);
```

Ors the particle's render layer into the top bits of a flag word.

Behavior:

- Computes the layer as in Particle_GetRenderLayer and shifts it into bits 30 and 31.

Parameters:

- `actor`: Particle to read.
- `renderFlags`: Flag word to update.

### Particle_GetLastSpawnedEffect

```c
int Particle_GetLastSpawnedEffect(struct EffectSystem *effectSystem);
```

Return the word.

Behavior:

- Returns the system's last pointer as a word.

Parameters:

- `effectSystem`: Effect system to read.

Returns: The last spawned effect address.

### Particle_ReleaseOwnerListOneEffects

```c
void Particle_ReleaseOwnerListOneEffects(struct EffectSystem *effectSystem, s32 ownerAddress);
```

Releases an owner's list 1 effects.

Behavior:

- Walks list 1 for type 1054 or 1007 effects that are active, not flagged 0x800 and owned by the owner. Each is finished, has its ribbons and light detached, drops the owner's reference count, and returns to the free list.

Parameters:

- `effectSystem`: Effect system to search.
- `ownerAddress`: Owner address to match.

### Particle_CountOwnerListOneEffects

```c
s32 Particle_CountOwnerListOneEffects(struct EffectSystem *effectSystem, s32 ownerAddress);
```

Counts an owner's list 1 effects.

Behavior:

- Counts the type 1007 and 1054 effects in list 1 whose owner matches.

Parameters:

- `effectSystem`: Effect system to search.
- `ownerAddress`: Owner address to match.

Returns: The number of effects found.

### Particle_ReleaseOwnerListTwoEffects

```c
void Particle_ReleaseOwnerListTwoEffects(struct EffectSystem *effectSystem, s32 ownerAddress);
```

Releases an owner's list 2 effects.

Behavior:

- Walks list 2 for type 1044 or 1069 effects owned by the owner that are active and not flagged 0x800. Each is finished, has its ribbons and light detached, drops the owner's reference count and returns to the free list.

Parameters:

- `effectSystem`: Effect system to search.
- `ownerAddress`: Owner address to match.

### Particle_GetEffectResource

```c
int Particle_GetEffectResource(void *particle);
```

Returns the owner of an effect particle.

Behavior:

- Returns the owner word of the particle.

Parameters:

- `particle`: Effect particle.

Returns: The owner address.

### Particle_GetRenderLayer

```c
s32 Particle_GetRenderLayer(void *particle);
```

Returns the render layer of a particle.

Behavior:

- Layer 0 unless description flag 0x02000000 is set. Then it is 2 for a particle with flag 2, or 1 when the blood setting is 2.

Parameters:

- `particle`: Particle to read.

Returns: The render layer, 0 to 2.

### Particle_InitializeObjectLinks

```c
void Particle_InitializeObjectLinks(void *particleStorage);
```

Initializes a particle record's object links.

Behavior:

- Points the instance at the shared particle definition, sets its kind to 2 and clears the flags, sound and list pointers.

Parameters:

- `particleStorage`: Particle record to initialize.

### Particle_ReleaseObjectAndSound

```c
void Particle_ReleaseObjectAndSound(void *object);
```

Releases a particle and stops its sound.

Behavior:

- Releases the particle through the main effect system and stops its sound.

Parameters:

- `object`: Particle to release.

### Particle_SpawnAtSharedContactPoint

```c
void Particle_SpawnAtSharedContactPoint(Shared_Particle *source, s32 kind);
```

Spawns an effect group at the shared primary contact point, facing along the source velocity or the zero vector when the source description sets flag 0x10.

Behavior:

- Aims along the source velocity, or at zero when description flag 0x10 is set, and spawns the group at the primary contact position with the contact mode and the source's flags.

Parameters:

- `source`: The particle that owns the spawned effect.
- `kind`: The effect kind to spawn.

### Particle_SpawnWithModeMinusThree

```c
void Particle_SpawnWithModeMinusThree(Shared_Particle *source, s32 kind);
```

Spawns an effect group at the secondary contact point with spawn mode -3.

Behavior:

- Aims along the source velocity, or at zero when description flag 0x10 is set, and spawns the group at the secondary contact position.

Parameters:

- `source`: Particle that owns the spawned effect.
- `kind`: Effect group to spawn.

### Particle_SpawnWithModeMinusTwo

```c
void Particle_SpawnWithModeMinusTwo(Shared_Particle *source, s32 kind);
```

Spawns an effect group at the secondary contact point with spawn mode -2.

Behavior:

- Aims along the source velocity, or at zero when description flag 0x10 is set, and spawns the group at the secondary contact position.

Parameters:

- `source`: Particle that owns the spawned effect.
- `kind`: Effect group to spawn.

### Particle_SpawnWithModeMinusFive

```c
void Particle_SpawnWithModeMinusFive(Shared_Particle *source, s32 kind);
```

Spawns an effect group at the tertiary contact point with spawn mode -5.

Behavior:

- Aims along the source velocity, or at zero when description flag 0x10 is set, and spawns the group at the tertiary contact position.

Parameters:

- `source`: Particle that owns the spawned effect.
- `kind`: Effect group to spawn.

### Particle_InitializeAttachmentsAndSound

```c
void Particle_InitializeAttachmentsAndSound(Shared_Particle *actor, Shared_ParticleDesc *parameters);
```

Sets up the ribbon, light and sound of a new particle.

Behavior:

- Resolves the attachment, attaches the ribbon when the description names one, allocates a world light when it names one, and plays the description's sound. Types 34, 95 and 96 use an attached looping sound and others a positional sound. Particles with flag 0x200000 play no sound.

Parameters:

- `actor`: Particle to set up.
- `parameters`: Description that names the ribbon, light and sound.

### Particle_ReleaseAttachments

```c
void Particle_ReleaseAttachments(Shared_Particle *particle);
```

Releases a particle's ribbon and light.

Behavior:

- Detaches the ribbon swooshes after updating the matrix when it has any, and releases the dynamic light handle.

Parameters:

- `particle`: Particle to detach.

### Particle_ApplyDirectionalAcceleration

```c
void Particle_ApplyDirectionalAcceleration(Shared_Particle *particle);
```

Applies the description's acceleration along the particle direction.

Behavior:

- Adds the acceleration times the direction to the velocity and clamps the speed to the description's limit.

Parameters:

- `particle`: Particle to accelerate.

### Particle_FlagKind86ModeTwo

```c
void Particle_FlagKind86ModeTwo(void *particle, s32 mode);
```

Flags a type 86 particle spawned in mode 2.

Behavior:

- Sets flag 0x04000000 when the type is 86 and the mode is 2.

Parameters:

- `particle`: Particle to test.
- `mode`: Spawn mode.

### Particle_CaptureSharedTrailState

```c
void Particle_CaptureSharedTrailState(void *particle);
```

Copies the shared trail state into a particle.

Behavior:

- Sets flag 0x20000 and copies the current actor position and particle velocity into the particle.

Parameters:

- `particle`: Particle to update.

### Particle_AttachToCurrentTarget

```c
void Particle_AttachToCurrentTarget(void *particle, f32 *attachmentMatrix, s32 attachmentMode);
```

Attaches a particle to the current actor at the contact point.

Behavior:

- Inverts the attachment matrix, or the actor's animation matrix when none is given. It stores the contact point in the actor's local space and the normalized contact direction as velocity. It records the target, sets the attached flag and flags a type 86 particle in mode 2.

Parameters:

- `particle`: Particle to attach.
- `attachmentMatrix`: Optional bone matrix to attach to.
- `attachmentMode`: Attachment mode.

### Particle_MapEventTenToZero

```c
s32 Particle_MapEventTenToZero(s32 eventId);
```

Return eventId, but treat the sentinel value 0xA as 0.

Behavior:

- Returns 0 for 10 and any other id unchanged.

Parameters:

- `eventId`: Event slot id.

Returns: The mapped slot.

### Particle_DispatchActorContactEvents

```c
void Particle_DispatchActorContactEvents(Shared_Particle *actor);
```

Fires the end-of-life contact events of a particle.

Behavior:

- Picks event slot 12 when the surface flag is set, otherwise 10. It delivers the slot's contact effect, spawns its child effect and plays its sound at the particle position.

Parameters:

- `actor`: Particle whose events fire.

### Particle_DispatchSpatialContactEvents

```c
void Particle_DispatchSpatialContactEvents(Shared_Particle *particle);
```

Fires the spatial contact events of a particle.

Behavior:

- Picks event slot 13 when the surface flag is set, otherwise 11. It delivers the slot's contact effect, spawns its child effect and plays its sound at the particle position.

Parameters:

- `particle`: Particle whose events fire.

### Particle_DispatchParticleContactEvents

```c
void Particle_DispatchParticleContactEvents(Shared_Particle *particle);
```

Fires the particle contact events of a particle.

Behavior:

- Picks event slot 12 when the surface flag is set, otherwise 10. It delivers the slot's contact effect, spawns its child effect and plays its sound at the particle position.

Parameters:

- `particle`: Particle whose events fire.

### Particle_HasSurfaceFlag

```c
int Particle_HasSurfaceFlag(Shared_Particle *particle);
```

Tests the surface flag of a particle.

Behavior:

- Returns bit 2 of the particle flags.

Parameters:

- `particle`: Particle to test.

Returns: 1 when the flag is set, otherwise 0.

### Particle_ReturnZero

```c
int Particle_ReturnZero(void);
```

Returns zero.

Behavior:

- Always returns 0.

Returns: Zero.

### Particle_CameraScale

```c
f32 Particle_CameraScale(Shared_Particle *particle, f32 distFromCamera, GameplayCamera *camera);
```

Returns the camera dependent scale of a particle.

Behavior:

- Forwards to the particle camera scale helper.

Parameters:

- `particle`: Particle to scale.
- `distFromCamera`: Distance from the camera.
- `camera`: Camera used.

Returns: The scale.

### Particle_UpdateMatrix

```c
void Particle_UpdateMatrix(Shared_Particle *particle);
```

Rebuilds a particle's draw matrix.

Behavior:

- In weapon view mode it uses the camera and the particle's depth. Otherwise it builds without a camera. The matrix goes into the current lighting buffer slot and flag 0x100000 is set.

Parameters:

- `particle`: Particle to update.

### Particle_SpawnInterpolatedTrail

```c
void Particle_SpawnInterpolatedTrail(Shared_Particle *actor);
```

Spawns trail effects between a particle's previous and current position.

Behavior:

- Does nothing when the description's trail segment count is not positive. Otherwise it spawns one effect group of the particle's type at each of the evenly spaced points along the path since the previous position.

Parameters:

- `actor`: Particle that leaves the trail.

### Particle_PlayAttachedSound

```c
void Particle_PlayAttachedSound(void *soundParticle, s32 soundId);
```

Plays a looping sound that follows a particle.

Behavior:

- Keeps the current sound when it is the same id and still valid. Otherwise it stops the old sound and starts a spatial sound at the particle position.

Parameters:

- `soundParticle`: Particle that owns the sound.
- `soundId`: Sound to play.

### Particle_StopSound

```c
void Particle_StopSound(void *a);
```

Stops the sound attached to a particle.

Behavior:

- Stops the sound node in the global voice pool and clears the pointer when one is set.

Parameters:

- `a`: Particle whose sound stops.

### Particle_AllocPoolNode

```c
Shared_Particle *Particle_AllocPoolNode(EffectSystem *owner, s32 index);
```

Takes a particle from the free list and puts it on an effect list.

Behavior:

- When the free list is empty it releases the tail of the first non-empty list up to the given index. It then moves the head of the free list to the front of the chosen list with the active flag, or returns null when nothing is free.

Parameters:

- `owner`: Effect system to allocate from.
- `index`: List index, only the low byte is used.

Returns: The particle, or null when none is free.

### Particle_Release

```c
void Particle_Release(EffectSystem *owner, Shared_Particle *releasedEffect);
```

Returns an active particle to the free list.

Behavior:

- Does nothing unless the particle is active and not flagged 0x800. It finishes the effects, detaches ribbons and the light, drops the owner reference, clears the flags and moves it from its list to the free list and out of the group list.

Parameters:

- `owner`: Effect system that owns the particle.
- `releasedEffect`: Particle to release.

### Particle_ReleaseFirstHandle

```c
void Particle_ReleaseFirstHandle(char *obj, unsigned char count);
```

Releases the last particle of the first non-empty list.

Behavior:

- Scans the lists from 0 up to count and releases the tail of the first list that has one.

Parameters:

- `obj`: Effect system.
- `count`: Highest list index to scan.

### Particle_FindOwnerEntry

```c
void *Particle_FindOwnerEntry(EffectSystem *effectSystem, s32 ownerId, Shared_ParticleDesc *effectEntry);
```

Finds a particle of an owner in the system.

Behavior:

- Walks the list selected by the description. With a description it returns the first particle with that owner and description. With a null description it returns the first with the owner. Returns null when none matches.

Parameters:

- `effectSystem`: Effect system to search.
- `ownerId`: Owner address to match.
- `effectEntry`: Description to match, or null for any.

Returns: The matching particle, or null.

### Particle_InsertEntryGroup

```c
void Particle_InsertEntryGroup(EffectSystem *effectSystem, Shared_Particle *particleEffect);
```

Inserts a particle into the group list.

Behavior:

- Finds the first group entry with the same description and inserts before it. Otherwise the particle goes at the front when description flag 0x2000 is set, or at the end. It sets the in-group flag 0x01000000.

Parameters:

- `effectSystem`: Effect system that holds the group list.
- `particleEffect`: Particle to insert.

### Particle_RandomInclusiveCount

```c
s32 Particle_RandomInclusiveCount(s32 maximumCount);
```

Returns a random count from 0 up to a maximum.

Behavior:

- Returns zero for a zero maximum, otherwise a random number modulo the maximum plus one.

Parameters:

- `maximumCount`: Largest count to return.

Returns: The random count.

### Particle_AdvanceRandomWhenNonzero

```c
void Particle_AdvanceRandomWhenNonzero(f32 advanceCondition);
```

Advances the random generator when a value is nonzero.

Behavior:

- Calls the random float function and discards the result when the argument is not zero.

Parameters:

- `advanceCondition`: Condition value.

### Particle_GetConditionalFirstValue

```c
float Particle_GetConditionalFirstValue(Shared_Particle *effect);
```

Return offset 0x180 only when the nested state word is zero.

Behavior:

- Returns zero for a particle whose description has a render model, otherwise the x rotation.

Parameters:

- `effect`: Particle to read.

Returns: The value.

### Particle_GetConditionalSecondValue

```c
f32 Particle_GetConditionalSecondValue(Shared_Particle *effect);
```

Returns the second rotation value of a non-model particle.

Behavior:

- Returns zero for a particle whose description has a render model, otherwise the y rotation.

Parameters:

- `effect`: Particle to read.

Returns: The value.

### Particle_IsKind2Or86Or273Or294

```c
s32 Particle_IsKind2Or86Or273Or294(Shared_Particle *effect);
```

Tests whether a particle is one of the types 2, 86, 273 or 294.

Behavior:

- Compares the instance type with those four values.

Parameters:

- `effect`: Particle to test.

Returns: 1 when it matches, otherwise 0.

### Particle_IsKind5To7Or9Or17Or19Or26Or257Or272

```c
s32 Particle_IsKind5To7Or9Or17Or19Or26Or257Or272(Shared_Particle *effect);
```

Tests whether a particle is one of a set of types.

Behavior:

- Matches the types 5 to 7, 9, 17, 19, 26, 257 and 272.

Parameters:

- `effect`: Particle to test.

Returns: 1 when it matches, otherwise 0.

### Particle_IsKind8Or13Or18

```c
s32 Particle_IsKind8Or13Or18(Shared_Particle *effect);
```

Tests whether a particle is type 8, 13 or 18.

Behavior:

- Compares the instance type with those three values.

Parameters:

- `effect`: Particle to test.

Returns: 1 when it matches, otherwise 0.

### Particle_UpdateForcesAndMotion

```c
void Particle_UpdateForcesAndMotion(Shared_Particle *effect);
```

Applies player forces and the description's acceleration to a particle.

Behavior:

- Applies the player force fields, adds the acceleration along the direction, clamps the speed to the limit and applies the sine wobble.

Parameters:

- `effect`: Particle to update.

### Particle_CheckNearbyPlayerContacts

```c
void Particle_CheckNearbyPlayerContacts(Shared_Particle *particle);
```

Checks whether a particle is close enough to a player to hit it.

Behavior:

- Uses the description's player contact radius, scaled and squared, and returns when it is not positive. For each player in range it calls Particle_HandlePlayerContact, and stops after the first hit when the particle is type 1039.

Parameters:

- `particle`: Particle to test.

### Particle_HasClearMotionPath

```c
s32 Particle_HasClearMotionPath(struct ActorInstanceHeader *particle, GameplayCamera *messageId);
```

Tests whether a straight move from the camera is free of collision.

Behavior:

- Moves a probe copy of the screen message instance, or of the particle's own header, from the camera position to the particle position with collision and returns whether nothing was hit. The instance is restored afterward.

Parameters:

- `particle`: Header whose position is the destination.
- `messageId`: Camera that gives the start position.

Returns: 1 when the path is clear, otherwise 0.

### Particle_MarkNearbyObjects

```c
void Particle_MarkNearbyObjects(s32 particleContext, Shared_Particle *center, Shared_Particle **objects, s32 count);
```

Marks objects within 256 units of an effect.

Behavior:

- Sets the life of every object other than type 0x57 whose squared distance to the center is at most 65536 to 1.

Parameters:

- `particleContext`: Unused context word.
- `center`: Effect used as the center.
- `objects`: Objects to test.
- `count`: Number of objects.

### nearby

```c
static inline void nearby(s32 particleContext, Shared_Particle *center, Shared_Particle **objects, s32 count);
```

Wakes every object within 256 units of a particle, except type 0x57.

Parameters:

- `particleContext`: Unused context word.
- `center`: Particle at the center.
- `objects`: Objects to test.
- `count`: Number of objects.

### Particle_UpdateNearbyObjectFlags

```c
void Particle_UpdateNearbyObjectFlags(int context,Shared_Particle **objects,int count);
```

Runs the nearby marking for each object type.

Behavior:

- For every object, type 34 runs the crowding check and type 87 the nearby marking. Type 12 does nothing.

Parameters:

- `context`: Context word.
- `objects`: Objects to process.
- `count`: Number of objects.

### Particle_AverageOwnerEffectPositions

```c
void Particle_AverageOwnerEffectPositions(EffectSystem *effectSystem, s32 ownerId, CVector3 *averagePositionOut);
```

Averages the positions of an owner's active list 1 effects.

Behavior:

- Sums the positions of the type 1054 and 1007 effects in list 1 that are active and have this owner, and divides by the count. The output stays zero when none match.

Parameters:

- `effectSystem`: Effect system to search.
- `ownerId`: Owner to match.
- `averagePositionOut`: Receives the average position.

### Particle_FindNearestForeignEffectDistance

```c
void Particle_FindNearestForeignEffectDistance(EffectSystem *effectSystem, LevelActor *actor, f32 *distanceOut);
```

Finds the squared distance to the nearest effect owned by someone else.

Behavior:

- Starts at the maximum search distance and takes the smallest squared distance from the actor to any active grouped effect with a different owner.

Parameters:

- `effectSystem`: Effect system to search.
- `actor`: Actor whose effects are skipped and whose position is measured.
- `distanceOut`: Receives the smallest squared distance.

---

## Related

- Uses: [animation_frame](../../Include/Anim/animation_frame.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [gameplay_camera](../../Include/Common/gameplay_camera.md), [objb](../../Include/Common/objb.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [shared_particleinstance](../../Include/Common/shared_particleinstance.md), [sharedplayer](../../Include/Common/sharedplayer.md), [vector](../../Include/Common/vector.md), [batch_symbols](../../Include/Menu/Items/Batch/batch_symbols.md), [rangenode](../../Include/Render/rangenode.md), [weapon_initializechargeandstartupcues_data](../../Include/Render/weapon_initializechargeandstartupcues_data.md), [contact_effect](../../Include/System/contact_effect.md), [engine_data_source](../../Include/System/engine_data_source.md), [cartridge_dma_and_audio_timing_views](../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [textload_loadtextureframe](../../Include/Texture/textload_loadtextureframe.md), [types](../../Include/types.md), [gobjinst](Instance/gobjinst.md), [polycol](Unicol/polycol.md), [events](events.md), [geometry](geometry.md), [graphics_math](graphics_math.md), [gregion](gregion.md), [Source/Engine/session](session.md)
- Used By: [player_controller_reset_views](../../Include/Render/player_controller_reset_views.md)
- Related Blobs: none
