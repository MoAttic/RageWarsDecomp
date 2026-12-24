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

Runs the end-of-life work of an effect particle before it is recycled.

Behavior:

- Types 1044 and 1069 clear the owning player's pending ammo reward (1069 first grants it to an active player) and raise an active player's effect reset flag. A particle with a behavior of 8 puts an owner with weapon flags 0x300000 into player state 2. It then stops the particle's looping sound and, when the description has event sound 11 or 13, the sounds started with the particle as owner.

Parameters:

- `actor`: Particle that is finishing. It is not unlinked.

### offset_x

```c
static inline f32 offset_x(Shared_Particle *actor);
```

Reads the sideways sprite offset of a particle.

Behavior:

- Gives the x rotation field for a sprite and 0 for a model particle, which uses it as a rotation.

Parameters:

- `actor`: Particle to read.

Returns: The horizontal offset.

### offset_y

```c
static inline f32 offset_y(Shared_Particle *actor);
```

Reads the upward sprite offset of a particle.

Behavior:

- Gives the y rotation field for a sprite and 0 for a model particle, which uses it as a rotation.

Parameters:

- `actor`: Particle to read.

Returns: The vertical offset.

### Particle_SpawnChildEffect

```c
void Particle_SpawnChildEffect(Shared_Particle *actor, s32 model, s32 spawnMode, s32 flags);
```

Spawns a child effect group where a particle is.

Behavior:

- Faces the group along the particle velocity, or a zero vector when description flag 0x10 is set. A sprite offset, rolled and carried through the parent alignment, shifts the spawn point. The group inherits the owner, owner counter, target and flags 0x200006.

Parameters:

- `actor`: Particle that spawns the child.
- `model`: Effect group id to spawn.
- `spawnMode`: Requested spawn mode passed to the group.
- `flags`: Extra spawn flags combined with the inherited ones.

### Particle_UpdateSineMotion

```c
void Particle_UpdateSineMotion(Shared_Particle *particle, f32 amplitudeScale);
```

Applies one frame of sine wave wobble to a particle's velocity.

Behavior:

- The amplitude factor ramps up over the description's fade-in and is multiplied by the caller's scale. Per axis with a positive amplitude it swaps last frame's sine offset in the velocity for the new one, across the travel direction (X) or up from it (Y). Both wave angles always advance.

Parameters:

- `particle`: Particle to update.
- `amplitudeScale`: Multiplier on the wave amplitude.

### makeImpulse

```c
static inline void makeImpulse(CVector3 *input,f32 scale,CVector3 *out);
```

Scales a direction into an impulse.

Behavior:

- Writes input times scale to out.

Parameters:

- `input`: Direction.
- `scale`: Strength of the impulse.
- `out`: Receives the impulse.

### addImpulse

```c
static inline void addImpulse(CVector3 *v,CVector3 *impulse);
```

Kicks a velocity by an impulse.

Behavior:

- Adds the impulse to the velocity in place.

Parameters:

- `v`: Velocity, changed in place.
- `impulse`: Impulse to add.

### Particle_SteerSoundTrackingParticle

```c
void Particle_SteerSoundTrackingParticle(void *particle);
```

Flies a humming homing particle toward its target.

Behavior:

- A stuck particle only drops its sound. Otherwise it keeps looping sound 1840 playing and, with a target after age 7, blends the heading toward it at constant speed, harder when close, aiming above it when far. Within 102.4 units it turns straight at the target and returns. Otherwise it then applies acceleration up to the speed limit and wobbles.

Parameters:

- `particle`: Particle (Shared_Particle) to steer.

### Particle_SteerHoming

```c
void Particle_SteerHoming(Shared_Particle *particle);
```

Flies a particle out toward its target, then back toward the player who launched it.

Behavior:

- Keeps looping sound 2220 playing and drops the target at age 30. It aims at the target raised by half its height, else at a point ahead of the owner's view; with no target, within 51.2 units of that point and older than 5, it fires its end events, releases itself and stops its sound. The blend rate toward the aim is 0 before age 10, then 0.1, raised to 0.3 with a target or with a turn angle under 90 and age over 5. It keeps its speed on the new heading, applies the description's acceleration and speed limit, then wobbles.

Parameters:

- `particle`: Particle to steer. Its owner MUST be a player actor with a controller.

Note: The turn angle is in radians, so it is always under 90 and the rate is 0.3 from age 10 on.
Note: Wall and ground behaviors are cleared from age 30, so the particle no longer reacts to them.

