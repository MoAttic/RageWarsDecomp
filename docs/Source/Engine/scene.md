<!-- cakeunbake:generated, do not edit by hand -->

[Prev](rumble.md) | [Up](../../Home.md) | [Next](sched.md)

# scene

Source: `Include/Engine/scene.h`, `Source/Engine/scene.c`

## Data

### struct StridedTable

```c
struct StridedTable
```

Table of fixed-size records.

Behavior:

- Holds the byte stride of one record, the number of records, and the first byte of the record data.

### struct FloorCell

```c
struct FloorCell
```

One cell of the floor grid.

Behavior:

- Holds the x and z bounds of the cell and the number of floor polygons that lie inside them.

### struct AnimationPoseFrameSet

```c
struct AnimationPoseFrameSet
```

Set of animation pose frames.

Behavior:

- Holds the byte stride of one frame, the number of frames, and the first frame.

### struct Shared_SceneActorTables

```c
struct Shared_SceneActorTables
```

Actor tables of a scene.

Behavior:

- Holds the ten kind tables, the primary actor tables and the table of the last kind, 0x40 bytes in all.

### struct SceneResourceStateView

```c
struct SceneResourceStateView
```

Resource state that the level resource loader keeps in the scene.

Behavior:

- Holds the load stage, the level, scene and visibility directory keys, the directory and resource pointers, the scene index slot, and the grid bounds and collision data of the loaded level.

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

- Uses: [achieve_match_setup](../../Include/Achieve/achieve_match_setup.md), [farthest](../../Include/Ai/Nav/farthest.md), [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [colorentry](../../Include/Common/colorentry.md), [hud_effects](../../Include/Common/hud_effects.md), [level_actor](../../Include/Common/level_actor.md), [level_goal](../../Include/Common/level_goal.md), [objb](../../Include/Common/objb.md), [player_join_requests](../../Include/Common/player_join_requests.md), [results_text](../../Include/Common/results_text.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [scene_switch](../../Include/Common/scene_switch.md), [sharedplayer](../../Include/Common/sharedplayer.md), [small_records](../../Include/Common/small_records.md), [track_spline](../../Include/Common/track_spline.md), [world](../../Include/Common/world.md), [character_preview](../../Include/Data/CharacterPreview/character_preview.md), [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md), [ovlgame_initializeplayerpool](../../Include/Ovlgame/ovlgame_initializeplayerpool.md), [scene_dispatchandrecyclequeuedtriggers](../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [sceneprimaryactors](../../Include/Scene/sceneprimaryactors.md), [simple_instance_record](../../Include/Scene/simple_instance_record.md), [engine_data_source](../../Include/System/engine_data_source.md), [types](../../Include/types.md), [cbarrel](../Ai/cbarrel.md), [defs](defs.md), [link](link.md), [map](map.md), [Source/Engine/session](session.md)
- Used By: [level_spawn](../../Include/Common/level_spawn.md), [player_controller_reset_views](../../Include/Render/player_controller_reset_views.md), [scene_updateanddrawworld](../../Include/Scene/scene_updateanddrawworld.md), [Source/Menu/Items/scene](../Menu/Items/scene.md), [Source/Ovlgame/scene](../Ovlgame/scene.md)
- Related Blobs: none
