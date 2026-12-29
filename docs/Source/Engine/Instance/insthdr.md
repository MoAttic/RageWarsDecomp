<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gobjinst.md) | [Up](../../../Home.md) | [Next](simpinst.md)

# insthdr

Source: `Include/Engine/Instance/insthdr.h`, `Source/Engine/Instance/insthdr.c`

## Data

### struct ActorSurfaceSampleVector

```c
struct ActorSurfaceSampleVector
```

Three word sample used to project a position onto the ground.

Behavior:

- Holds an x float, a zero word for the height and a z float.

### struct ActorTargetOffsetResult

```c
struct ActorTargetOffsetResult
```

Offset of an actor from a target, written by Barrel_ComputeTargetOffset.

Behavior:

- The record MUST be 0x3C bytes.

## Functions

### is_held

```c
static inline s32 is_held(char *obj);
```

Reads the held flag of a player actor.

Behavior:

- Returns flag 0x1 for a kind 1 actor and 0 for any other. Writes nothing.

Parameters:

- `obj`: Actor record.

Returns: 1 when the held flag is set on a player actor, otherwise 0.

### Insthdr_BuildActorGroundRotation

```c
CQuatern Insthdr_BuildActorGroundRotation(char *obj);
```

Original bug: The slope from CPlane_GetSlopeAngle is in radians but is capped at 25.0, so the intended 25 degree limit on the lean never applies.

Builds the rotation that tilts an actor to the ground.

Behavior:

- Identity without a ground polygon, when held, for a player with motion state bits 3, or for a controlled player (flags 0x300000) on a wall polygon. A controlled player otherwise gets the halfway blend of the direction tilt and a lean of three quarters of the slope along its yaw. Others get the direction tilt. It writes g_turretAimSine.

Parameters:

- `obj`: Actor record.

Returns: The ground rotation quaternion.

Note: A tilt toward the floor normal is computed and then overwritten by the direction tilt.

### Insthdr_PlayActorGraphSound

```c
void Insthdr_PlayActorGraphSound(void *actor, CVector3 pos, s32 sound, f32 volume);
```

Original bug: For model id 3031 the velocity is passed to the spawn without having been set.

Spawns a model effect for an actor at the navigation graph point nearest a position.

Behavior:

- Finds the graph point nearest pos and spawns the effect there, or at pos when there is none, in g_modelEffectPool, owned by the actor's ground polygon. The velocity is a zero direction scaled by 409.6.

Parameters:

- `actor`: Actor record.
- `pos`: World position to search from.
- `sound`: Model id of the effect to spawn.
- `volume`: Initial lifetime of the effect in fifteenths of a second.

### Insthdr_ResetInstanceRenderIndices

```c
void Insthdr_ResetInstanceRenderIndices(signed char *prop);
```

Resets the three render index bytes of an instance.

Behavior:

- Writes -1 to byte 3 and 0 to bytes 1 and 2.

Parameters:

- `prop`: Instance record of at least 4 bytes.

### Insthdr_GetSharedModelFlag20

```c
s32 Insthdr_GetSharedModelFlag20(void *actorStorage);
```

Reads definition property flag 0x20 of an actor.

Behavior:

- Masks the flag word at definition offset 0x14 with 0x20 for a kind 1 or 4 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x20 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_GetSharedModelFlag40

```c
s32 Insthdr_GetSharedModelFlag40(void *actorStorage);
```

Reads definition property flag 0x40 of an actor.

Behavior:

- Masks the flag word at definition offset 0x14 with 0x40 for a kind 1 or 4 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x40 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_GetModelPropertyFlag1

```c
int Insthdr_GetModelPropertyFlag1(void *other);
```

Reads definition property flag 0x1 of an actor.

Behavior:

- Masks the flag word at definition offset 0x14 with 0x1 for a kind 1 definition. Writes nothing.

Parameters:

- `other`: Actor record with a non-null definition.

Returns: 0x1 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_GetModelPropertyFlag2

```c
int Insthdr_GetModelPropertyFlag2(void *actorStorage);
```

Reads definition property flag 0x2 of an actor.

Behavior:

- Masks the flag word at definition offset 0x14 with 0x2 for a kind 1 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x2 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_GetSharedModelFlag80

```c
s32 Insthdr_GetSharedModelFlag80(void *actorStorage);
```

Reads definition property flag 0x80 of an actor.

Behavior:

- Masks the flag word at definition offset 0x14 with 0x80 for a kind 1 or 4 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x80 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_GetSharedModelFlag100

```c
s32 Insthdr_GetSharedModelFlag100(void *actorStorage);
```

Reads definition property flag 0x100 of an actor.

Behavior:

- Masks the flag word at definition offset 0x14 with 0x100 for a kind 1 or 4 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x100 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_GetModelPropertyFlag200

```c
int Insthdr_GetModelPropertyFlag200(void *actorStorage);
```

Reads definition property flag 0x200 of an actor.

Behavior:

- Masks the flag word at definition offset 0x14 with 0x200 for a kind 1 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x200 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_HasActorTerritory

```c
s32 Insthdr_HasActorTerritory(void *actorStorage);
```

Reads territory flag 0x10 of an actor.

Behavior:

- Masks the flag word at definition offset 0x14 with 0x10 for a kind 1 or 4 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x10 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_IsKindElevenEnabledForLocalMode

```c
s32 Insthdr_IsKindElevenEnabledForLocalMode(void *actorStorage);
```

Tells whether a kind 11 actor is enabled for the current game mode.

Behavior:

- For a kind 11 definition it reads g_gameSettings.local and, when set, the definition's flag 0x1. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: For kind 11, flag 0x1 when the local setting is on and 1 when off; 0 for other kinds.

### Insthdr_GetModelCollisionFlag1

```c
int Insthdr_GetModelCollisionFlag1(void *actorStorage);
```

Reads definition collision option 0x1 of an actor.

Behavior:

- Masks the collision option word at definition offset 0x4C with 0x1 for a kind 1 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x1 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_IsInactiveOrCollisionOption2

```c
s32 Insthdr_IsInactiveOrCollisionOption2(LevelActor *actor);
```

Tells whether an actor is a kind 11, or a kind 1 that is inactive or has collision option 0x2.

Behavior:

- Reads the definition kind, the actor's active field and the collision options. Writes nothing.

Parameters:

- `actor`: Actor with a non-null definition.

Returns: 1 for a kind 11 definition, or a kind 1 definition with active at or below 0 or option 0x2; otherwise 0.

### Insthdr_IsInactiveOrCollisionOption4

```c
s32 Insthdr_IsInactiveOrCollisionOption4(void *actor);
```

Tells whether a kind 1 actor is inactive or has collision option 0x4.

Behavior:

- Reads the definition kind, the actor's active field and the collision options. Writes nothing.

Parameters:

- `actor`: Actor with a non-null definition.

Returns: 1 for a kind 1 definition with active at or below 0 or option 0x4 set; otherwise 0.

### Insthdr_GetModelCollisionFlag8

```c
int Insthdr_GetModelCollisionFlag8(void *actorStorage);
```

Reads definition collision option 0x8 of an actor.

Behavior:

- Masks the collision option word at definition offset 0x4C with 0x8 for a kind 1 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x8 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_IsInactiveOrCollisionOption800

```c
s32 Insthdr_IsInactiveOrCollisionOption800(LevelActor *actor);
```

Tells whether a kind 1 actor is inactive or has collision option 0x800.

Behavior:

- Reads the definition kind, the actor's active field and the collision options. Writes nothing.

Parameters:

- `actor`: Actor with a non-null definition.

Returns: 1 for a kind 1 definition with active at or below 0 or option 0x800 set; otherwise 0.

### Insthdr_GetModelCollisionFlag1000

```c
s32 Insthdr_GetModelCollisionFlag1000(void *actorStorage);
```

Reads definition collision option 0x1000 of an actor.

Behavior:

- Masks the collision option word at definition offset 0x4C with 0x1000 for a kind 1 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x1000 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_IsInactiveOrCollisionOption10

```c
s32 Insthdr_IsInactiveOrCollisionOption10(LevelActor *actor);
```