### Particle_SteerToward

```c
void Particle_SteerToward(Shared_Particle *particle, CVector3 *goal);
```

Turns a particle's flight toward a goal point for one frame.

Behavior:

- Within 51.2 units it snaps onto the goal and returns. Otherwise it blends the heading toward the goal (0.9 when near, 0.04 beyond 1024 units), keeps the speed, adds the description's acceleration up to its speed limit and applies the sine wobble.

Parameters:

- `particle`: Particle to steer.
- `goal`: Point to steer toward.

### is_group_a

```c
static inline s32 is_group_a(Shared_Particle *actor);
```

Tells whether a particle belongs to the first damage group used when reporting hits to links.

Behavior:

- Matches instance types 2, 86, 273 or 294.

Parameters:

- `actor`: Particle to test.

Returns: 1 when it belongs to the group, otherwise 0.

### is_group_b

```c
static inline s32 is_group_b(Shared_Particle *actor);
```

Tells whether a particle belongs to the second damage group used when reporting hits to links.

Behavior:

- Matches instance types 5, 6, 7, 9, 17, 19, 26, 257 or 272.

Parameters:

- `actor`: Particle to test.

Returns: 1 when it belongs to the group, otherwise 0.

### is_group_c

```c
static inline s32 is_group_c(Shared_Particle *actor);
```

Tells whether a particle belongs to the third damage group used when reporting hits to links.

Behavior:

- Matches instance types 8, 13 or 18.

Parameters:

- `actor`: Particle to test.

Returns: 1 when it belongs to the group, otherwise 0.

### Particle_UpdateTargetedAcceleration

```c
void Particle_UpdateTargetedAcceleration(Shared_Particle *particle);
```

Accelerates a particle, homing on its target once it has one.

Behavior:

- A particle with a target and an age above 1 steers to the target position. Otherwise it adds the description's acceleration along its direction, clamps the speed to the limit and applies the sine wobble.

Parameters:

- `particle`: Particle to update.

### Particle_UpdateTypedMotion

```c
void Particle_UpdateTypedMotion(Shared_Particle *particle);
```

Applies the flight behaviour that a particle's type calls for.

Behavior:

- Type 46 is pushed off nearby players and jitters toward its target. Types 11 and 297 and types 1044 and 1069 use the two homing routines. Types 14, 95, 96, 295, 1004 and 1204 take player forces, accelerate and wobble. Others turn toward a target by at most their angle limit, accelerate and wobble.

Parameters:

- `particle`: Particle to update. Type 46 MUST have a target.

Note: On the default path flags 0x70000 block acceleration and 0x30000 block the sine wobble.

### Particle_DispatchOwnerContactLinks

```c
void Particle_DispatchOwnerContactLinks(Shared_Particle *actor);
```

Reports a particle hit to the links of the actor it touched.

Behavior:

- Does nothing unless the current contact actor is of kind 1. For a particle owned by a player actor (flags 0x300000) the three damage groups dispatch links 8, 4 and 16; otherwise, for particle definitions of kind 1 or 4, links 128, 64 and 256.

Parameters:

- `actor`: Particle that made contact.

### Particle_GetPlayerTargetDistanceSquared

```c
static inline f32 Particle_GetPlayerTargetDistanceSquared(Shared_Particle *particle, Player *player);
```

Measures how far a particle is from the point of a player it can hit.

Behavior:

- Raises the player's position by half the actor height, except for type 1039, which aims at the feet.

Parameters:

- `particle`: Particle that measures the distance.
- `player`: Player that is the target.

Returns: Squared distance to the target point.

### Particle_Update

```c
void Particle_Update(Shared_Particle *particle);
```

Original bug: A particle released by a player contact is still tested against the remaining players and stepped.

Simulates one live particle for the current frame.

Behavior:

- Skips negative ages. It resolves stuck particles dying or dropping off, advances animation, size and spin, tests nearby players, applies typed motion, moves with collision and handles wall, actor and ground hits, and spawns trail points. A sprite or model shrunk below zero is released. A nearly still particle that gravity cannot move stops before the collision step.

Parameters:

- `particle`: Particle to update. Ageing and lifetime expiry are done by the caller.

Note: An owner with reaction flag 0x2000 makes the particle run at quarter speed; the frame time is restored.

### Particle_HandleInitialMaterialContact

```c
void Particle_HandleInitialMaterialContact(Shared_Particle *particle);
```

