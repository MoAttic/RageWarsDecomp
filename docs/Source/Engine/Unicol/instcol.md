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

No docblock yet.

### struct HitState

```c
struct HitState
```

No docblock yet.

## Functions

### Anim_GetContactRadius

```c
static inline f32 Anim_GetContactRadius(struct Query *sweep, f32 actorRadius);
```

Adds the radius of a sweep to the radius of the actor it meets.

Parameters:

- `sweep`: Contact sweep.
- `actorRadius`: Radius of the actor.

Returns: The distance at which they touch.

### Anim_GetSurfaceKind

```c
static inline s8 Anim_GetSurfaceKind(LevelActor *entity);
```

Chooses the surface kind that contact with an actor reports.

Parameters:

- `entity`: Actor that was touched.

Returns: 2 when its definition carries gate flag 0x80, otherwise 7.

### Instcol_TestEntityContact

```c
void Instcol_TestEntityContact(ActorMotion *motion, struct Query *sweep, LevelActor *entity);
```

Tests whether a moving actor touches an entity.

Behavior:

- Compares the sweep's bounds with the entity's and, when they overlap, tests the actor's motion against the entity's shape. On a contact it stores the contact polygon and the hit point in the motion's collision state.

Parameters:

- `motion`: Moving actor.
- `sweep`: Sweep bounds.
- `entity`: Entity to test.

### CInstanceCollision_TraceInteractiveActors

```c
void CInstanceCollision_TraceInteractiveActors(char *obj);
```

Traces an actor's motion against the interactive actors.

Behavior:

- Returns when the surface has no instance behavior or is excluded. It builds the sweep query and tests the entities of the world's interactive list whose type matches the surface flags.

Parameters:

- `obj`: Moving actor.

### CInstanceCollision_BuildSweepQuery

```c
void CInstanceCollision_BuildSweepQuery(ActorMotion *motion, f32 *queryStorage);
```

Builds the sweep query of a moving actor.

Behavior:

- Stores the radius and the bottom and top heights for the actor, at its start and its end, and the horizontal bounds of its sweep widened by the radius. The flag is bit 0x400 of the surface flags.

Parameters:

- `motion`: Moving actor.
- `queryStorage`: Receives the query.

### CInstanceCollision_TestBoxFaces

```c
s32 CInstanceCollision_TestBoxFaces(BoxContactRay *ray, void *bounds, BoxContactActor *actor, CVector3 *origin, CVector3 *vertices, BoxContactTransform *transform, s32 index);
```

Tests a ray against the six faces of a box.

Behavior:

- For each face it builds its corners and normal and tests the ray against the face, recording the nearest hit. A hit delivers the contact effect and pushes a player hit by a projectile.

Parameters:

- `ray`: Ray with the projectile.
- `bounds`: Box bounds.
- `actor`: Actor that owns the box.
- `origin`: Origin of the box.
- `vertices`: Eight box vertices.
- `transform`: Transform of the box, may be null.
- `index`: Face index to record.

Returns: Nonzero when a face was hit.

### CInstanceCollision_TraceActorBounds

```c
void CInstanceCollision_TraceActorBounds(BoxContactRay *ray, BoxContactActor *actor, CVector3 *origin, Box *bounds);
```

Traces a ray against an actor's bounding box.

Behavior:

- Builds the eight corners of the actor's box, rotated by its transform when it has one, and tests the six faces.

Parameters:

- `ray`: Ray with the projectile.
- `actor`: Actor that owns the box.
- `origin`: Origin of the box.
- `bounds`: Bounding box.

### InstCol_ProcessEntityContacts

```c
void InstCol_ProcessEntityContacts(HitSelf *self);
```

Processes the entities that an instance touches this frame.

Behavior:

- Returns unless the instance state is active. It walks the candidate entries and tests each. A player candidate outside local mode uses the sweep query, and others trace the bounds against the instance's box.

Parameters:

- `self`: Instance.

### CCollision_ExpandBoxCoordinates

```c
void CCollision_ExpandBoxCoordinates(float *s, float *d);
```

Expand six source floats into the fixed 24-float vertex pattern.

Behavior:

- Copies the minimum and maximum x, y and z into 24 floats in the corner order of the box.

Parameters:

- `s`: Six extents.
- `d`: Receives 24 floats.

### CRenderSortRecord_Swap

```c
void CRenderSortRecord_Swap(RenderSortRecord *left, RenderSortRecord *right);
```

Swap two eight-byte pairs.

Behavior:

- Exchanges the contents of the two records.

Parameters:

- `left`: First record.
- `right`: Second record.

### CRenderSortRecord_CompareDepth

```c
int CRenderSortRecord_CompareDepth(RenderSortRecord *left, RenderSortRecord *right);
```

Order two render-sort records by depth.

Behavior:

- Returns -1 when the left depth is below the right depth and 1 otherwise.

Parameters:

- `left`: First record.
- `right`: Second record.

Returns: -1 or 1.

---

## Related

- Uses: [approachlocation](../../../Include/Common/approachlocation.md), [box_contact](../../../Include/Common/box_contact.md), [level_actor](../../../Include/Common/level_actor.md), [objb](../../../Include/Common/objb.md), [output](../../../Include/Common/output.md), [rendersortrecord](../../../Include/Common/rendersortrecord.md), [resident_event_handler](../../../Include/Common/resident_event_handler.md), [shared_gameslot](../../../Include/Common/shared_gameslot.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [texture_request](../../../Include/Common/texture_request.md), [world](../../../Include/Common/world.md), [instcol_layouts](../../../Include/Engine/Unicol/instcol_layouts.md), [rangenode](../../../Include/Render/rangenode.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md), [events](../events.md), [Source/Engine/session](../session.md)
- Used By: [turretai](../../Ai/Enemies/turretai.md), [Source/Ai/Nav/player](../../Ai/Nav/player.md), [wheel](../../Ai/Nav/wheel.md), [Source/Ai/player](../../Ai/player.md), [player_updateplayercamera](../../Ai/player_updateplayercamera.md), [PLTFMCOL](PLTFMCOL.md), [unicol](unicol.md), [ai](../../ai.md)
- Related Blobs: none
