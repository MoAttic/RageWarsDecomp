<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gobjinst.md) | [Up](../../../Home.md) | [Next](simpinst.md)

# insthdr

Source: `Include/Engine/Instance/insthdr.h`, `Source/Engine/Instance/insthdr.c`

## Data

### struct InstanceItemValueView

```c
struct InstanceItemValueView
```

No docblock yet.

### struct ActorSurfaceHeightView

```c
struct ActorSurfaceHeightView
```

No docblock yet.

### struct ActorSurfaceSampleVector

```c
struct ActorSurfaceSampleVector
```

No docblock yet.

### struct ActorSurfaceKeyView

```c
struct ActorSurfaceKeyView
```

No docblock yet.

### struct MeasureDefinition

```c
struct MeasureDefinition
```

No docblock yet.

### struct MeasureResource

```c
struct MeasureResource
```

No docblock yet.

### struct MeasureModel

```c
struct MeasureModel
```

No docblock yet.

### struct MeasureOwner

```c
struct MeasureOwner
```

No docblock yet.

### struct MeasureObject

```c
struct MeasureObject
```

No docblock yet.

### struct ActorTargetOffsetResult

```c
struct ActorTargetOffsetResult
```

No docblock yet.

## Functions

### is_held

```c
static inline s32 is_held(char *obj);
```

No docblock yet.

### Insthdr_BuildActorGroundRotation

```c
CQuatern Insthdr_BuildActorGroundRotation(char *obj);
```

No docblock yet.

### Insthdr_PlayActorGraphSound

```c
void Insthdr_PlayActorGraphSound(void *actor, CVector3 pos, s32 sound, f32 volume);
```

No docblock yet.

### Insthdr_ResetInstanceRenderIndices

```c
void Insthdr_ResetInstanceRenderIndices(signed char *prop);
```

Reset three byte-sized fields.

### Insthdr_GetSharedModelFlag20

```c
s32 Insthdr_GetSharedModelFlag20(void *actorStorage);
```

No docblock yet.

### Insthdr_GetSharedModelFlag40

```c
s32 Insthdr_GetSharedModelFlag40(void *actorStorage);
```

No docblock yet.

### Insthdr_GetModelPropertyFlag1

```c
int Insthdr_GetModelPropertyFlag1(void *other);
```

No docblock yet.

### Insthdr_GetModelPropertyFlag2

```c
int Insthdr_GetModelPropertyFlag2(void *actorStorage);
```

No docblock yet.

### Insthdr_GetSharedModelFlag80

```c
s32 Insthdr_GetSharedModelFlag80(void *actorStorage);
```

No docblock yet.

### Insthdr_GetSharedModelFlag100

```c
s32 Insthdr_GetSharedModelFlag100(void *actorStorage);
```

No docblock yet.

### Insthdr_GetModelPropertyFlag200

```c
int Insthdr_GetModelPropertyFlag200(void *actorStorage);
```

No docblock yet.

### Insthdr_HasActorTerritory

```c
s32 Insthdr_HasActorTerritory(void *actorStorage);
```

No docblock yet.

### Insthdr_IsKindElevenEnabledForLocalMode

```c
s32 Insthdr_IsKindElevenEnabledForLocalMode(void *actorStorage);
```

No docblock yet.

### Insthdr_GetModelCollisionFlag1

```c
int Insthdr_GetModelCollisionFlag1(void *actorStorage);
```

No docblock yet.

### Insthdr_IsInactiveOrCollisionOption2

```c
s32 Insthdr_IsInactiveOrCollisionOption2(LevelActor *actor);
```

No docblock yet.

### Insthdr_IsInactiveOrCollisionOption4

```c
s32 Insthdr_IsInactiveOrCollisionOption4(void *actor);
```

No docblock yet.

### Insthdr_GetModelCollisionFlag8

```c
int Insthdr_GetModelCollisionFlag8(void *actorStorage);
```

No docblock yet.

### Insthdr_IsInactiveOrCollisionOption800

```c
s32 Insthdr_IsInactiveOrCollisionOption800(LevelActor *actor);
```

No docblock yet.

### Insthdr_GetModelCollisionFlag1000

```c
s32 Insthdr_GetModelCollisionFlag1000(void *actorStorage);
```

No docblock yet.

### Insthdr_IsInactiveOrCollisionOption10

```c
s32 Insthdr_IsInactiveOrCollisionOption10(LevelActor *actor);
```

No docblock yet.

### Insthdr_GetModelCollisionFlag20

```c
int Insthdr_GetModelCollisionFlag20(void *actorStorage);
```

No docblock yet.

### Insthdr_GetModelCollisionFlag200

```c
s32 Insthdr_GetModelCollisionFlag200(void *actorStorage);
```

No docblock yet.

### Insthdr_GetModelCollisionFlag400

```c
int Insthdr_GetModelCollisionFlag400(void *actorStorage);
```

No docblock yet.

### Insthdr_GetModelCollisionFlag2000

```c
s32 Insthdr_GetModelCollisionFlag2000(void *actorStorage);
```

No docblock yet.

### Insthdr_GetModelCollisionFlag4000

```c
int Insthdr_GetModelCollisionFlag4000(void *actorStorage);
```

No docblock yet.

### InstHdr_GetActorShadowRadius

```c
f32 InstHdr_GetActorShadowRadius(Actor_u1 *actor);
```

Return the vertical offset selected by the actor's current state.

### InstHdr_GetInactiveActorHeight

```c
f32 InstHdr_GetInactiveActorHeight(Actor_u1 *actor);
```

No docblock yet.

### InstHdr_GetActorBaseOffset

```c
f32 InstHdr_GetActorBaseOffset(void *actorStorage);
```