Handles a particle's first wall contact.

Behavior:

- Skips the effects when the particle flag 0x400 is set and the description flag 0x800 is set. Otherwise it reads the surface kind under the contact and spawns the surface's particle, contact effect and sound. Either way it then scales the spin by the ground friction, sets flag 0x400 and, for a wall behavior of 1, releases the particle.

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

Sticks a particle into the bone of the actor it struck.

Behavior:

- Stores the contact point and normalized contact direction in bone space (as attachment position and velocity), records the actor and bone and sets the stuck flag. Action 2 makes type 86 move against its direction.

Parameters:

- `particle`: Particle to attach.
- `transform`: Matrix of the bone, or null to read the current actor's animation matrix.
- `action`: Surface action of the hit.

### Particle_DispatchSurfaceContact

```c
static inline void Particle_DispatchSurfaceContact(Shared_Particle *actor);
```

Fires the surface contact events of a particle, used on the German build for type 297.

Behavior:

- Uses event slot 12 when the surface flag is set, else 10, and delivers the contact effect, spawns the child effect and plays the sound that the description names.

Parameters:

- `actor`: Particle that touched a surface.

### Particle_HitTarget

```c
void Particle_HitTarget(void *particle);
```

Pointer hazard: The type 1007 path reads the victim actor even when none was recorded (null pointer).

Resolves a particle striking a body or other solid instance.

Behavior:

- Finds the impact slot, lets a kind 1 victim's projectile callback react, delivers the slot's contact effect (at times the slot 4 effect too), child effect and sound, and sticks arrow-like types into the hit bone. Releases the particle when its behavior is 1 or the effect says so, unless it is stuck.

Parameters:

- `particle`: Particle (Shared_Particle) that hit, against the current contact actor.

### Particle_ApplyImpactResponse

```c
void Particle_ApplyImpactResponse(Shared_Particle *particle);
```

Resolves a particle that hit an actor without using the bone hit path.

Behavior:

- In local multiplayer a particle with the surface flag fires slot 12 and is released. Otherwise it may leave an impact mark; with wall or ground behavior 8 it either freezes and gives its owning player that reset position or expires; types 15, 86, 205 and 294 stick. It fires the slot's effect, child and sound and is released only for wall behavior 1 while not stuck.

Parameters:

- `particle`: Particle that hit the current contact actor.

### Particle_ParentTransform

```c
f32 *Particle_ParentTransform(Shared_Particle *particle, GameplayCamera *camera);
```

Pointer hazard: The result MAY point to a shared scratch matrix that the next call overwrites.

Picks the matrix that orients a particle for its alignment space.

Behavior:

- Travel space faces the direction, billboard spaces give the camera's matrices, floor space tilts to the slope when on the floor and otherwise lies flat, flat space lies flat, ceiling tilts to the cached slope, and edge spaces turn to the triangle edge. Other spaces need none.

Parameters:

- `particle`: Particle to orient.
- `camera`: Camera used for billboards, may be null.

Returns: The matrix, or null for world space or a billboard without a camera.

### Particle_Attach

```c
void Particle_Attach(Shared_Particle *particle, CVector3 *outPosition, CVector3 *outDirection);
```

Brings a stuck or carried particle up to date with whatever holds it.

Behavior:

- A stuck particle has its region cleared and, for a bone-mounted type, takes position and direction from the target's bone matrix (or only the target position). A carried one (flag 0x400000) is placed through the owner's transform or the owner player's view. Results are stored in the particle.

Parameters:

- `particle`: Particle to resolve.
- `outPosition`: Optional output for the world position.
- `outDirection`: Optional output for the direction, the velocity unless a bone transform replaced it.

### Particle_BuildMatrix

```c
void Particle_BuildMatrix(Shared_Particle *particle, FixedPointMatrix *out, GameplayCamera *camera, f32 depth);
```

Builds the matrix a particle is drawn with this frame.

Behavior:

- Updates an attached particle, adds the draw-only sine wobble, orients models or rolls sprites, keeps it clear of floor and ceiling, scales it by size and camera depth, adds the stuck quiver and converts to fixed point. It sets or clears the on-ground flag and samples world lighting for models.

Parameters:

- `particle`: Particle to build.
- `out`: Receives the fixed-point matrix.
- `camera`: Camera for billboards and depth scale, may be null.
- `depth`: Distance from the camera, not negative.

### Particle_DrawGroundShadow

```c
void Particle_DrawGroundShadow(Shared_Particle *actor, GameplayCamera *view);
```

