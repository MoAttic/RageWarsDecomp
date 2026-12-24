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

Runs one frame of the world: simulation update, view drawing and the transition overlay.

Behavior:

- Rebuilds the lit geometry key flags from the lighting settings, marking the keys changed when they differ. Rebuilds the visibility lists and, unless frozen or front-end status byte 7 is set, updates effects, actors, elapsed time and trigger timers. It updates particles, draws the views and then unlocks the sector resources and draws the overlay.

Parameters:

- `world`: The Shared_World.

### Scene_UpdateActorsAndRoundState

```c
void Scene_UpdateActorsAndRoundState(Shared_World *world);
```

Updates every registered actor and opens the results screen when the round ends.

Behavior:

- Runs the controller update of the leading kind 2 entries, skipping those flagged 0x40000000, then the mode 13 player update and the round end check, then the controller update of the remaining entries. Actors flagged 0x2000 also get root displacement. Frame time is restored after each, and finished voice sounds are retired.

Parameters:

- `world`: World whose registered actor list is walked.

Note: A round end enables music playback and opens the match results menu for modes 0 and 2 or the achievement results for modes 1, 3 and 4.

### Scene_DrawTransparentObjects

```c
void Scene_DrawTransparentObjects(Shared_World *world, void *camera);
```

Draws the world's translucent geometry and queued objects back to front.

Behavior:

- Calls the cached translucent display list when built, sets clip ratio 1, sorts the drawable list by descending squared camera distance and draws each prop, simple instance or actor inside one model batch.

Parameters:

- `world`: World that holds the cached list and drawables.
- `camera`: Camera used for distance and drawing.

Note: Returns after the cached list when there are no drawables.

### Scene_FindFloorPolygon

```c
s32 Scene_FindFloorPolygon(Shared_World *world, CVector3 *pos);
```

Finds the volume or floor polygon under a position.

Behavior:

- Walks the terrain cells whose x and z bounds hold the position. A polygon with flag 0x40 that contains the point between its floor and ceiling is returned at once; otherwise the containing polygon without that flag nearest in height is returned.

Parameters:

- `world`: World whose model sections hold the polygons and cells.
- `pos`: World position.

Returns: The polygon address as an integer, or 0 when none holds the point or screen image resources are disabled.

### Scene_CollectLevelSwitches

```c
void Scene_CollectLevelSwitches(Shared_World *world);
```

Gathers the level's switch actors into the world's switch list.

Behavior:

- Clears the list, then stores up to 16 actors with definition kind 13. With a stage preset, characters 3380 to 3383 first set definition flag 4 when the preset byte for models 3371 to 3374 is zero, and clear it otherwise or for other models.

Parameters:

- `world`: World whose actors are scanned and whose list is written.

### Scene_LoadLevelResources

```c
void Scene_LoadLevelResources(Shared_World *table, s32 target, s32 allowTransition);
```

Unloads the current level and loads another, leaving the world ready to run.

Behavior:

- Optionally shows the results transition, frees the old level, then loads the level's sections, sky, navigation and actors, initializes the pools, collects the special and tracked actors, updates the actors once and links navigation. World mode steps from 0 to 4; visibility and matrix pool size depend on the stage id.

Parameters:

- `table`: The Shared_World.
- `target`: Level index; one above the directory count is replaced by the last level and cancels the transition.
- `allowTransition`: Nonzero to allow the results transition when a selection spawn is set.

Note: An index equal to the directory count is not clamped.
Note: When the special actor scan ends with fewer than ten found, a random frag tag skin from 0 to 2 is chosen.

### Scene_DispatchEnabledEntityTrigger

```c
void Scene_DispatchEnabledEntityTrigger(Shared_World *world, Entity *entity);
```

Dispatches an entity's trigger when the current level enables it.

Behavior:

- Does nothing when the entity's bit in the level's trigger bit section is clear, or when the entity names a global flag byte that is set. Otherwise calls Link_DispatchTrigger.

Parameters:

- `world`: World that holds the bit sections and level.
- `entity`: Entity with its bit index and global flag number.

### Engine_TestInstanceBit

```c
static inline s32 Engine_TestInstanceBit(Shared_World *world, ObjB *instance);
```

Tests a placed instance's bit in the current level's instance mask.

Behavior:

- Reads section 1 of the level's bit sections; writes nothing.

Parameters:

- `world`: World that holds the bit sections.
- `instance`: Placed instance whose placement id is the bit index.

Returns: 1 when the bit is set, otherwise 0.

### Scene_BuildPlacedInstances

```c
void Scene_BuildPlacedInstances(Shared_World *world, void ***handle);
```

Pointer hazard: The handle is replaced even when the block allocation fails.
Pointer hazard: The volume pointer list holds 128 entries and the volume count is not checked against it.

Expands a grid section's compact records into live props, instances and light volumes.

Behavior:

- Unpacks the resource and builds one block holding the props, simple instances, decoded light volumes and bit set. Instances with their level bit set are flagged, each instance samples the volume lighting at half its height, and the handle's block is replaced.

Parameters:

- `world`: World that supplies the level directories and masks.
- `handle`: Loaded section resource handle.

