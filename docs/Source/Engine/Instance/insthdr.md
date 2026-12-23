<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gobjinst.md) | [Up](../../../Home.md) | [Next](simpinst.md)

# insthdr

Source: `Include/Engine/Instance/insthdr.h`, `Source/Engine/Instance/insthdr.c`

## Data

### struct InstanceItemValueView

```c
struct InstanceItemValueView
```

View of an instance record that holds an item value.

Behavior:

- Exposes the kind byte, the item value pointer at offset 0x34 and the flag word after it.

### struct ActorSurfaceHeightView

```c
struct ActorSurfaceHeightView
```

View of an actor's surface height state.

Behavior:

- Exposes the base surface height at offset 0x0C and the pointer to the ground triangle at 0x14.

### struct ActorSurfaceSampleVector

```c
struct ActorSurfaceSampleVector
```

Three word sample used to project a position onto the ground.

Behavior:

- Holds an x float, a zero word for the height and a z float.

### struct ActorSurfaceKeyView

```c
struct ActorSurfaceKeyView
```

View of an actor's surface key.

Behavior:

- Exposes the pointer to the state flags of the surface at offset 0x14.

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

Builds the rotation that tilts an actor to the ground slope.

Behavior:

- Returns the identity when the actor has no model, is held, has motion state bits 3 set, or is a player on a sloped polygon. A player actor otherwise measures the slope along its facing, clamps it at 25 and scales it, builds a lean quaternion from it and returns the halfway blend with the direction tilt. Other actors return the direction tilt.

Parameters:

- `obj`: Actor to build for.

Returns: The ground rotation.

### Insthdr_PlayActorGraphSound

```c
void Insthdr_PlayActorGraphSound(void *actor, CVector3 pos, s32 sound, f32 volume);
```

Plays a sound from the nearest graph point to a position.

Behavior:

- Finds the nearest navigation graph point and builds a request with the position and the actor's model as owner. It derives a direction from the point, scales it to a velocity unless the sound is 3031, and spawns the model effect with the sound and volume.

Parameters:

- `actor`: Actor that owns the sound.
- `pos`: Position of the sound.
- `sound`: Sound id.
- `volume`: Volume of the sound.

### Insthdr_ResetInstanceRenderIndices

```c
void Insthdr_ResetInstanceRenderIndices(signed char *prop);
```

Reset three byte-sized fields.

Behavior:

- Sets byte 3 to -1 and bytes 1 and 2 to 0.

Parameters:

- `prop`: Instance bytes.

### Insthdr_GetSharedModelFlag20

```c
s32 Insthdr_GetSharedModelFlag20(void *actorStorage);
```

Reads flag 0x20 of the actor's model.

Behavior:

- Returns the flag for an owner of kind 1 or 4 and zero for other kinds.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_GetSharedModelFlag40

```c
s32 Insthdr_GetSharedModelFlag40(void *actorStorage);
```

Reads flag 0x40 of the actor's model.

Behavior:

- Returns the flag for an owner of kind 1 or 4 and zero for other kinds.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_GetModelPropertyFlag1

```c
int Insthdr_GetModelPropertyFlag1(void *other);
```

Reads property flag 1 of the actor's definition.

Behavior:

- Returns bit 1 of the flag word at offset 0x14 for a kind 1 definition and 0 otherwise.

Parameters:

- `other`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_GetModelPropertyFlag2

```c
int Insthdr_GetModelPropertyFlag2(void *actorStorage);
```

Reads property flag 2 of the actor's definition.

Behavior:

- Returns bit 2 of the flag word at offset 0x14 for a kind 1 definition and 0 otherwise.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_GetSharedModelFlag80

```c
s32 Insthdr_GetSharedModelFlag80(void *actorStorage);
```

Reads flag 0x80 of the actor's model.

Behavior:

- Returns the flag for an owner of kind 1 or 4 and zero for other kinds.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_GetSharedModelFlag100

```c
s32 Insthdr_GetSharedModelFlag100(void *actorStorage);
```

Reads flag 0x100 of the actor's model.

Behavior:

- Returns the flag for an owner of kind 1 or 4 and zero for other kinds.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_GetModelPropertyFlag200

```c
int Insthdr_GetModelPropertyFlag200(void *actorStorage);
```

Reads property flag 0x200 of the actor's definition.

Behavior:

- Returns bit 0x200 of the flag word at offset 0x14 for a kind 1 definition and 0 otherwise.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_HasActorTerritory

```c
s32 Insthdr_HasActorTerritory(void *actorStorage);
```

Tests the territory flag of the actor's model.

Behavior:

- Returns flag 0x10 for an owner of kind 1 or 4 and zero for other kinds.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_IsKindElevenEnabledForLocalMode

```c
s32 Insthdr_IsKindElevenEnabledForLocalMode(void *actorStorage);
```

Tests whether a kind 11 definition is enabled for the current mode.

Behavior:

- For definitions of kind 11 it returns the definition's flag 1 in local mode and 1 otherwise. Other kinds return 0.

Parameters:

- `actorStorage`: Actor record.

Returns: Nonzero when enabled.

### Insthdr_GetModelCollisionFlag1

```c
int Insthdr_GetModelCollisionFlag1(void *actorStorage);
```

Reads collision flag 1 of the actor's definition.

Behavior:

- Returns bit 1 of the collision flag word at offset 0x4C for a kind 1 definition and 0 otherwise.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_IsInactiveOrCollisionOption2

```c
s32 Insthdr_IsInactiveOrCollisionOption2(LevelActor *actor);
```

Tests whether an actor is inactive or has collision option 2.

Behavior:

- A kind 11 definition returns 1. A kind 1 definition returns 1 when the actor is inactive or has collision option 2. Other kinds return 0.

Parameters:

- `actor`: Actor to test.

Returns: 1 or 0.

### Insthdr_IsInactiveOrCollisionOption4

```c
s32 Insthdr_IsInactiveOrCollisionOption4(void *actor);
```

Tests whether an actor is inactive or has collision option 4.

Behavior:

- For a kind 1 definition it returns 1 when the actor is inactive or the definition has collision option 4. Other kinds return 0.

Parameters:

- `actor`: Actor to test.

Returns: 1 or 0.

### Insthdr_GetModelCollisionFlag8

```c
int Insthdr_GetModelCollisionFlag8(void *actorStorage);
```

Reads collision flag 8 of the actor's definition.

Behavior:

- Returns bit 8 of the collision flag word at offset 0x4C for a kind 1 definition and 0 otherwise.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_IsInactiveOrCollisionOption800

```c
s32 Insthdr_IsInactiveOrCollisionOption800(LevelActor *actor);
```

Tests whether an actor is inactive or has collision option 0x800.

Behavior:

- For a kind 1 definition it returns 1 when the actor is inactive or the definition has collision option 0x800. Other kinds return 0.

Parameters:

- `actor`: Actor to test.

Returns: 1 or 0.

### Insthdr_GetModelCollisionFlag1000

```c
s32 Insthdr_GetModelCollisionFlag1000(void *actorStorage);
```

Reads collision flag 0x1000 of the actor's definition.

Behavior:

- Returns bit 0x1000 of the collision flag word at offset 0x4C for a kind 1 definition and 0 otherwise.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_IsInactiveOrCollisionOption10

```c
s32 Insthdr_IsInactiveOrCollisionOption10(LevelActor *actor);
```

Tests whether an actor is inactive or has collision option 0x10.

Behavior:

- For a kind 1 definition it returns 1 when the actor is inactive or the definition has collision option 0x10. Other kinds return 0.

Parameters:

- `actor`: Actor to test.

Returns: 1 or 0.

### Insthdr_GetModelCollisionFlag20

```c
int Insthdr_GetModelCollisionFlag20(void *actorStorage);
```

Reads collision flag 0x20 of the actor's definition.

Behavior:

- Returns bit 0x20 of the collision flag word at offset 0x4C for a kind 1 definition and 0 otherwise.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_GetModelCollisionFlag200

```c
s32 Insthdr_GetModelCollisionFlag200(void *actorStorage);
```

Reads collision flag 0x200 of the actor's definition.

Behavior:

- Returns bit 0x200 of the collision flag word at offset 0x4C for a kind 1 definition and 0 otherwise.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_GetModelCollisionFlag400

```c
int Insthdr_GetModelCollisionFlag400(void *actorStorage);
```

Reads collision flag 0x400 of the actor's definition.

Behavior:

- Returns bit 0x400 of the collision flag word at offset 0x4C for a kind 1 definition and 0 otherwise.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_GetModelCollisionFlag2000