Draws a particle's shadow on the ground beneath it.

Behavior:

- Reserves a matrix, probes downward with a copy of the instance and stops when there is no ground. The shadow follows the slope, shrinks and fades with height, fades with age for flag 1 descriptions, and is drawn as an intensity mask into the display list.

Parameters:

- `actor`: Particle that casts the shadow.
- `view`: Camera being drawn; not read.

### Particle_DrawModel

```c
void Particle_DrawModel(Shared_Particle *particle, GameplayCamera *view);
```

Queues a model particle for drawing.

Behavior:

- Uses the stored matrix in weapon view, else builds one in the matrix pool. On first use it looks up and remembers the model resource; then it requests it, queues the instance with the particle's lighting and unlocks it. Does nothing more while the resource is not resident.

Parameters:

- `particle`: Particle with a model.
- `view`: Camera used to draw.

### Particle_IsSpriteOccluded

```c
static inline s32 Particle_IsSpriteOccluded(Shared_Particle *particle, GameplayCamera *view);
```

Tests whether geometry hides a particle from a view.

Behavior:

- Sweeps from the camera to the particle with collision, using the viewing player's instance (restored afterwards) or else a copy of the particle's.

Parameters:

- `particle`: Particle to test.
- `view`: View that looks at it.

Returns: Nonzero when something is in the way.

### Particle_GetSpriteViewMode

```c
static inline s32 Particle_GetSpriteViewMode(Shared_Particle *particle);
```

Chooses the color channel arrangement of a blood-style particle.

Behavior:

- Applies only to descriptions with flag 0x2000000.

Parameters:

- `particle`: Particle to draw.

Returns: 2 when the particle has flag 2, 1 for others in sprite view mode 2, otherwise 0.

### Particle_GetNonnegativeScaledSpriteSize

```c
static inline s32 Particle_GetNonnegativeScaledSpriteSize(f32 value, f32 div);
```

Divides a fade value by a fade length, keeping it from going negative.

Behavior:

- Truncates the value to an integer before dividing.

Parameters:

- `value`: Value to divide, such as alpha times the time left.
- `div`: Divisor.

Returns: The quotient, or 0 for a negative value.

### Particle_DrawSprite

```c
void Particle_DrawSprite(Shared_Particle *particle, GameplayCamera *view);
```

Draws a particle as a textured, faded sprite quad.

Behavior:

- Skips when the display list is nearly full, the age is negative or the texture is not ready. It fades occluded particles, blends colors over the lifetime, picks the animation frame, loads matrix, texture and render mode, derives alpha from age, fades and view range and appends two triangles.

Parameters:

- `particle`: Particle to draw; its opacity, alpha, age, frame and matrix fields may be written.
- `view`: Camera used to draw.

### Particle_RecycleReleasedEffects

```c
void Particle_RecycleReleasedEffects(EffectSystem *recycleSystem);
```

Releases every particle of a system at once.

Behavior:

- Walks the three effect lists. Each active particle not flagged 0x800 runs its end effects, gives back swooshes, light and owner count, and moves to the free list and out of the group list.

Parameters:

- `recycleSystem`: Effect system to empty.

### effect_spawn_random_count

```c
static inline s32 effect_spawn_random_count(s32 range);
```

Picks a random count from zero up to a limit.

Behavior:

- Draws from the random generator only when the limit is nonzero.

Parameters:

- `range`: Highest count.

Returns: The count, or 0 when the limit is zero.

### effect_spawn_find_owned

```c
static inline Shared_Particle *effect_spawn_find_owned(IntrusiveList *list, void *ownerId, Shared_ParticleDesc *entry);
```

Looks for an effect already running for an owner.

Behavior:

- Returns the first particle of the list with the owner id and, when given, the description.

Parameters:

- `list`: Effect list to search.
- `ownerId`: Address that identifies the owner.
- `entry`: Descriptor to match, or null to accept any.

Returns: The effect, or null when there is none.

### effect_spawn_allocate

```c
static inline Shared_Particle *effect_spawn_allocate(EffectSystem *sys, u8 index);
```

Takes a free particle for a priority list, stealing one when the pool is empty.

Behavior:

- With no free particle it releases the tail of the first non-empty list from 0 up to index. The new particle is put at the front of the list, marked active with cleared group links.

Parameters:

- `sys`: Effect system.
- `index`: Priority list that receives the particle.

Returns: The particle, or null when none could be freed.