Tells whether a kind 1 actor is inactive or has collision option 0x10.

Behavior:

- Reads the definition kind, the actor's active field and the collision options. Writes nothing.

Parameters:

- `actor`: Actor with a non-null definition.

Returns: 1 for a kind 1 definition with active at or below 0 or option 0x10 set; otherwise 0.

### Insthdr_GetModelCollisionFlag20

```c
int Insthdr_GetModelCollisionFlag20(void *actorStorage);
```

Reads definition collision option 0x20 of an actor.

Behavior:

- Masks the collision option word at definition offset 0x4C with 0x20 for a kind 1 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x20 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_GetModelCollisionFlag200

```c
s32 Insthdr_GetModelCollisionFlag200(void *actorStorage);
```

Reads definition collision option 0x200 of an actor.

Behavior:

- Masks the collision option word at definition offset 0x4C with 0x200 for a kind 1 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x200 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_GetModelCollisionFlag400

```c
int Insthdr_GetModelCollisionFlag400(void *actorStorage);
```

Reads definition collision option 0x400 of an actor.

Behavior:

- Masks the collision option word at definition offset 0x4C with 0x400 for a kind 1 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x400 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_GetModelCollisionFlag2000

```c
s32 Insthdr_GetModelCollisionFlag2000(void *actorStorage);
```

Reads definition collision option 0x2000 of an actor.

Behavior:

- Masks the collision option word at definition offset 0x4C with 0x2000 for a kind 1 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x2000 when the bit is set, otherwise 0; 0 for other definition kinds.

### Insthdr_GetModelCollisionFlag4000

```c
int Insthdr_GetModelCollisionFlag4000(void *actorStorage);
```

Reads definition collision option 0x4000 of an actor.

Behavior:

- Masks the collision option word at definition offset 0x4C with 0x4000 for a kind 1 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record with a non-null definition.

Returns: 0x4000 when the bit is set, otherwise 0; 0 for other definition kinds.

### InstHdr_GetActorShadowRadius

```c
f32 InstHdr_GetActorShadowRadius(LevelActor *actor);
```

Returns the shadow radius of an actor according to its definition kind.

Behavior:

- Kinds 11, 1 and 5 read a definition field. Kind 2 gives the shape height, or a constant when the shape mode is 0. Kind 8 gives its radius, or a constant when flag 0x1 is set. Writes nothing.

Parameters:

- `actor`: Actor with a non-null definition.

Returns: The radius in world units; g_defaultActorShadowRadius for other kinds.

### InstHdr_GetInactiveActorHeight

```c
f32 InstHdr_GetInactiveActorHeight(LevelActor *actor);
```

Returns the definition height used for an actor by interaction and inactivity code.

Behavior:

- Kind 11 reads its kind11InactiveHeight and kinds 1 and 4 read inactiveHeight. Writes nothing.

Parameters:

- `actor`: Actor with a non-null definition.

Returns: The height in world units, or 0 for other kinds.

### InstHdr_GetActorBaseOffset

```c
f32 InstHdr_GetActorBaseOffset(void *actorStorage);
```

Returns the height offset of an actor above its base.

Behavior:

- Reads the eye height of a kind 1 actor, else the base offset of a kind 0 definition. Writes nothing.

Parameters:

- `actorStorage`: Actor record.

Returns: The offset in world units, or 0.

### InstHdr_GetActorReach

```c
f32 InstHdr_GetActorReach(MeasureObject *object);
```

Returns the reach of an actor according to its definition kind.

Behavior:

- Kinds 11, 1, 4 and 5 read a definition field. A kind 11 controlled player actor with a mount is measured as the mount instead. Otherwise a kind 2 actor expands the packed half float of its model resource. Writes nothing.

Parameters:

- `object`: Actor record with a non-null definition.

Returns: The reach in world units, or 0.

### InstHdr_GetTypeOneResourceValue50

```c
float InstHdr_GetTypeOneResourceValue50(void *object);
```

Returns the float at offset 0x50 of a kind 1 definition.

Behavior:

- Reads the definition kind and its typeOneValue field. Writes nothing.

Parameters:

- `object`: Actor with a non-null definition.

Returns: The field for kind 1, otherwise 0.

### InstHdr_GetActorTerritoryRadius

```c
float InstHdr_GetActorTerritoryRadius(void *object);
```

Returns the territory radius of an actor.

Behavior:

- Reads territoryRadius of a kind 1 definition. Writes nothing.

Parameters:

- `object`: Actor with a non-null definition.

Returns: The radius for kind 1, otherwise 0.

### InstHdr_ProjectPositionToActorGround

```c
void InstHdr_ProjectPositionToActorGround(void *actor, void *position, void *positionOut);
```

Drops a position onto the plane of the actor's ground polygon.

Behavior:

- Writes x and z of the position to the output, then sets its y from the ground polygon at that point.

Parameters:

- `actor`: Actor whose ground polygon is used.
- `position`: Source CVector3.
- `positionOut`: Receives the projected CVector3.

Note: Without a ground polygon the y is Region_GetPolygonHeight's missing-polygon value.

### InstHdr_GetTypeOneItemValue

```c
void *InstHdr_GetTypeOneItemValue(void *actorStorage);
```

Returns the actor a kind 1 actor is attached to.

Behavior:

- Reads the attached pointer of a kind 1 record. Writes nothing.

Parameters:

- `actorStorage`: Actor record.

Returns: The attached actor for kind 1, otherwise 0.

### InstHdr_GetActorMotionState

```c
int InstHdr_GetActorMotionState(void *levelActor);
```

Returns the motion state bits of a player actor.

Behavior:

- Reads the low three bits of motionState for a kind 1 actor. Writes nothing.

Parameters:

- `levelActor`: Actor record.

Returns: 0 to 7; 0 for other actor kinds.

### InstHdr_GetActorGroundHeight

```c
f32 InstHdr_GetActorGroundHeight(Shared_CollisionActor *actor, s32 unusedFlag);
```

Returns the ground height under an actor.

Behavior:

- Reads groundY of a kind 1 actor and the actor's own y otherwise. Writes nothing.

Parameters:

- `actor`: Actor record.
- `unusedFlag`: Unused.

Returns: The world height.

### InstHdr_GetShadowGroundHeight

```c
float InstHdr_GetShadowGroundHeight(Shared_CollisionActor *object, s32 mode);
```

Returns the ground height used to place an actor's shadow.

Behavior:

- Reads groundY of a kind 1 actor and the actor's own y otherwise. Writes nothing.

Parameters:

- `object`: Actor record.
- `mode`: Unused.

Returns: The world height.

### InstHdr_GetEnabledItemValue

```c
void *InstHdr_GetEnabledItemValue(Shared_CollisionActor *item);
```

Returns the actor a kind 1 actor is attached to, when its flags enable it.

Behavior:

- Reads the kind, attached pointer and flags of the record. Writes nothing.

Parameters:

- `item`: Actor record.

Returns: The attached actor for kind 1 with flag 0x1 or 0x2 set, otherwise null.

### InstHdr_GetActorTargetOffset

```c
void InstHdr_GetActorTargetOffset(u8 *player, void *vector);
```

Returns how far a player actor has moved from its motion state position.

Behavior:

- For a kind 1 actor it writes the actor position minus the position saved in its motion state. Others get a zero vector.

Parameters:

- `player`: Actor record; byte 0 is its kind.
- `vector`: Receives the CVector3 offset.

### InstHdr_GetActorTargetHeight

```c
f32 InstHdr_GetActorTargetHeight(u8 *player);
```

Returns how far a player actor has turned from its motion state heading.

Behavior:

- For a kind 1 actor it subtracts the value saved at offset 0x60 of the motion state from the actor heading. Writes nothing.

Parameters:

- `player`: Actor record; byte 0 is its kind.

Returns: The heading difference for kind 1, otherwise 0.

Note: The name says height, but the value is a yaw difference; platform motion adds it to the rider yaw.

### InstHdr_GetActorMotionFlags

```c
int InstHdr_GetActorMotionFlags(void *levelActor);
```

Returns the low motion state bits of a player actor.

Behavior:

- Reads the low three bits of motionState for a kind 1 actor. Writes nothing.

Parameters:

- `levelActor`: Actor record.

Returns: 0 to 7; 0 for other actor kinds.

### InstHdr_CopyActorPositionAndModel

```c
void InstHdr_CopyActorPositionAndModel(struct LevelActor *levelActor, CVector3 t, CVector3 *positionOut, struct Node75 **modelOut, s32 positionMode, s32 modelMode);
```

Returns a position together with the actor's ground polygon.

Behavior:

- Writes the position and the actor's ground polygon to the outputs.

Parameters:

- `levelActor`: Actor whose ground polygon is read.
- `t`: Position to copy.
- `positionOut`: Receives the position.
- `modelOut`: Receives the ground polygon pointer, or 0.
- `positionMode`: Unused.
- `modelMode`: Unused.

### InstHdr_FindActorModelEntry

```c
struct RegionSet *InstHdr_FindActorModelEntry(void *actorStorage);
```

Finds the world record of the ground polygon an actor stands on.

Behavior:

- Looks up the record indexed by the first halfword of the ground polygon in g_world. Writes nothing.

Parameters:

- `actorStorage`: Actor record.

Returns: The record address, or 0 without a ground polygon.

### InstHdr_GetModelRecordValue20

```c
f32 InstHdr_GetModelRecordValue20(struct Shared_PoseActor *object);
```

Returns the scalar of the world record under an actor.

Behavior:

- When the ground polygon has flag 0x1 it looks up its world record and reads the scalar at offset 0x20. Writes nothing.

Parameters:

- `object`: Actor whose surface is read.

Returns: The scalar, or 0 without a surface, flag or record.

### InstHdr_ReturnUnusedActorFloat

```c
float InstHdr_ReturnUnusedActorFloat(void);
```

Constant float stub for callers that need no value.

Behavior:

- Returns 0.0 and has no side effects.

Returns: Always 0.0.

### InstHdr_GetActorTriangleTopOffset

```c
f32 InstHdr_GetActorTriangleTopOffset(void *actor);
```

Pointer hazard: A null ground polygon is dereferenced.

Returns how far the highest vertex of the ground triangle is above the actor.

Behavior:

- Takes the highest of the three vertex heights and subtracts the actor y. Writes nothing.

Parameters:

- `actor`: Actor with a ground polygon.

Returns: Highest vertex height minus actor y.

### InstHdr_GetActorTriangleBottomOffset

```c
f32 InstHdr_GetActorTriangleBottomOffset(void *actor);
```

Pointer hazard: A null ground polygon is dereferenced.

Returns how far the actor is above the lowest vertex of the ground triangle.

Behavior:

- Takes the lowest of the three vertex heights and subtracts it from the actor y. Writes nothing.

Parameters:

- `actor`: Actor with a ground polygon.

Returns: Actor y minus lowest vertex height.

### InstHdr_HasTypeOneFlagOne

```c
s32 InstHdr_HasTypeOneFlagOne(void *actorStorage);
```

Tells whether a player actor is held.

Behavior:

- Reads flag 0x1 of a kind 1 actor. Writes nothing.

Parameters:

- `actorStorage`: Actor record.

Returns: 1 when the flag is set on a kind 1 actor, otherwise 0.

### InstHdr_GetActorType

```c
int InstHdr_GetActorType(void *prop);
```

Returns the type id of an actor.

Behavior:

- Reads the type of a kind 1 actor, else looks up the model id at the actor's model index in g_world. Writes nothing.

Parameters:

- `prop`: Actor record.

Returns: The type or model id.

### InstHdr_GetActorMotionIndex

```c
int InstHdr_GetActorMotionIndex(void *record);
```

Returns the motion index of a player actor.

Behavior:

- Reads motionIndex of a kind 1 actor. Writes nothing.

Parameters:

- `record`: Actor record.

Returns: The motion index, or -1 for other actor kinds.

### InstHdr_ReturnUnusedActorStatus

```c
int InstHdr_ReturnUnusedActorStatus(void *owner);
```

Constant status stub asked about a particle owner.

Behavior:

- Returns 0 without reading the owner.