```c
s32 Insthdr_GetModelCollisionFlag2000(void *actorStorage);
```

Reads collision flag 0x2000 of the actor's definition.

Behavior:

- Returns bit 0x2000 of the collision flag word at offset 0x4C for a kind 1 definition and 0 otherwise.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### Insthdr_GetModelCollisionFlag4000

```c
int Insthdr_GetModelCollisionFlag4000(void *actorStorage);
```

Reads collision flag 0x4000 of the actor's definition.

Behavior:

- Returns bit 0x4000 of the collision flag word at offset 0x4C for a kind 1 definition and 0 otherwise.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### InstHdr_GetActorShadowRadius

```c
f32 InstHdr_GetActorShadowRadius(Actor_u1 *actor);
```

Return the vertical offset selected by the actor's current state.

Behavior:

- Selects the radius field of the definition by its kind and returns the default shadow radius for kinds that have none.

Parameters:

- `actor`: Actor to read.

Returns: The shadow radius.

### InstHdr_GetInactiveActorHeight

```c
f32 InstHdr_GetInactiveActorHeight(Actor_u1 *actor);
```

Returns the height of an inactive actor.

Behavior:

- Kind 11 returns its inactive height, kinds 1 and 4 return the height at offset 0x34 and others return 0.

Parameters:

- `actor`: Actor to read.

Returns: The height.

### InstHdr_GetActorBaseOffset

```c
f32 InstHdr_GetActorBaseOffset(void *actorStorage);
```

Returns the height offset of an actor's base.

Behavior:

- Kind 1 actors return their eye height. A kind 0 definition returns its base value and others return 0.

Parameters:

- `actorStorage`: Actor record.

Returns: The offset.

### InstHdr_GetActorReach

```c
f32 InstHdr_GetActorReach(MeasureObject *object);
```

Returns the reach of an actor.

Behavior:

- Reads the reach value from the definition by its kind. A player kind 11 actor that is redirected measures the redirect target instead. A kind 2 actor reads a packed value from its model resource.

Parameters:

- `object`: Actor to read.

Returns: The reach.

### InstHdr_GetTypeOneResourceValue50

```c
float InstHdr_GetTypeOneResourceValue50(void *object);
```

Return a nested float field when the nested record type is one, else zero.

Behavior:

- Returns the value for kind 1 and 0 for other kinds.

Parameters:

- `object`: Actor record.

Returns: The value.

### InstHdr_GetActorTerritoryRadius

```c
float InstHdr_GetActorTerritoryRadius(void *object);
```

Return a nested float field when the nested record type is one, else zero.

Behavior:

- Returns the radius for kind 1 and 0 for other kinds.

Parameters:

- `object`: Actor record.

Returns: The radius.

### InstHdr_ProjectPositionToActorGround

```c
void InstHdr_ProjectPositionToActorGround(void *actor, void *position, void *positionOut);
```

Projects a position onto the ground of an actor's region.

Behavior:

- Copies the x and z of the position with a zero height through InstHdr_CopyActorPositionAndModel, then sets the height from the polygon at that point.

Parameters:

- `actor`: Actor whose region is used.
- `position`: Source position.
- `positionOut`: Receives the projected position.

### InstHdr_GetTypeOneItemValue

```c
int InstHdr_GetTypeOneItemValue(void *actorStorage);
```

Return the item value when the item kind is 1, else 0.

Behavior:

- Returns the value pointer as an integer for kind 1 and 0 otherwise.

Parameters:

- `actorStorage`: Instance record.

Returns: The value.

### InstHdr_GetActorMotionState

```c
int InstHdr_GetActorMotionState(void *levelActor);
```

Return the low three mode bits when the record type is one.

Behavior:

- Returns the low three bits of the motion state for kind 1 actors and 0 otherwise.

Parameters:

- `levelActor`: Actor record.

Returns: The motion state bits.

### InstHdr_GetActorGroundHeight

```c
f32 InstHdr_GetActorGroundHeight(Shared_CollisionActor *actor, s32 unusedFlag);
```

Returns the ground height of an actor.

Behavior:

- Returns the ground y for kind 1 actors and the actor's own y otherwise.

Parameters:

- `actor`: Actor to read.
- `unusedFlag`: Unused.

Returns: The height.

### InstHdr_GetShadowGroundHeight