### effect_spawn_aim

```c
static inline void effect_spawn_aim(Shared_Particle *effect, EffectTarget *aimTarget, CVector3 *vel, s32 sourceType);
```

Spawns a particle already stuck into the bone that was just hit.

Behavior:

- Does nothing without a bone index. It stores the contact point in bone space, zeroes the velocity, attaches to the current actor and flags type 86 to move against its direction when the mode matches.

Parameters:

- `effect`: Effect to attach.
- `aimTarget`: Contact state with the position, attachment mode and matrix index.
- `vel`: Receives the velocity.
- `sourceType`: Instance kind of the source, compared with the attachment mode.

### Particle_SpawnEffectGroup

```c
s32 Particle_SpawnEffectGroup(EffectSystem *sys, void *source, void *owner, s32 *refCount, s32 followTarget, s32 kind, CVector3 inheritedVelocity, CQuatern rotation, CVector3 pos, CVector3 *aim, s32 requestedMode, s32 spawnFlags);
```

Original bug: With an aim point and spawn mode -8 the velocity uses a direction that this particle never set.

Spawns all particles that an effect group id defines.

Behavior:

- For each description of the group that passes its player-count, already-running, distance, blood and chance filters it allocates a random count of particles and fills timing, motion, size, color and collision settings, then links groups, ribbons, lights and sounds. Does nothing while the player list is frozen.

Parameters:

- `sys`: Effect system that receives the particles.
- `source`: Instance that triggers the group; its leading byte gives the kind.
- `owner`: Owner of the effects, or null.
- `refCount`: Optional counter raised once per particle.
- `followTarget`: Target actor address, or 0.
- `kind`: Effect group id.
- `inheritedVelocity`: Velocity added for descriptions with flag 0x20.
- `rotation`: Facing of the group.
- `pos`: Spawn position.
- `aim`: Optional point to aim at.
- `requestedMode`: Requested alignment or spawn mode.
- `spawnFlags`: Flags merged into each particle.

Returns: The number of particles spawned.

### Particle_MarkCrowdedActor

```c
void Particle_MarkCrowdedActor(s32 particleContext, Shared_Particle *actor, Shared_Particle **others, s32 count);
```

Expires a particle that has something close to it, as a proximity trigger.

Behavior:

- Sets the life to 1 when an active kind 1 world object or a living player other than the owner is within 256 units, or another listed particle of type 12 or 34 is within 512 units.

Parameters:

- `particleContext`: Unused context word.
- `actor`: Particle to test.
- `others`: Particles gathered this frame.
- `count`: Number of others.

### Particle_Free

```c
static __inline__ void Particle_Free(EffectSystem *world, Shared_Particle *p);
```

Returns a particle to the free list without the active checks.

Behavior:

- Runs its end effects, returns swooshes and light, lowers its owner count, clears the active flags and moves it to the free list and out of the group list.

Parameters:

- `world`: Effect system.
- `p`: Active particle to free.

### Particle_UpdateSystem

```c
void Particle_UpdateSystem(EffectSystem *world);
```

Runs the particle system for one frame.

Behavior:

- Marks all listed particles, and stops there when paused or frozen. Live ones inside the camera volume (or type 1054) are updated, lit and aged; live ones outside are freed. Expired ones fire their events and are freed. Types 34 and 87 then run proximity expiry.

Parameters:

- `world`: Effect system to update.

### Particle_DrawRenderList

```c
void Particle_DrawRenderList(EffectSystem *world, GameplayCamera *view);
```

Draws all grouped particles for one view.

Behavior:

- Sets the particle render state, culls uncarried sprites by clip bounds and frustum, builds missing matrices, draws the model or sprite and optional shadow, adds ribbon samples, then restores the state. Particles with a region set are not drawn.

Parameters:

- `world`: Effect system whose group list is drawn.
- `view`: Camera that supplies the clip bounds and planes.

### Particle_ReleaseOwnerEmitters

```c
void Particle_ReleaseOwnerEmitters(EffectSystem *world, s32 owner);
```

Makes all of an owner's placed type 1054 particles go off.

Behavior:

- For each active list 1 particle of type 1054 with this owner it fires slot 10 or 12 events and releases it unless flagged 0x800. If any matched it plays flat sound 2330 twice.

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

Resolves a particle touching a player.

Behavior:

- Type 1039 also plays sound 3290, starts a damage timer and event clips and sets the player's glow. Every type then fires its slot 10 or 12 effect, child effect and sound and is released with its sound.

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