### Scene_UpdateActorVisibility

```c
void Scene_UpdateActorVisibility(Shared_World *world);
```

Recomputes which actors are visible and rebuilds the world's per-frame actor lists.

Behavior:

- Updates player render resources, then tests each allocated actor flagged 0x100 against the scene mask and camera bounds or distance. It moves the old visible bit into bit 15, sets or clears the visible bit and appends visible actors to the bounded lists, then updates scene effects and advances the kind 1 cursor.

Parameters:

- `world`: World whose actors and lists are updated.

Note: Kind 14 actors are only given the visible bit and are not listed.

### Scene_RequestVisibleGridSections

```c
void Scene_RequestVisibleGridSections(Shared_World *world);
```

Loads the grid sections the cameras can see and lists them as the world's active sectors.

Behavior:

- Narrows the cell range by the camera volume bounds, decodes the visibility grid for the first camera's cell, and requests each unflagged cell that overlaps a camera. Non-empty sections are listed, locked, up to 128, and the sector counts are stored.

Parameters:

- `world`: World that receives the sectors and visibility grid.

Note: Does nothing when there is no camera.

### Scene_BuildCachedGeometry

```c
void Scene_BuildCachedGeometry(Shared_World *world);
```

Pointer hazard: The stack lists hold 3000 resources and 512 props and are not bounds checked.

Records the level's static props into one cached geometry pack.

Behavior:

- Loads every grid section and draws each shown prop into a temporary display list, noting the resources used and the props that still need live drawing. It lowers minimumCollisionY to the lowest prop vertex, copies the three parts into a new pack and rewinds the display list cursor.

Parameters:

- `world`: World that receives the pack and its handle.

Note: The listed resources stay locked until Scene_ReleaseCachedGeometry.

### Scene_DrawCachedOpaqueGeometry

```c
void Scene_DrawCachedOpaqueGeometry(Shared_World *scene, void *camera);
```

Draws the level's static geometry from the cached pack.

Behavior:

- Builds the pack when missing and calls its display list. Once per frame it records two bypassed lists of the live props, without and with flag 4, then calls the first; the second is left for the translucent pass.

Parameters:

- `scene`: World that holds the pack and list pointers.
- `camera`: Camera passed to the prop draws.

Note: Returns without drawing when the pack cannot be built.

### SceneFindShip

```c
static __inline__ s32 SceneFindShip(SceneModelIdTable *table);
```

Finds the ship model, id 51, in a scene model table.

Behavior:

- Reads the table only.

Parameters:

- `table`: Model id table.

Returns: Its index, or -1 when the scene has no ship.

### Scene_DrawVisibleInstances

```c
void Scene_DrawVisibleInstances(Shared_World *world, GameplayCamera *camera);
```

Draws the props and simple instances of the active sectors for one camera.

Behavior:

- In local mode draws only the cached geometry. Otherwise it culls props by scene mask, visibility grid and frustum, updates their fade, draws or defers them, queues event props, draws or defers simple instances and releases the visibility data. Off-screen props get flag 0x200.

Parameters:

- `world`: World with the sectors and lists.
- `camera`: Camera drawn.

Note: US rev 1 also takes the cached path only while the texture variation bypass is off.
Note: The ship prop is queued only when the camera has a player and the game is not local.

---

## Related

- Uses: [farthest](../../Include/Ai/Nav/farthest.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [colorentry](../../Include/Common/colorentry.md), [hud_effects](../../Include/Common/hud_effects.md), [level_actor](../../Include/Common/level_actor.md), [level_goal](../../Include/Common/level_goal.md), [objb](../../Include/Common/objb.md), [player_join_requests](../../Include/Common/player_join_requests.md), [results_text](../../Include/Common/results_text.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [scene_switch](../../Include/Common/scene_switch.md), [sharedplayer](../../Include/Common/sharedplayer.md), [small_records](../../Include/Common/small_records.md), [track_spline](../../Include/Common/track_spline.md), [world](../../Include/Common/world.md), [character_preview](../../Include/Data/CharacterPreview/character_preview.md), [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [Include/Engine/cache](../../Include/Engine/cache.md), [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md), [ovlgame_initializeplayerpool](../../Include/Ovlgame/ovlgame_initializeplayerpool.md), [scene_dispatchandrecyclequeuedtriggers](../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [sceneprimaryactors](../../Include/Scene/sceneprimaryactors.md), [simple_instance_record](../../Include/Scene/simple_instance_record.md), [engine_data_source](../../Include/System/engine_data_source.md), [types](../../Include/types.md), [cbarrel](../Ai/cbarrel.md), [link](link.md), [map](map.md), [Source/Engine/session](session.md)
- Used By: [level_spawn](../../Include/Common/level_spawn.md), [player_controller_reset_views](../../Include/Render/player_controller_reset_views.md), [scene_updateanddrawworld](../../Include/Scene/scene_updateanddrawworld.md), [Source/Menu/Items/scene](../Menu/Items/scene.md), [Source/Ovlgame/scene](../Ovlgame/scene.md)
- Related Blobs: none