Parameters:

- `owner`: Unused.

Returns: Always 0.

### InstHdr_ReturnUnusedActorStatusAlternate

```c
int InstHdr_ReturnUnusedActorStatusAlternate(void);
```

Second constant status stub.

Behavior:

- Returns 0 and has no side effects.

Returns: Always 0.

### InstHdr_ReturnUnusedActorQuery

```c
int InstHdr_ReturnUnusedActorQuery(void);
```

Constant query stub for callers that need no value.

Behavior:

- Returns 0 and has no side effects.

Returns: Always 0.

### InstHdr_CanActorCastShadow

```c
s32 InstHdr_CanActorCastShadow(void *actor);
```

Tells whether an actor casts a shadow.

Behavior:

- A controlled player actor (kind 1 with flags 0x300000) casts one, as do definition kinds 1, 2, 5, 8 and 9. Writes nothing.

Parameters:

- `actor`: Actor with a non-null definition.

Returns: 1 when it casts a shadow, otherwise 0.

### InstHdr_HasEnabledMotionHooks

```c
s32 InstHdr_HasEnabledMotionHooks(void *actor);
```

Tells whether a player actor has motion hooks to run.

Behavior:

- Requires a kind 1 actor with flag 0x2000. A hooks record with flag 0x10000 disables them; a missing record does not. Writes nothing.

Parameters:

- `actor`: Actor record.

Returns: 1 when enabled, otherwise 0.

### InstHdr_IsActorControllerActive

```c
s32 InstHdr_IsActorControllerActive(char *actor);
```

Tells whether an actor currently counts as active by its definition kind.

Behavior:

- Kinds 1 and 5 always do. Kind 11 does for a controlled player actor whose controller is enabled or while a cinema sequence is in its time window. Writes nothing.

Parameters:

- `actor`: Actor record with a non-null definition.

Returns: 1 when active, otherwise 0.

### InstHdr_UsesGroundRotation

```c
unsigned int InstHdr_UsesGroundRotation(char *object);
```

Tells whether an actor's definition asks for ground rotation.

Behavior:

- Extracts bit 0x4 of the definition flags. Writes nothing.

Parameters:

- `object`: Actor with a non-null definition.

Returns: 1 when the bit is set, otherwise 0.

### InstHdr_IsDefinitionKindOne

```c
int InstHdr_IsDefinitionKindOne(LevelActor *actor);
```

Tells whether an actor's definition is of kind 1.

Behavior:

- Compares the definition kind with 1. Writes nothing.

Parameters:

- `actor`: Actor with a non-null definition.

Returns: 1 for kind 1, otherwise 0.

### InstHdr_UsesDefaultDefinitionHandling

```c
int InstHdr_UsesDefaultDefinitionHandling(LevelActor *source);
```

Tells whether an actor's definition kind gets the default handling.

Behavior:

- Reads the definition kind. Writes nothing.

Parameters:

- `source`: Actor with a non-null definition.

Returns: 0 for definition kinds 1, 4, 9 and 11, otherwise 1.

---

## Related

- Uses: [Include/Ai/player_layouts](../../../Include/Ai/player_layouts.md), [collision_ray](../../../Include/Anim/collision_ray.md), [actor_header](../../../Include/Common/actor_header.md), [navigation_node_and_route_views](../../../Include/Common/navigation_node_and_route_views.md), [obj](../../../Include/Common/obj.md), [objb](../../../Include/Common/objb.md), [probe](../../../Include/Common/probe.md), [vector](../../../Include/Common/vector.md), [insthdr_layouts](../../../Include/Engine/Instance/insthdr_layouts.md), [Include/Frontend/frontend](../../../Include/Frontend/frontend.md), [types](../../../Include/types.md), [gregion](../gregion.md)
- Used By: [wheel](../../Ai/Nav/wheel.md), [cbarrel](../../Ai/cbarrel.md), [player_updateplayercamera](../../Ai/player_updateplayercamera.md), [PLTFMCOL](../Unicol/PLTFMCOL.md), [unicol](../Unicol/unicol.md), [Source/Engine/session](../session.md)
- Related Blobs: none
