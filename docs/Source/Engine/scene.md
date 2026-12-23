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

Updates and draws the world for one frame.

Behavior:

- Updates the lit geometry key flags from the lighting settings, clearing the caches when they changed. It updates the actors and the round state, then draws the active views and updates the static event instances unless the world is frozen. It unlocks the section resources and draws the transition overlay.

Parameters:

- `world`: World.

### Scene_UpdateActorsAndRoundState

```c
void Scene_UpdateActorsAndRoundState(Shared_World *world);
```

Updates every registered actor and the round state.

Behavior:

- Walks the registered actors, running the update of each with its frame time. Actors flagged 0x2000 also update their root displacement. It then retires finished sounds of the voice pool.

Parameters:

- `world`: World.

### Scene_DrawTransparentObjects

```c
void Scene_DrawTransparentObjects(Shared_World *world, void *camera);
```

Draws the transparent objects of the world.

Behavior:

- Calls the cached transparent list when there is one, then draws each drawable object by its kind and flushes the model batch.

Parameters:

- `world`: World.
- `camera`: Camera used.

### Scene_FindFloorPolygon

```c
s32 Scene_FindFloorPolygon(Shared_World *world, CVector3 *pos);
```

Finds the floor polygon under a position.

Behavior:

- Walks the terrain cells that hold the position and returns the highest polygon with flag 0x40 clear that holds it.

Parameters:

- `world`: World.
- `pos`: Position.

Returns: The polygon, or 0.

### Scene_CollectLevelSwitches

```c
void Scene_CollectLevelSwitches(Shared_World *world);
```

Collects the level switch actors of the world.

Behavior:

- Clears the switch list and scans the actors for definitions of type 13, including the stage preset kinds, and stores up to 16 of them.

Parameters:

- `world`: World.

### Scene_LoadLevelResources

```c
void Scene_LoadLevelResources(SceneResourceStateView *table, s32 target, s32 allowTransition);
```

Loads the resources of a level.

Behavior:

- Loads the level's sections, models, actors, sectors and navigation data into the world and initializes its pools, links and views. It sets the world mode to 4 when it ends.

Parameters:

- `table`: World resource state.
- `target`: Level to load.
- `allowTransition`: Nonzero to allow the transition.

### Scene_DispatchEnabledEntityTrigger

```c
void Scene_DispatchEnabledEntityTrigger(Shared_World *world, Entity *entity);
```

Dispatches the trigger of an enabled entity.

Behavior:

- Reads the entity's enable bit from the level's bit sections and returns when the bit is clear or the entity's flag byte is set. Otherwise it dispatches the trigger.

Parameters:

- `world`: World.
- `entity`: Entity.

### Engine_TestInstanceBit

```c
static inline s32 Engine_TestInstanceBit(Shared_World *world, ObjB *instance);
```

No docblock yet.

### Scene_BuildPlacedInstances

```c
void Scene_BuildPlacedInstances(Shared_World *world, void ***handle);
```

Builds the placed instances of a section.

Behavior:

- Sets up the props and simple instances of the section from its records and samples the volume lighting of each simple instance. It replaces the resource block.

Parameters:

- `world`: World.
- `handle`: Section resource handle.

### Scene_UpdateActorVisibility

```c
void Scene_UpdateActorVisibility(Shared_World *world);
```

Updates the visibility of the world's actors.

Behavior:

- For the actors of the current cursor range it tests the scene mask and the view and sets their active state, updates the scene effects and advances the kind 1 cursor, wrapping at the count.

Parameters:

- `world`: World.

### Scene_RequestVisibleGridSections

```c
void Scene_RequestVisibleGridSections(Shared_World *world);
```

Requests the grid sections that cameras can see.

Behavior:

- For each viewer it works out the range of grid cells in view and requests the sector resources of those cells, storing the sector count.

Parameters:

- `world`: World.

### Scene_BuildCachedGeometry

```c
void Scene_BuildCachedGeometry(Shared_World *world);
```

Builds the cached geometry pack of the world.

Behavior:

- Records the resource list, the props and the opaque display commands into the cached geometry pack and restores the display list cursor.

Parameters:

- `world`: World.

### Scene_DrawCachedOpaqueGeometry

```c
void Scene_DrawCachedOpaqueGeometry(Shared_World *scene, void *camera);
```

Draws the world's cached opaque geometry.

Behavior:

- Builds the cached geometry first when it is missing. It calls the cached geometry list and builds the two cached display lists on first use, then calls the first one.

Parameters:

- `scene`: World.
- `camera`: Camera used.

### SceneFindShip

```c
static __inline__ s32 SceneFindShip(SceneModelIdTable *table);
```

No docblock yet.

### Scene_DrawVisibleInstances

```c
void Scene_DrawVisibleInstances(Shared_World *world, GameplayCamera *camera);
```

Draws the instances of the sectors in view.

Behavior:

- In local mode it draws the cached opaque geometry. Otherwise it sets the clip ratios and, for each sector in view, draws the props that pass the scene mask, the visibility grid and the frustum, fades them by distance and queues the translucent ones. It then draws the visible simple instances and flushes the model batch.

Parameters:

- `world`: World.
- `camera`: Camera used.

---

## Related

- Uses: [achieve_match_setup](../../Include/Achieve/achieve_match_setup.md), [farthest](../../Include/Ai/Nav/farthest.md), [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [colorentry](../../Include/Common/colorentry.md), [hud_effects](../../Include/Common/hud_effects.md), [level_actor](../../Include/Common/level_actor.md), [level_goal](../../Include/Common/level_goal.md), [objb](../../Include/Common/objb.md), [player_join_requests](../../Include/Common/player_join_requests.md), [results_text](../../Include/Common/results_text.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [scene_switch](../../Include/Common/scene_switch.md), [sharedplayer](../../Include/Common/sharedplayer.md), [small_records](../../Include/Common/small_records.md), [track_spline](../../Include/Common/track_spline.md), [world](../../Include/Common/world.md), [character_preview](../../Include/Data/CharacterPreview/character_preview.md), [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md), [ovlgame_initializeplayerpool](../../Include/Ovlgame/ovlgame_initializeplayerpool.md), [scene_dispatchandrecyclequeuedtriggers](../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [sceneprimaryactors](../../Include/Scene/sceneprimaryactors.md), [simple_instance_record](../../Include/Scene/simple_instance_record.md), [engine_data_source](../../Include/System/engine_data_source.md), [types](../../Include/types.md), [cbarrel](../Ai/cbarrel.md), [defs](defs.md), [link](link.md), [map](map.md), [Source/Engine/session](session.md)
- Used By: [level_spawn](../../Include/Common/level_spawn.md), [player_controller_reset_views](../../Include/Render/player_controller_reset_views.md), [scene_updateanddrawworld](../../Include/Scene/scene_updateanddrawworld.md), [Source/Menu/Items/scene](../Menu/Items/scene.md), [Source/Ovlgame/scene](../Ovlgame/scene.md)
- Related Blobs: none
