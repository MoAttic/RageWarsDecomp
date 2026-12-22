<!-- cakeunbake:generated, do not edit by hand -->

[Prev](collide.md) | [Up](../../../Home.md) | [Next](plane.md)

# instcol

Source: `Include/Engine/Unicol/instcol.h`, `Source/Engine/Unicol/instcol.c`

## Data

### struct Query

```c
struct Query
```

No docblock yet.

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

### struct HitOwner

```c
struct HitOwner
```

No docblock yet.

### struct HitSelf

```c
struct HitSelf
```

No docblock yet.

## Functions

### Anim_GetContactRadius

```c
static inline f32 Anim_GetContactRadius(struct Query *sweep, f32 actorRadius);
```

No docblock yet.

### Anim_GetSurfaceKind

```c
static inline s8 Anim_GetSurfaceKind(LevelActor *entity);
```

No docblock yet.

### Instcol_TestEntityContact

```c
void Instcol_TestEntityContact(ActorMotion *motion, struct Query *sweep, LevelActor *entity);
```

No docblock yet.

### CInstanceCollision_TraceInteractiveActors

```c
void CInstanceCollision_TraceInteractiveActors(char *obj);
```

No docblock yet.

### CInstanceCollision_BuildSweepQuery

```c
void CInstanceCollision_BuildSweepQuery(ActorMotion *motion, f32 *queryStorage);
```

No docblock yet.

### CInstanceCollision_TestBoxFaces

```c
s32 CInstanceCollision_TestBoxFaces(BoxContactRay *ray, void *bounds, BoxContactActor *actor, CVector3 *origin, CVector3 *vertices, BoxContactTransform *transform, s32 index);
```

No docblock yet.

### CInstanceCollision_TraceActorBounds

```c
void CInstanceCollision_TraceActorBounds(BoxContactRay *ray, BoxContactActor *actor, CVector3 *origin, Box *bounds);
```

No docblock yet.

### InstCol_ProcessEntityContacts

```c
void InstCol_ProcessEntityContacts(HitSelf *self);
```

No docblock yet.

### CCollision_ExpandBoxCoordinates

```c
void CCollision_ExpandBoxCoordinates(float *s, float *d);
```

Expand six source floats into the fixed 24-float vertex pattern.

### CRenderSortRecord_Swap

```c
void CRenderSortRecord_Swap(RenderSortRecord *left, RenderSortRecord *right);
```

Swap two eight-byte pairs.

### CRenderSortRecord_CompareDepth

```c
int CRenderSortRecord_CompareDepth(RenderSortRecord *left, RenderSortRecord *right);
```

Order two render-sort records by depth.

---

## Related

- Uses: [approachlocation](../../../Include/Common/approachlocation.md), [box_contact](../../../Include/Common/box_contact.md), [level_actor](../../../Include/Common/level_actor.md), [objb](../../../Include/Common/objb.md), [output](../../../Include/Common/output.md), [rendersortrecord](../../../Include/Common/rendersortrecord.md), [resident_event_handler](../../../Include/Common/resident_event_handler.md), [shared_gameslot](../../../Include/Common/shared_gameslot.md), [sharedplayer](../../../Include/Common/sharedplayer.md), [texture_request](../../../Include/Common/texture_request.md), [world](../../../Include/Common/world.md), [rangenode](../../../Include/Render/rangenode.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md), [events](../events.md)
- Used By: [turretai](../../Ai/Enemies/turretai.md), [Source/Ai/Nav/player](../../Ai/Nav/player.md), [wheel](../../Ai/Nav/wheel.md), [Source/Ai/player](../../Ai/player.md), [player_updateplayercamera](../../Ai/player_updateplayercamera.md), [PLTFMCOL](PLTFMCOL.md), [unicol](unicol.md), [ai](../../ai.md)
- Related Blobs: none