Pointer hazard: The particle MAY already have been released and reused.

Gets the particle created last by the most recent group spawn.

Behavior:

- Reads the system's last-spawned field. No side effects.

Parameters:

- `effectSystem`: Effect system to read.

Returns: The particle address, or 0 when that spawn created none. A spawn skipped by a frozen player list leaves the earlier value.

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

Freezes a particle at the current contact point.

Behavior:

- Sets flag 0x20000 and copies the current contact position and contact velocity into the particle.

Parameters:

- `particle`: Particle (Shared_Particle) to update.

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

Fires the events a particle has for its end or impact.

Behavior:

- Picks event slot 12 when the surface flag is set, otherwise 10. It delivers the slot's contact effect, spawns its child effect and plays its sound at the particle position.

Parameters:

- `actor`: Particle whose events fire.

### Particle_DispatchSpatialContactEvents

```c
void Particle_DispatchSpatialContactEvents(Shared_Particle *particle);
```

Fires a particle's recurring in-flight events.

Behavior:

- Picks event slot 13 when the surface flag is set, otherwise 11. It delivers the slot's contact effect, spawns its child effect and plays its sound following the particle, with the particle as owner.

Parameters:

- `particle`: Particle whose events fire.

### Particle_DispatchParticleContactEvents

```c
void Particle_DispatchParticleContactEvents(Shared_Particle *particle);
```

Fires the closing events of a particle that has shrunk away.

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

Stub predicate that always answers no.

Behavior:

- No side effects.

Returns: 0 always.

### Particle_CameraScale

```c
f32 Particle_CameraScale(Shared_Particle *particle, f32 distFromCamera, GameplayCamera *camera);
```

Gets the size factor a particle needs for the distance and field of view it is seen with.

Behavior:

- Descriptions with flag 4 scale with distance through a near to far ramp, others start at 1; the result is then corrected for the camera's field of view.

Parameters:

- `particle`: Particle to scale.
- `distFromCamera`: Distance from the camera, not negative.
- `camera`: Camera used, MUST NOT be null.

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

Frees one particle from the lowest priority list that has any.

Behavior:

- Scans the lists from 0 up to count and releases the tail of the first list that has one.

Parameters:

- `obj`: Effect system.
- `count`: Highest list index to scan, at most 2.

### Particle_FindOwnerEntry

```c
void *Particle_FindOwnerEntry(EffectSystem *effectSystem, s32 ownerId, Shared_ParticleDesc *effectEntry);
```

Original bug: The body has a null-description branch, but the description is dereferenced before it.

Looks for a particle of a given description already running for an owner.

Behavior:

- Walks the list the description names and returns the first particle with that owner and description. No side effects.

Parameters:

- `effectSystem`: Effect system to search.
- `ownerId`: Owner address to match.
- `effectEntry`: Description to match, MUST NOT be null.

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

Gets the sideways draw offset of a particle.

Behavior:

- Gives 0 for a model particle, otherwise the x rotation field.

Parameters:

- `effect`: Particle to read.

Returns: The offset.

### Particle_GetConditionalSecondValue

```c
f32 Particle_GetConditionalSecondValue(Shared_Particle *effect);
```

Gets the upward draw offset of a particle.

Behavior:

- Gives 0 for a model particle, otherwise the y rotation field.

Parameters:

- `effect`: Particle to read.

Returns: The offset.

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

Original bug: A particle already released by one player contact is still offered to the remaining players.

Lets every player close enough to a particle react to it.

Behavior:

- Does nothing without a positive contact radius. It calls Particle_HandlePlayerContact for each player within the radius times 10.24 (aimed at half height, or the feet for type 1039) and stops after the first hit for type 1039.

Parameters:

- `particle`: Particle to test.

### Particle_HasClearMotionPath

```c
s32 Particle_HasClearMotionPath(struct ActorInstanceHeader *particle, GameplayCamera *messageId);
```

Tests whether nothing blocks the line from a camera to an object.

Behavior:

- Sweeps with collision from the camera position to the object's position, moving the viewing player's instance (restored afterwards) or else a copy of the object's header.

Parameters:

- `particle`: Instance header whose position is the destination.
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

Expires every particle within 256 units of a center particle, except type 87.

Behavior:

- Sets the life of each such particle to 1.

Parameters:

- `particleContext`: Unused context word.
- `center`: Particle at the center.
- `objects`: Particles to test.
- `count`: Number of particles.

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