No docblock yet.

### InstHdr_GetActorReach

```c
f32 InstHdr_GetActorReach(MeasureObject *object);
```

No docblock yet.

### InstHdr_GetTypeOneResourceValue50

```c
float InstHdr_GetTypeOneResourceValue50(void *object);
```

Return a nested float field when the nested record type is one, else zero.

### InstHdr_GetActorTerritoryRadius

```c
float InstHdr_GetActorTerritoryRadius(void *object);
```

Return a nested float field when the nested record type is one, else zero.

### InstHdr_ProjectPositionToActorGround

```c
void InstHdr_ProjectPositionToActorGround(void *actor, void *position, void *positionOut);
```

No docblock yet.

### InstHdr_GetTypeOneItemValue

```c
int InstHdr_GetTypeOneItemValue(void *actorStorage);
```

Return the item value when the item kind is 1, else 0.

### InstHdr_GetActorMotionState

```c
int InstHdr_GetActorMotionState(void *levelActor);
```

Return the low three mode bits when the record type is one.

### InstHdr_GetActorGroundHeight

```c
f32 InstHdr_GetActorGroundHeight(Shared_CollisionActor *actor, s32 unusedFlag);
```

No docblock yet.

### InstHdr_GetShadowGroundHeight

```c
float InstHdr_GetShadowGroundHeight(Shared_CollisionActor *object, s32 mode);
```

Select one of two float fields according to the leading byte.

### InstHdr_GetEnabledItemValue

```c
void *InstHdr_GetEnabledItemValue(struct InstanceItemValueView *item);
```

No docblock yet.

### InstHdr_GetActorTargetOffset

```c
void InstHdr_GetActorTargetOffset(u8 *player, void *vector);
```

No docblock yet.

### InstHdr_GetActorTargetHeight

```c
f32 InstHdr_GetActorTargetHeight(u8 *player);
```

No docblock yet.

### InstHdr_GetActorMotionFlags

```c
int InstHdr_GetActorMotionFlags(void *levelActor);
```

Return the low three mode bits when the record type is one.

### InstHdr_CopyActorPositionAndModel

```c
void InstHdr_CopyActorPositionAndModel(struct LevelActor *levelActor, CVector3 t, CVector3 *positionOut, s32 *modelOut, s32 positionMode, s32 modelMode);
```

No docblock yet.

### InstHdr_FindActorModelEntry

```c
int InstHdr_FindActorModelEntry(void *actorStorage);
```

No docblock yet.

### InstHdr_GetModelRecordValue20

```c
f32 InstHdr_GetModelRecordValue20(struct ActorSurfaceKeyView *object);
```

No docblock yet.

### InstHdr_ReturnUnusedActorFloat

```c
float InstHdr_ReturnUnusedActorFloat(void);
```

Return zero as the actor float value for callers that need no value.

### InstHdr_GetActorTriangleTopOffset

```c
f32 InstHdr_GetActorTriangleTopOffset(void *actor);
```

No docblock yet.

### InstHdr_GetActorTriangleBottomOffset

```c
f32 InstHdr_GetActorTriangleBottomOffset(void *actor);
```

No docblock yet.

### InstHdr_HasTypeOneFlagOne

```c
s32 InstHdr_HasTypeOneFlagOne(void *actorStorage);
```

No docblock yet.

### InstHdr_GetActorType

```c
int InstHdr_GetActorType(void *prop);
```

No docblock yet.

### InstHdr_GetActorMotionIndex

```c
int InstHdr_GetActorMotionIndex(void *record);
```

Return the selected record field, or negative one for another type.

### InstHdr_ReturnUnusedActorStatus

```c
int InstHdr_ReturnUnusedActorStatus(void *owner);
```

Return zero without reading the owner passed by projectile contact handling.

### InstHdr_ReturnUnusedActorStatusAlternate

```c
int InstHdr_ReturnUnusedActorStatusAlternate(void);
```

Return zero.

### InstHdr_ReturnUnusedActorQuery

```c
int InstHdr_ReturnUnusedActorQuery(void);
```

Return the empty (zero) result for callers that need no value.

### InstHdr_CanActorCastShadow

```c
s32 InstHdr_CanActorCastShadow(void *actor);
```

Return whether this object is active for its current behavior class.

### InstHdr_HasEnabledMotionHooks

```c
s32 InstHdr_HasEnabledMotionHooks(void *actor);
```

No docblock yet.

### InstHdr_IsActorControllerActive

```c
s32 InstHdr_IsActorControllerActive(char *actor);
```

No docblock yet.

### InstHdr_UsesGroundRotation

```c
unsigned int InstHdr_UsesGroundRotation(char *object);
```

Return bit two of the nested state word.

### InstHdr_IsDefinitionKindOne

```c
int InstHdr_IsDefinitionKindOne(LevelActor *actor);
```

Report whether the object pointed to equals one.

### InstHdr_UsesDefaultDefinitionHandling

```c
int InstHdr_UsesDefaultDefinitionHandling(LevelActor *source);
```

No docblock yet.

---

## Related

- Uses: [actor_header](../../../Include/Common/actor_header.md), [obj](../../../Include/Common/obj.md), [objb](../../../Include/Common/objb.md), [probe](../../../Include/Common/probe.md), [vector](../../../Include/Common/vector.md), [Include/Frontend/frontend](../../../Include/Frontend/frontend.md), [player_movement_scalar_view](../../../Include/Sound/player_movement_scalar_view.md), [types](../../../Include/types.md), [gregion](../gregion.md)
- Used By: [cbarrel](../../Ai/cbarrel.md), [Source/Engine/session](../session.md)
- Related Blobs: none