```c
float InstHdr_GetShadowGroundHeight(Shared_CollisionActor *object, s32 mode);
```

Select one of two float fields according to the leading byte.

Behavior:

- Returns the ground y for kind 1 actors and the actor's own y otherwise.

Parameters:

- `object`: Actor to read.
- `mode`: Unused.

Returns: The height.

### InstHdr_GetEnabledItemValue

```c
void *InstHdr_GetEnabledItemValue(struct InstanceItemValueView *item);
```

Returns the item value when it is enabled.

Behavior:

- Returns the value pointer when the record has kind 1, a value and flags 1 or 2, and null otherwise.

Parameters:

- `item`: Instance record.

Returns: The value, or null.

### InstHdr_GetActorTargetOffset

```c
void InstHdr_GetActorTargetOffset(u8 *player, void *vector);
```

Returns the offset of an actor's aim target.

Behavior:

- For kind 1 actors it computes the target offset and copies its vector. Others get a zero vector.

Parameters:

- `player`: Actor record.
- `vector`: Receives the offset vector.

### InstHdr_GetActorTargetHeight

```c
f32 InstHdr_GetActorTargetHeight(u8 *player);
```

Returns the height of an actor's aim target.

Behavior:

- For kind 1 actors it computes the target offset and returns its height. Others return 0.

Parameters:

- `player`: Actor record.

Returns: The height.

### InstHdr_GetActorMotionFlags

```c
int InstHdr_GetActorMotionFlags(void *levelActor);
```

Return the low three mode bits when the record type is one.

Behavior:

- Returns the low three bits of the motion state for kind 1 actors and 0 otherwise.

Parameters:

- `levelActor`: Actor record.

Returns: The motion flag bits.

### InstHdr_CopyActorPositionAndModel

```c
void InstHdr_CopyActorPositionAndModel(struct LevelActor *levelActor, CVector3 t, CVector3 *positionOut, s32 *modelOut, s32 positionMode, s32 modelMode);
```

Copies a position and the actor's model.

Behavior:

- Writes the position and the actor's model to the outputs. The two mode arguments are not used.

Parameters:

- `levelActor`: Actor whose model is copied.
- `t`: Position to copy.
- `positionOut`: Receives the position.
- `modelOut`: Receives the model.
- `positionMode`: Unused.
- `modelMode`: Unused.

### InstHdr_FindActorModelEntry

```c
int InstHdr_FindActorModelEntry(void *actorStorage);
```

Finds the model record of an actor.

Behavior:

- Returns the world's model record for the actor's model, or 0 without a model.

Parameters:

- `actorStorage`: Actor record.

Returns: The model record address, or 0.

### InstHdr_GetModelRecordValue20

```c
f32 InstHdr_GetModelRecordValue20(struct ActorSurfaceKeyView *object);
```

Returns a scalar of the surface's model record.

Behavior:

- When the surface key has flag 1 it looks up the model record and returns its scalar. Otherwise it returns 0.

Parameters:

- `object`: Surface key view.

Returns: The scalar, or 0.

### InstHdr_ReturnUnusedActorFloat

```c
float InstHdr_ReturnUnusedActorFloat(void);
```

Return zero as the actor float value for callers that need no value.

Behavior:

- Always returns 0.0.

Returns: Zero.

### InstHdr_GetActorTriangleTopOffset

```c
f32 InstHdr_GetActorTriangleTopOffset(void *actor);
```

Returns the distance from the actor's surface to the highest triangle vertex.

Behavior:

- Takes the highest height of the three vertices of the ground triangle and subtracts the actor's base surface height.

Parameters:

- `actor`: Actor with a ground triangle.

Returns: The offset.

### InstHdr_GetActorTriangleBottomOffset

```c
f32 InstHdr_GetActorTriangleBottomOffset(void *actor);
```

Returns the distance from the actor's surface to the lowest triangle vertex.

Behavior:

- Takes the lowest height of the three vertices of the ground triangle and subtracts it from the actor's base surface height.

Parameters:

- `actor`: Actor with a ground triangle.

Returns: The offset.

### InstHdr_HasTypeOneFlagOne

```c
s32 InstHdr_HasTypeOneFlagOne(void *actorStorage);
```

Tests flag 1 of a kind 1 actor.

Behavior:

- Returns 0 for other kinds, otherwise bit 1 of the actor flags.

