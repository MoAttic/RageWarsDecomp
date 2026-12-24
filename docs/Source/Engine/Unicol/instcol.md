<!-- cakeunbake:generated, do not edit by hand -->

[Prev](collide.md) | [Up](../../../Home.md) | [Next](plane.md)

# instcol

Source: `Include/Engine/Unicol/instcol.h`, `Source/Engine/Unicol/instcol.c`

## Data

### struct Query

```c
struct Query
```

Cylinder query used for the instance collision.

Behavior:

- Holds the radius, the bottom and top heights with two alternate pairs, the horizontal bounds and a flag.

### struct SortedCandidate

```c
struct SortedCandidate
```

Mover waiting to be tested against a projectile ray.

Behavior:

- Pairs a mover with the ray fraction at its bounds so movers are tested nearest first.

### struct HitState

```c
struct HitState
```

Collision settings words of a projectile ray.

Behavior:

- Holds the flag word and instance behaviour that decide whether movers are tested.

## Functions

### Anim_GetContactRadius

```c
static inline f32 Anim_GetContactRadius(struct Query *sweep, f32 actorRadius);
```

Adds the radius of a sweep to the radius of the actor it meets.

Behavior:

- Returns the sum; no side effects.

Parameters:

- `sweep`: Contact sweep; MUST be non-null.
- `actorRadius`: Radius of the actor in world units.

Returns: The horizontal centre distance below which the two touch.

### Anim_GetSurfaceKind

```c
static inline s8 Anim_GetSurfaceKind(LevelActor *entity);
```

Chooses the surface kind that contact with the top of an actor reports.

Behavior:

- Reads the gate flags of the actor's definition; no side effects.

Parameters:

- `entity`: Actor that was touched; MUST have a definition.

Returns: 2 when the definition carries gate flag 0x80, otherwise 7.

### Instcol_TestEntityContact

```c
void Instcol_TestEntityContact(ActorMotion *motion, struct Query *sweep, LevelActor *entity);
```

Tests whether a moving actor's sweep contacts one entity.

Behavior:

- On bounds overlap, platforms use platform collision; other entities are tested as cylinders, plus as floor and ceiling discs when the sweep flag is set. Hits go to the motion's collision state. A pickup already overlapping the start is stored as a contact at time 0.

Parameters:

- `motion`: Moving actor.
- `sweep`: Sweep query built from the same motion.
- `entity`: Entity to test.

Note: A pickup that Pickup_CanCollect refuses is ignored, and a moving platform only meets actors of its own kind.

### CInstanceCollision_TraceInteractiveActors

```c
void CInstanceCollision_TraceInteractiveActors(char *obj);
```

Traces an actor's motion against the world's interactive actors.

Behavior:

- Returns when the surface has no instance behavior or is the excluded surface. Builds a sweep query and tests every listed entity but itself, skipping inactive type 1 entities under surface flag 1 and type 3 entities without flag 0x20. Contacts update the motion.

Parameters:

- `obj`: Moving actor, an ActorMotion.

### CInstanceCollision_BuildSweepQuery

```c
void CInstanceCollision_BuildSweepQuery(ActorMotion *motion, f32 *queryStorage);
```

Builds the sweep query of a moving actor.

Behavior:

- Writes the radius, the body bottom and top, those heights at the start and end points, the horizontal sweep bounds widened by the radius and surface flag bit 0x400.

Parameters:

- `motion`: Moving actor with a surface.
- `queryStorage`: Receives the 48 byte Query.

### CInstanceCollision_TestBoxFaces

```c
s32 CInstanceCollision_TestBoxFaces(BoxContactRay *ray, void *bounds, BoxContactActor *actor, CVector3 *origin, CVector3 *vertices, BoxContactTransform *transform, s32 index);
```

Traces a ray against the six faces of a box and keeps the nearest hit.

Behavior:

- Records each nearer face hit in ray->nearest. For a type 2 projectile of kind 1044 or 1069 it then releases the handles of its owner actor, or once per new actor delivers a contact effect, and kind 1069 pushes a kind 11 actor.

Parameters:

- `ray`: Contact ray of a projectile; nearest.t MUST hold the current limit.
- `bounds`: Not used.
- `actor`: Actor that owns the box.
- `origin`: Point the ray is cast from, along ray->direction.
- `vertices`: Eight box corners, minimum y face first.
- `transform`: Part record stored with a hit, or null.
- `index`: Part index stored with a hit, or -1.

Returns: 1 when a face was recorded, otherwise 0. A hit on the projectile's own owner returns 0.

### CInstanceCollision_TraceActorBounds

```c
void CInstanceCollision_TraceActorBounds(BoxContactRay *ray, BoxContactActor *actor, CVector3 *origin, Box *bounds);
```

Original bug: When the material has flag 0x20000 and the actor is kind 1 or 4, the soft test `flags & 3 < 4` is always true, so every part is enlarged by 1.5.

Traces a projectile ray against an actor's collision boxes.

Behavior:

- With an animated model it box tests each part in the actor's part mask whose bone sphere meets the ray. Otherwise it tests the shape bank extents through the actor transform, or the actor's own box. Hits are recorded by CInstanceCollision_TestBoxFaces.

Parameters:

- `ray`: Contact ray of a projectile.
- `actor`: Actor to test.
- `origin`: Point the ray is cast from.
- `bounds`: Bounds of the ray, used to reject parts.

### InstCol_ProcessEntityContacts

```c
void InstCol_ProcessEntityContacts(HitSelf *self);
```

Tests a projectile's ray against every mover it may hit, nearest first.

Behavior:

- Needs a material with instance behavior and flag 0x10000. Collects up to 32 movers whose bounds the ray meets, sorts them by distance and tests each within the current hit range: players outside local mode by swept cylinder, others by their boxes.

Parameters:

- `self`: Projectile contact ray, viewed as HitSelf.

### CCollision_ExpandBoxCoordinates

```c
void CCollision_ExpandBoxCoordinates(float *s, float *d);
```

Expands a box's extents into its eight corners.

Behavior:

- Writes eight xyz corners: the four at minimum y, then the four at maximum y.

Parameters:

- `s`: Six floats: minimum x, y, z then maximum x, y, z.
- `d`: Receives 24 floats; MUST NOT overlap s.

### CRenderSortRecord_Swap

```c
void CRenderSortRecord_Swap(RenderSortRecord *left, RenderSortRecord *right);
```

Swaps two sort records.

Behavior:

- Exchanges the whole contents of the two records.

Parameters:

- `left`: First record.
- `right`: Second record.

### CRenderSortRecord_CompareDepth

```c
int CRenderSortRecord_CompareDepth(RenderSortRecord *left, RenderSortRecord *right);
```

Orders two sort records by depth.

Behavior:

- Compares the depth fields; no side effects.

Parameters:

- `left`: First record.
- `right`: Second record.

Returns: -1 when the left depth is smaller, otherwise 1.

Note: Equal depths return 1, never 0.

---

## Related

- Uses: [approachlocation](../../../Include/Common/approachlocation.md), [box_contact](../../../Include/Common/box_contact.md), [level_actor](../../../Include/Common/level_actor.md), [objb](../../../Include/Common/objb.md), [output](../../../Include/Common/output.md), [rendersortrecord](../../../Include/Common/rendersortrecord.md), [resident_event_handler](../../../Include/Common/resident_event_handler.md), [shared_gameslot](../../../Include/Common/shared_gameslot.md), [shared_particleinstance](../../../Include/Common/shared_particleinstance.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [texture_request](../../../Include/Common/texture_request.md), [world](../../../Include/Common/world.md), [instcol_layouts](../../../Include/Engine/Unicol/instcol_layouts.md), [rangenode](../../../Include/Render/rangenode.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md), [events](../events.md), [Source/Engine/session](../session.md)
- Used By: [turretai](../../Ai/Enemies/turretai.md), [Source/Ai/Nav/player](../../Ai/Nav/player.md), [wheel](../../Ai/Nav/wheel.md), [Source/Ai/player](../../Ai/player.md), [player_updateplayercamera](../../Ai/player_updateplayercamera.md), [PLTFMCOL](PLTFMCOL.md), [unicol](unicol.md), [ai](../../ai.md)
- Related Blobs: none
