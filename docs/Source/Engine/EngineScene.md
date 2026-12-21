<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Rumble) | [Up](Home) | [Next](SceneEmacText)

# EngineScene

Source: `Include/Engine/scene.h`, `Source/Engine/scene.c`

## Data

### struct StridedTable

```c
struct StridedTable
```

No docblock yet.

### struct FloorCell

```c
struct FloorCell
```

No docblock yet.

### struct AnimationPoseFrameSet

```c
struct AnimationPoseFrameSet
```

No docblock yet.

### struct Shared_SceneActorTables

```c
struct Shared_SceneActorTables
```

No docblock yet.

### struct SceneResourceStateView

```c
struct SceneResourceStateView
```

No docblock yet.

### struct SortEntry

```c
struct SortEntry
```

No docblock yet.

### struct RecordSet

```c
struct RecordSet
```

No docblock yet.

### struct SceneVisibilitySettings

```c
struct SceneVisibilitySettings
```

No docblock yet.

### struct ScenePoint

```c
struct ScenePoint
```

No docblock yet.

### struct SceneStaticSection

```c
struct SceneStaticSection
```

No docblock yet.

## Functions

### Scene_UpdateAndDrawWorld

```c
void Scene_UpdateAndDrawWorld(void *world);
```

No docblock yet.

### Scene_UpdateActorsAndRoundState

```c
void Scene_UpdateActorsAndRoundState(Shared_World *world);
```

No docblock yet.

### Scene_DrawTransparentObjects

```c
void Scene_DrawTransparentObjects(Shared_World *world, void *camera);
```

No docblock yet.

### Scene_FindFloorPolygon

```c
s32 Scene_FindFloorPolygon(Shared_World *world, CVector3 *pos);
```

No docblock yet.

### Scene_CollectLevelSwitches

```c
void Scene_CollectLevelSwitches(Shared_World *world);
```

No docblock yet.

### Scene_LoadLevelResources

```c
void Scene_LoadLevelResources(SceneResourceStateView *table, s32 target, s32 allowTransition);
```

No docblock yet.

### Scene_DispatchEnabledEntityTrigger

```c
void Scene_DispatchEnabledEntityTrigger(Shared_World *world, Entity *entity);
```

No docblock yet.

### Engine_TestInstanceBit

```c
static inline s32 Engine_TestInstanceBit(Shared_World *world, ObjB *instance);
```

No docblock yet.

### Scene_BuildPlacedInstances

```c
void Scene_BuildPlacedInstances(Shared_World *world, void ***handle);
```

No docblock yet.

### Scene_UpdateActorVisibility

```c
void Scene_UpdateActorVisibility(Shared_World *world);
```

No docblock yet.

### Scene_RequestVisibleGridSections

```c
void Scene_RequestVisibleGridSections(Shared_World *world);
```

No docblock yet.

### Scene_BuildCachedGeometry

```c
void Scene_BuildCachedGeometry(Shared_World *world);
```

No docblock yet.

### Scene_DrawCachedOpaqueGeometry

```c
void Scene_DrawCachedOpaqueGeometry(Shared_World *scene, void *camera);
```

No docblock yet.

### SceneFindShip

```c
static __inline__ s32 SceneFindShip(SceneModelIdTable *table);
```

No docblock yet.

### Scene_DrawVisibleInstances

```c
void Scene_DrawVisibleInstances(Shared_World *world, GameplayCamera *camera);
```

No docblock yet.

---

## Related

- Uses: [Animationtriggerdefinition](Animationtriggerdefinition), [Cbarrel](Cbarrel), [CharacterPreview](CharacterPreview), [Colorentry](Colorentry), [Defs](Defs), [EngineDataSource](EngineDataSource), [EngineInstanceStatinstStatinst](EngineInstanceStatinstStatinst), [EngineSession](EngineSession), [FrontendAddressSymbols](FrontendAddressSymbols), [HudEffects](HudEffects), [LevelActor](LevelActor), [LevelGoal](LevelGoal), [Link](Link), [Map](Map), [Objb](Objb), [OvlgameInitializeplayerpool](OvlgameInitializeplayerpool), [PlayerJoinRequests](PlayerJoinRequests), [PlayeraiFindtransientplayer](PlayeraiFindtransientplayer), [ResultsText](ResultsText), [RuntimeDeclarations](RuntimeDeclarations), [SceneDispatchandrecyclequeuedtriggers](SceneDispatchandrecyclequeuedtriggers), [SceneSwitch](SceneSwitch), [Sceneprimaryactors](Sceneprimaryactors), [Sharedplayer](Sharedplayer), [SimpleInstanceRecord](SimpleInstanceRecord), [SmallRecords](SmallRecords), [TrackSpline](TrackSpline), [Types](Types), [World](World)
- Used By: [LevelSpawn](LevelSpawn), [PlayerControllerResetViews](PlayerControllerResetViews), [SceneUpdateanddrawworld](SceneUpdateanddrawworld)
- Related Blobs: none