Parameters:

- `actorStorage`: Actor record.

Returns: The flag bit, or 0.

### InstHdr_GetActorType

```c
int InstHdr_GetActorType(void *prop);
```

Returns the type id of an actor.

Behavior:

- Kind 1 actors return their type. Others return the model id for their model index from the world.

Parameters:

- `prop`: Actor record.

Returns: The type id.

### InstHdr_GetActorMotionIndex

```c
int InstHdr_GetActorMotionIndex(void *record);
```

Return the selected record field, or negative one for another type.

Behavior:

- Returns the motion index for kind 1 actors and -1 otherwise.

Parameters:

- `record`: Actor record.

Returns: The motion index, or -1.

### InstHdr_ReturnUnusedActorStatus

```c
int InstHdr_ReturnUnusedActorStatus(void *owner);
```

Return zero without reading the owner passed by projectile contact handling.

Behavior:

- Always returns 0.

Parameters:

- `owner`: Unused.

Returns: Zero.

### InstHdr_ReturnUnusedActorStatusAlternate

```c
int InstHdr_ReturnUnusedActorStatusAlternate(void);
```

Return zero.

Behavior:

- Always returns 0.

Returns: Zero.

### InstHdr_ReturnUnusedActorQuery

```c
int InstHdr_ReturnUnusedActorQuery(void);
```

Return the empty (zero) result for callers that need no value.

Behavior:

- Always returns 0.

Returns: Zero.

### InstHdr_CanActorCastShadow

```c
s32 InstHdr_CanActorCastShadow(void *actor);
```

Return whether this object is active for its current behavior class.

Behavior:

- Player controlled kind 1 actors cast one. Otherwise the definition kinds 1, 2, 5, 8 and 9 do and the rest do not.

Parameters:

- `actor`: Actor record.

Returns: 1 or 0.

### InstHdr_HasEnabledMotionHooks

```c
s32 InstHdr_HasEnabledMotionHooks(void *actor);
```

Tests whether an actor has motion hooks that are enabled.

Behavior:

- Returns 0 unless the actor is kind 1 with flag 0x2000. It returns 0 when the hooks record has flag 0x10000 and 1 otherwise.

Parameters:

- `actor`: Actor record.

Returns: 1 or 0.

### InstHdr_IsActorControllerActive

```c
s32 InstHdr_IsActorControllerActive(char *actor);
```

Tests whether an actor's controller is active.

Behavior:

- Definition kinds 1 and 5 are always active. Kind 11 is active for a kind 1 player actor whose controller is enabled or during a cinema sequence. Other kinds are not.

Parameters:

- `actor`: Actor record.

Returns: 1 or 0.

### InstHdr_UsesGroundRotation

```c
unsigned int InstHdr_UsesGroundRotation(char *object);
```

Return bit two of the nested state word.

Behavior:

- Returns bit 2 of the definition flags.

Parameters:

- `object`: Actor record.

Returns: 1 or 0.

### InstHdr_IsDefinitionKindOne

```c
int InstHdr_IsDefinitionKindOne(LevelActor *actor);
```

Report whether the object pointed to equals one.

Behavior:

- Compares the definition kind with 1.

Parameters:

- `actor`: Actor record.

Returns: 1 or 0.

### InstHdr_UsesDefaultDefinitionHandling

```c
int InstHdr_UsesDefaultDefinitionHandling(LevelActor *source);
```

Tests whether an actor uses the default definition handling.

Behavior:

- Returns 0 for definition kinds 1, 4, 9 and 11 and 1 for all others.

Parameters:

- `source`: Actor record.

Returns: 1 or 0.

---

## Related

- Uses: [actor_header](../../../Include/Common/actor_header.md), [obj](../../../Include/Common/obj.md), [objb](../../../Include/Common/objb.md), [probe](../../../Include/Common/probe.md), [vector](../../../Include/Common/vector.md), [insthdr_layouts](../../../Include/Engine/Instance/insthdr_layouts.md), [Include/Frontend/frontend](../../../Include/Frontend/frontend.md), [player_movement_scalar_view](../../../Include/Sound/player_movement_scalar_view.md), [types](../../../Include/types.md), [gregion](../gregion.md)
- Used By: [cbarrel](../../Ai/cbarrel.md), [Source/Engine/session](../session.md)
- Related Blobs: none
