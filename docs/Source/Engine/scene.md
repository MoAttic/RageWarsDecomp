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

### struct ResultsText

```c
struct ResultsText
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

### Scene_FindLightVolumes

```c
void Scene_FindLightVolumes(Shared_World *world, CVector3 *point, SceneLightVolume **volumes, s32 *total);
```

Gathers the light volumes of the sector that holds a point.

Behavior:

- Takes the first active sector whose x and z extent holds the point and collects the volumes whose bounds contain it.

Parameters:

- `world`: World with the active sectors.
- `point`: World position.
- `volumes`: Receives the volume pointers; MUST hold 10.
- `total`: Receives the count, 0 outside every sector.

### sampleDot

```c
static inline f32 sampleDot(CVector3 *a, f32 *b, s32 index);
```

Dots a vector with one stored sample direction.

Behavior:

- Pure read.

Parameters:

- `a`: Vector.
- `b`: Base of the sample buffer; directions start at element 128.
- `index`: Element offset of the direction, three per sample.

Returns: The dot product.

### Scene_SampleVolumeLighting

```c
void Scene_SampleVolumeLighting(SceneLightVolume **volumes, s32 count, CVector3 *position, Shared_ParticleLighting *lighting);
```

Blends a set of light volumes into the ambient, diffuse and direction lighting of a point.

Behavior:

- Evaluates each volume, accumulating a weighted dominant direction and ambient and diffuse colours, including the animated level of animated volumes. Results are clamped to 5 through 255, brightened toward 255 by lightingGamma and stored with the direction times 127.

Parameters:

- `volumes`: Volumes around the point.
- `count`: Number of volumes; MUST NOT exceed 128.
- `position`: World position being lit.
- `lighting`: Receives ambient, diffuse, their copies and the direction.

Note: Settings flag 0x4000 gives black with direction (127, 0, 0). Only the last animated volume adds its animated diffuse.

### Scene_UpdateMovementTriggers

```c
void Scene_UpdateMovementTriggers(Shared_World *world, LevelActor *actor, CVector3 *before, CVector3 *after);
```

Fires the movement triggers an actor crosses between two positions.

Behavior:

- For kind 11 and kind 1 actors it tests the flagged actors in the xz plane. Kind 6 rings request state 0 on crossing the enter radius inward and state 1 crossing the exit radius outward. Kinds 10 and 7 request state 1 while inside their radius with overlapping height; kind 10 first shows its message.

Parameters:

- `world`: World that lists the triggers.
- `actor`: Actor that moved.
- `before`: Position before the move.
- `after`: Position after the move.

Note: Returns when the position did not change.

### transitionId

```c
static inline s32 transitionId(Shared_World *scene);
```

Picks the level index a transition loads.

Behavior:

- Reads the world only.

Parameters:

- `scene`: World.

Returns: The selection spawn kind when selection flags are set, otherwise the second selection value.

### Scene_UpdateSelectionTransition

```c
void Scene_UpdateSelectionTransition(Shared_World *scene);
```

Advances the level change fade and loads the next level at its midpoint.

Behavior:

- In state 1 the timer rises to the fade duration, then the level selection is resolved, the level is loaded and an option change message may be posted. In state 2 the timer falls to zero and the world unfreezes.

Parameters:

- `scene`: World whose frozen state and timer are stepped.

Note: A negative pending level loads its complement without a selection spawn; value 999 requests track key 400.

### copyLevelName

```c
static inline void copyLevelName(Shared_World *world, s32 level, char *out, s32 limit);
```

Copies a level's name out of its index pack.

Behavior:

- Loads the level index and name section, copies at most limit bytes and releases them; the index of the current level is kept.

Parameters:

- `world`: World with the level directory.
- `level`: Level index.
- `out`: Receives the bytes; no terminator is added.
- `limit`: Maximum bytes to copy.

### findLevelChallenge

```c
static inline LevelChallenge *findLevelChallenge(Shared_World *world, s32 level);
```

Gets the challenge record of a level, loading and caching it when needed.

Behavior:

- When another level is cached it releases it and requests this level's challenge block, updating the world's cached handle and key.

Parameters:

- `world`: World that caches the block.
- `level`: Level index.

Returns: The challenge record, or 0 when it cannot be loaded.

### Scene_ShowResultsGoal

```c
void Scene_ShowResultsGoal(void);
```

Pointer hazard: In mode 4 the challenge record is used without a null check.

Queues the cinema messages that name the level and describe its goal.

Behavior:

- Clears the messages and adds the selected level's name. Unless the controller mode is 0 it adds the goal line for the goal kind and the mode's extra lines: lives, time limit, challenge character or mode message.

### Scene_GetLinkedResourceSection

```c
char *Scene_GetLinkedResourceSection(Shared_World *world, s32 resourceId);
```

Gets one section of the world's object pack.

Behavior:

- Reads only.

Parameters:

- `world`: World with the object sections.
- `resourceId`: Section index.

Returns: The section address.

### Scene_GetStridedWorldRecord

```c
void *Scene_GetStridedWorldRecord(struct Shared_World *object, int index);
```

Gets an indexed record of the world's record table.

Behavior:

- Computes the address from the table stride; no bounds check.

Parameters:

- `object`: World with the table.
- `index`: Record index.

Returns: The record address.

### Scene_DrawOpaqueActors

```c
void Scene_DrawOpaqueActors(Shared_World *scene, void *camera);
```

Draws the registered actors that need no sorting and defers the rest.

Behavior:

- Sets clip ratio 5 and, in one model batch, draws each registered actor without flag 4; actors with it are added to the drawable list while it holds fewer than 64.

Parameters:

- `scene`: World with the registered actors.
- `camera`: Camera passed to the actor draw.

### Scene_DrawWorldParticles

```c
void Scene_DrawWorldParticles(s32 world, s32 view);
```

Draws the world's particle render list.

Behavior:

- Sets clip ratio 1 and draws the list inside one model batch.

Parameters:

- `world`: Address of the world.
- `view`: View passed to the particle draw.

### Scene_FindModelIdIndex

```c
s32 Scene_FindModelIdIndex(struct Shared_World *world, s32 modelId);
```

Finds the index of a model id in the scene's model table.

Behavior:

- Reads the table only.

Parameters:

- `world`: World with the model id table.
- `modelId`: Id, compared as 16 bits.

Returns: The index, or -1.

### Scene_GetModelIdAtIndex

```c
int Scene_GetModelIdAtIndex(Shared_World *world, int modelIndex);
```

Gets the model id stored at a model table index.

Behavior:

- Reads the table without a bounds check.

Parameters:

- `world`: World with the model id table.
- `modelIndex`: Table index.

Returns: The model id.

### find

```c
static inline s32 find(SceneModelIdTable *table,u16 id);
```

Searches a model table for an id.

Behavior:

- Reads the table only.

Parameters:

- `table`: Model id table.
- `id`: Model id.

Returns: The index, or -1.

### Scene_ChangeInstanceModel

```c
void Scene_ChangeInstanceModel(Shared_World *modelBank,ObjectSceneChangeInstanceModel *draw,s32 modelId,s32 extra);
```

Switches an object to another model of the level and loads it.

Behavior:

- When the id differs and is in the model table, stores the index and id and calls Gobjinst_LoadModel.

Parameters:

- `modelBank`: World with the model table and directory.
- `draw`: Object to change.
- `modelId`: New model id.
- `extra`: Passed to the model load.

### Scene_GetModelRecordByIndexPointer

```c
void *Scene_GetModelRecordByIndexPointer(Shared_World *world, u16 *modelIndex);
```

Gets the 100-byte record of model section 0 named by a stored index.

Behavior:

- Reads only; the index is not bounds checked.

Parameters:

- `world`: World with the model sections.
- `modelIndex`: Address of the 16-bit index, or null.

Returns: The record address, or 0 for a null pointer.

### Scene_GetModelSectionTwoIndex

```c
u32 Scene_GetModelSectionTwoIndex(Shared_World *world, s32 modelId);
```

Converts the address of a 32-byte record of model section 2 to its index.

Behavior:

- Reads the section base only.

Parameters:

- `world`: World with the model sections.
- `modelId`: Record address, or 0.

Returns: The index, or 0xFFFFFFFF for 0.

### Scene_GetModelSectionTwoRecord

```c
s32 Scene_GetModelSectionTwoRecord(Shared_World *world, s32 modelId);
```

Gets the address of a 32-byte record of model section 2.

Behavior:

- Reads only.

Parameters:

- `world`: World with the model sections.
- `modelId`: Record index.

Returns: The record address as an integer, or 0 when the index is out of range.

### Scene_SetSecondaryLevelBit

```c
void Scene_SetSecondaryLevelBit(struct Shared_World *world, s32 index, s32 bitIndex, s32 enabled);
```

Sets or clears a state bit of a level in the secondary bit sections.

Behavior:

- Writes one bit of section 0 of the level's secondary masks, without a bounds check.

Parameters:

- `world`: World with the secondary sections.
- `index`: Level index.
- `bitIndex`: Bit number.
- `enabled`: Nonzero sets the bit, zero clears it.

### Scene_EmptyHandlerAfterSetSecondaryLevelBit

```c
void Scene_EmptyHandlerAfterSetSecondaryLevelBit(void);
```

Does nothing.

Behavior:

- No effect.

### Scene_SetCurrentSecondaryLevelBit

```c
void Scene_SetCurrentSecondaryLevelBit(struct Shared_World *world, s32 bitIndex, s32 enabled);
```

Sets or clears a state bit of the current level in the secondary bit sections.

Behavior:

- Writes one bit of section 0 of the current level's secondary masks, without a bounds check.

Parameters:

- `world`: World with the secondary sections and level.
- `bitIndex`: Bit number.
- `enabled`: Nonzero sets the bit, zero clears it.

### Scene_TestCurrentSecondaryLevelBit

```c
s32 Scene_TestCurrentSecondaryLevelBit(struct Shared_World *world, s32 bitIndex);
```

Tests a state bit of the current level in the secondary bit sections.

Behavior:

- Reads only, without a bounds check.

Parameters:

- `world`: World with the secondary sections and level.
- `bitIndex`: Bit number.

Returns: 1 when set, otherwise 0.

### Scene_SetLevelActorStateBit

```c
void Scene_SetLevelActorStateBit(void *world, s32 index, s32 actorIndex, s32 enabled);
```

Sets or clears the saved state bit of a level actor.

Behavior:

- Writes section 0 of the level's bit sections. Does nothing in world mode 2, or for a current-level actor of definition kind 9 or 10 with flag 0x200.

Parameters:

- `world`: World with the bit sections and actors.
- `index`: Level index.
- `actorIndex`: Actor index, the bit number.
- `enabled`: Nonzero sets the bit, zero clears it.

### Scene_SetRecordBitForLevel

```c
void Scene_SetRecordBitForLevel(Shared_World *worldState, s32 index, s32 recordBitIndex, s32 enabled);
```

Sets or clears an instance bit of a level.

Behavior:

- Writes one bit of section 1 of the level's bit sections, without a bounds check.

Parameters:

- `worldState`: World with the bit sections.
- `index`: Level index.
- `recordBitIndex`: Bit number.
- `enabled`: Nonzero sets the bit, zero clears it.

### Scene_SetLevelRecordStateBit

```c
void Scene_SetLevelRecordStateBit(void *world, struct ObjB *levelBitRecord, s32 recordIndex);
```

Sets or clears the current level's bit for a placed instance.

Behavior:

- Writes the bit at the instance's placement id in section 1.

Parameters:

- `world`: World with the bit sections and level.
- `levelBitRecord`: Placed instance.
- `recordIndex`: Nonzero sets the bit, zero clears it; despite the name it is not an index.

### Scene_TestLevelRecordStateBit

```c
s32 Scene_TestLevelRecordStateBit(void *world, struct ObjB *levelBitRecord);
```

Tests the current level's bit for a placed instance.

Behavior:

- Reads only.

Parameters:

- `world`: World with the bit sections and level.
- `levelBitRecord`: Placed instance.

Returns: 1 when set, otherwise 0.

### Scene_SetTriggerBitForLevel

```c
void Scene_SetTriggerBitForLevel(Shared_World *worldState, s32 index, s32 triggerBitIndex, s32 enabled);
```

Sets or clears a trigger bit of a level.

Behavior:

- Writes one bit of section 2 of the level's bit sections, without a bounds check.

Parameters:

- `worldState`: World with the bit sections.
- `index`: Level index.
- `triggerBitIndex`: Bit number.
- `enabled`: Nonzero sets the bit, zero clears it.

### Scene_SetTriggerStateBit

```c
void Scene_SetTriggerStateBit(void *world, void *trigger, s32 triggerIndex);
```

Sets or clears the current level's bit of a trigger.

Behavior:

- Writes the bit at the trigger's bit index in section 2.

Parameters:

- `world`: World with the bit sections and level.
- `trigger`: Trigger record that holds the bit index.
- `triggerIndex`: Nonzero sets the bit, zero clears it; despite the name it is not an index.

### Scene_TestTriggerStateBit

```c
s32 Scene_TestTriggerStateBit(Shared_World *world, WorldTrigger *trigger);
```

Tests the current level's bit of a trigger.

Behavior:

- Reads the bit at the trigger's visibility group in section 2.

Parameters:

- `world`: World with the bit sections and level.
- `trigger`: World trigger.

Returns: 1 when set, otherwise 0.

### Scene_GetTriggerCounterById

```c
s32 Scene_GetTriggerCounterById(Shared_World *counterOwner, s32 counterId);
```

Gets the counter byte that belongs to a counter id.

Behavior:

- Searches the world's counter id list and reads the byte at the same position in bit section 1.

Parameters:

- `counterOwner`: World with the id list and counters.
- `counterId`: Id to find.

Returns: The counter value, or -1 when the id is not listed.

### Scene_DecrementTriggerCounter

```c
void Scene_DecrementTriggerCounter(struct Shared_World *world, s32 triggerIndex);
```

Subtracts one from a trigger counter byte.

Behavior:

- Decrements the byte in bit section 1; it wraps from 0 to 255.

Parameters:

- `world`: World with the bit sections.
- `triggerIndex`: Counter index; not bounds checked.

### Scene_TestTriggerCounterZero

```c
s32 Scene_TestTriggerCounterZero(struct Shared_World *world, s32 triggerIndex);
```

Tests whether a trigger counter has reached zero.

Behavior:

- Reads only.

Parameters:

- `world`: World with the bit sections.
- `triggerIndex`: Counter index.

Returns: 1 when the byte is zero, otherwise 0.

### Scene_RequestBinaryResourceByKey

```c
void *Scene_RequestBinaryResourceByKey(Shared_World *world, s32 resourceId, s32 mode, s32 direct);
```

Requests a binary block resource by its id.

Behavior:

- Looks the id up in the sorted lookup table and requests the matching section from the cache.

Parameters:

- `world`: World with the lookup table and directory.
- `resourceId`: Resource id.
- `mode`: Cache allocation mode.
- `direct`: Passed to the cache request.

Returns: The resource node as a pointer, or 0 when the id is unknown or the node is not available.

### Scene_StartWorldEffect

```c
s32 Scene_StartWorldEffect(Shared_World *world, s32 id, s32 flags, s32 extra);
```

Requests a graphics set resource of the world by its id.

Behavior:

- Looks the id up in the sorted resource kind table and requests it. Ids 5 and 7 unpack with a low or high brightness boost. Ids 1 to 7 and 100 to 104 add cache flags 0x18, others 4.

Parameters:

- `world`: World with the resource kind table.
- `id`: Resource id; 0 is ignored.
- `flags`: Cache flags to start from.
- `extra`: Passed to the cache request.

Returns: The cache result, or 0 for id 0 or an unknown id.

### Scene_SpawnUnrotatedEffect

```c
void Scene_SpawnUnrotatedEffect(s32 worldAddress, s32 ownerId, Triple position, s32 modelId, f32 lifetime);
```

Spawns a pooled model effect with no rotation.

Behavior:

- Calls SetN64_SpawnModelEffect on the world's effect slots.

Parameters:

- `worldAddress`: Address of the world.
- `ownerId`: Effect owner.
- `position`: Effect position.
- `modelId`: Effect model id.
- `lifetime`: Effect lifetime.

### Scene_ResolveFloorPolygon

```c
void *Scene_ResolveFloorPolygon(Triangle *triangle, CVector3 *position);
```

Keeps a hinted floor polygon when it still holds a position, else searches again.

Behavior:

- Returns the hint when the point is in its xz triangle and, for a flag 0x40 volume, between floor and ceiling; otherwise runs Scene_FindFloorPolygon on g_world.

Parameters:

- `triangle`: Hint polygon, or null.
- `position`: World position.

Returns: The polygon, or 0.

### Scene_FindSwitchByDefinitionId

```c
LevelActor *Scene_FindSwitchByDefinitionId(Shared_World *world, s32 id);
```

Finds a collected switch actor by its definition character id.

Behavior:

- Searches the world's switch list; writes nothing.

Parameters:

- `world`: World with the switch list.
- `id`: Definition character id.

Returns: The first match, or null.

### Scene_LocateTextureResource

```c
void Scene_LocateTextureResource(void *world, s32 sectionIndex, s32 *resourceAddressOutput, s32 *sectionSizeOut);
```

Gets the key and size of a texture section.

Behavior:

- Looks the section up in the world's texture directory.

Parameters:

- `world`: World.
- `sectionIndex`: Section index.
- `resourceAddressOutput`: Receives the resource key.
- `sectionSizeOut`: Receives the size in bytes.

### Scene_GetIndexedModelResource

```c
s32 Scene_GetIndexedModelResource(Shared_World *world, s32 type);
```

Gets the directory entry of an indexed model.

Behavior:

- Reads the indexed directory only; negative ids are not rejected.

Parameters:

- `world`: World with the directory.
- `type`: Model id.

Returns: The entry, or 0 when the id is not below the directory count.

### Scene_FindAlternateTriggerRange

```c
s32 Scene_FindAlternateTriggerRange(Shared_World *world, u16 *triggerIds, s32 *firstIndex, s32 *lastIndex);
```

Pointer hazard: The first two arguments of the search are read in the same call that assigns them, so correctness depends on argument evaluation order.
Pointer hazard: The order is unspecified in C: right-to-left evaluation (SN64, GCC x86_64) masks it, left-to-right (Clang AArch64) faults. Pointers also narrow to 32 bits. Both are kept to match the ROM; a native port MUST hoist the assignments and use guest-address conversion.

Finds the alternate trigger records that belong to an id.

Behavior:

- Searches the alternate key list for the group and reports its 20-byte records.

Parameters:

- `world`: World with the alternate records.
- `triggerIds`: Address of the 16-bit group id.
- `firstIndex`: Receives the address of the first record, or 0.
- `lastIndex`: Receives the record count, or 0.

Returns: The record count, or 0.

### Scene_FindActorTriggerRange

```c
void Scene_FindActorTriggerRange(Shared_World *world, LevelActor *levelActor, s32 *firstIndex, s32 *lastIndex);
```

Pointer hazard: The first two arguments of the search are read in the same call that assigns them, so correctness depends on argument evaluation order.
Pointer hazard: The order is unspecified in C: right-to-left evaluation (SN64, GCC x86_64) masks it, left-to-right (Clang AArch64) faults. Pointers also narrow to 32 bits. Both are kept to match the ROM; a native port MUST hoist the assignments and use guest-address conversion.

Finds the trigger records attached to a level actor.

Behavior:

- Converts the actor to its array index and reports the records of that group in the primary list.

Parameters:

- `world`: World with the actors and records.
- `levelActor`: Actor to look up.
- `firstIndex`: Receives the address of the first record, or 0.
- `lastIndex`: Receives the record count, or 0.

Note: For an actor flagged 0x80000 or outside the array only lastIndex is written.

### Scene_ActivateTriggersOfKind

```c
void Scene_ActivateTriggersOfKind(Shared_World *world, s32 triggerKind);
```

Activates every primary and alternate trigger of one kind.

Behavior:

- Calls Link_ActivateTrigger on each matching record.

Parameters:

- `world`: World with the records.
- `triggerKind`: Trigger kind.

### Scene_TestTriggerKindFlags

```c
s32 Scene_TestTriggerKindFlags(Shared_World *object, s32 type);
```

Tests whether every trigger of a kind has flag 0x40.

Behavior:

- Scans the primary and alternate records; writes nothing.

Parameters:

- `object`: World with the records.
- `type`: Trigger kind.

Returns: 0 when a matching record lacks the flag, otherwise 1, including when none match.

### Scene_DispatchSecondaryTriggersOfKind

```c
void Scene_DispatchSecondaryTriggersOfKind(Shared_World *world, s32 triggerKind);
```

Runs the exit dispatch of every trigger of one kind.

Behavior:

- Calls Link_DispatchTriggerExit on each matching primary and alternate record.

Parameters:

- `world`: World with the records.
- `triggerKind`: Trigger kind.

### Scene_QueueTriggerTimer

```c
s32 Scene_QueueTriggerTimer(Shared_World *world, WorldTrigger *trigger);
```

Puts a trigger on a timer node.

Behavior:

- Moves a free node to the active list, or else dispatches the trigger of the last active node at once and reuses it. Stores the trigger and its lifetime, converted to frames when trigger flag 2 is set.

Parameters:

- `world`: World with the timer lists.
- `trigger`: Trigger to time; its lifetime is the high half of a float.

Returns: Trigger flags bit 2.

### Scene_UpdateTriggerTimers

```c
void Scene_UpdateTriggerTimers(Shared_World *world);
```

Counts down the active trigger timers and fires the expired ones.

Behavior:

- Subtracts the frame time from each timer whose trigger has flag 2; at zero or below it dispatches the trigger and returns the node to the free list.

Parameters:

- `world`: World with the timer lists.

### worldHasLightVolumes

```c
static inline s32 worldHasLightVolumes(Shared_World *world);
```

Tests whether any active sector has light volumes.

Behavior:

- Reads each sector's pack section 2 count.

Parameters:

- `world`: World.

Returns: 1 when one does, otherwise 0.

### Scene_SampleWorldLighting

```c
void Scene_SampleWorldLighting(Shared_World *world, CVector3 *position, Shared_ParticleLighting *out);
```

Computes the lighting of a world position.

Behavior:

- Samples the surrounding light volumes; when no sector has any or g_vertexLightingMode is 0 it copies the default player model lighting.

Parameters:

- `world`: World.
- `position`: World position.
- `out`: Receives the lighting.

### Scene_FindTypeFourteenActorByDefinitionId

```c
LevelActor *Scene_FindTypeFourteenActorByDefinitionId(Shared_World *world, s32 id);
```

Finds a kind 14 actor by its definition character id.

Behavior:

- Searches the world's special actor list; writes nothing.

Parameters:

- `world`: World.
- `id`: Definition character id.

Returns: The first match, or null.

### Scene_FindNearestObjectToFirstPlayer

```c
Player *Scene_FindNearestObjectToFirstPlayer(Shared_World *world);
```

Pointer hazard: The first player is used without a null check.

Finds the kind 14 actor nearest to the first player.

Behavior:

- Compares whole-unit distances to each special actor; writes nothing.

Parameters:

- `world`: World with the special actors.

Returns: The nearest one, the later on a tie, or null when none is within 9999999.

### Scene_RegisterActorInSceneLists

```c
void Scene_RegisterActorInSceneLists(Shared_World *world, LevelActor *object);
```

Adds one actor to the per-frame scene lists it qualifies for.

Behavior:

- Rotates the actor's pose buffers and appends it to the interactive, mover, registered, kind 1, flagged, kind 5, model 1615 and model 1613 lists, each while it has room. A kind 1 actor stores its slot in byte 2 of actionReady.

Parameters:

- `world`: World.
- `object`: Actor to register.

### Scene_FindNearestMatchingActor

```c
LevelActor *Scene_FindNearestMatchingActor(Shared_World *world, LevelActor *self, s32 team, s32 kind, s32 activeOnly);
```

Finds the nearest other actor that passes the filters.

Behavior:

- Scans all actors by squared distance; writes nothing.

Parameters:

- `world`: World.
- `self`: Reference actor, excluded.
- `team`: Required actor type, or -1 for any.
- `kind`: Required definition kind, or -1 for any.
- `activeOnly`: Nonzero to require an active actor.

Returns: The nearest match, or null.

### Scene_FindNearestListedEntry

```c
LevelActor *Scene_FindNearestListedEntry(Shared_World *owner, LevelActor *pos);
```

Finds the model 1615 actor nearest to an actor.

Behavior:

- Scans the world's model 1615 list by squared distance.

Parameters:

- `owner`: World.
- `pos`: Actor that gives the position.

Returns: The nearest, or null when the list is empty.

### Scene_ResolveActorLinkGroup

```c
LevelActor *Scene_ResolveActorLinkGroup(Shared_World *obj, int id);
```

Makes the first actor of a link id the leader of the others.

Behavior:

- The first registered actor whose controller word equals id gets it cleared; every other registered actor with that id gets the leader's address instead.

Parameters:

- `obj`: World with the registered actors.
- `id`: Link id.

Returns: The leader, or null.

### Scene_ClearActorLinksById

```c
void Scene_ClearActorLinksById(Shared_World *scene, s32 linkId);
```

Removes a link id from the registered actors.

Behavior:

- Zeroes the controller word of each registered actor that equals the id.

Parameters:

- `scene`: World.
- `linkId`: Link id.

### Scene_ApplyDamageToTypeOneActors

```c
void Scene_ApplyDamageToTypeOneActors(Shared_World *world, s32 damage, s32 flags);
```

Damages every listed kind 1 actor.

Behavior:

- Builds one packet with no source, radius 102.4 and no shield, and runs the damage hook on each actor of the kind 1 list.

Parameters:

- `world`: World.
- `damage`: Damage amount.
- `flags`: Damage flags.

### Scene_SetTypeThreeActorStateBits

```c
void Scene_SetTypeThreeActorStateBits(Shared_World *world);
```

Sets the saved state bit of every kind 3 actor.

Behavior:

- Calls Rumble_SetActorStateBit with 1 for each actor of definition kind 3.

Parameters:

- `world`: World.

### Scene_ClearTypeThreeActorStateBits

```c
void Scene_ClearTypeThreeActorStateBits(Shared_World *world);
```

Clears the saved state bit of every kind 3 actor.

Behavior:

- Calls Rumble_SetActorStateBit with 0 for each actor of definition kind 3.

Parameters:

- `world`: World.

### Scene_GetEffectCurveRecord

```c
void *Scene_GetEffectCurveRecord(Shared_World *world, s32 index);
```

Gets an indexed record of the world's strided record table.

Behavior:

- Computes the address from the stride; no bounds check.

Parameters:

- `world`: World.
- `index`: Record index.

Returns: The record address.

### CScene_StartEventClips

```c
void CScene_StartEventClips(Shared_World *scene,s32 resource,s32 group,Triple pos,f32 firstValue,f32 secondValue);
```

Starts the rumble effects of an event group.

Behavior:

- Finds the group's run in the event clip group table and allocates a rumble node from the pool for each clip definition in it.

Parameters:

- `scene`: World with the clip tables.
- `resource`: Address of the rumble node pool.
- `group`: Event group key.
- `pos`: Effect position.
- `firstValue`: Effect radius.
- `secondValue`: Effect strength.

### Scene_GetActorDefinition

```c
void *Scene_GetActorDefinition(void *world, s32 index);
```

Gets an actor definition section by index.

Behavior:

- Reads only.

Parameters:

- `world`: World with the definitions pack.
- `index`: Section index, or -1.

Returns: The definition, or 0 for -1.

### Scene_FindActorDefinition

```c
void *Scene_FindActorDefinition(Shared_World *world, s32 selection, s32 modelKind);
```

Finds the first actor definition that matches a kind and character.

Behavior:

- Scans the definitions pack; writes nothing.

Parameters:

- `world`: World.
- `selection`: Definition kind, or -1 for any.
- `modelKind`: Character id, or -1 for any.

Returns: The definition, or 0.

### Scene_CollectMatchingLevelActors

```c
s32 Scene_CollectMatchingLevelActors(Shared_World *container, s32 key0, s32 key1, s32 key2, LevelActor **out, s32 max);
```

Collects the allocated actors that match up to three filters.

Behavior:

- Scans actors from the created count to capacity and stores matches.

Parameters:

- `container`: World.
- `key0`: Actor type, or -1 for any.
- `key1`: Definition kind, or -1 for any.
- `key2`: Definition character, or -1 for any.
- `out`: Receives the actor pointers; MUST hold max.
- `max`: Maximum matches.

Returns: The number stored.

### Scene_DrawTransitionColorOverlay

```c
void Scene_DrawTransitionColorOverlay(Shared_World *world);
```

Draws the level change fade over the screen.

Behavior:

- In frozen states 1 and 2 with a nonzero fade duration, draws a full-screen rectangle in the entry colour with alpha proportional to the timer.

Parameters:

- `world`: World.

### Scene_GetPlatformRoute

```c
char *Scene_GetPlatformRoute(void *world, s32 index);
```

Gets section 0 of a platform route.

Behavior:

- Reads only.

Parameters:

- `world`: World with the route pack.
- `index`: Route index.

Returns: The section address.

### Scene_GetPlatformRoutePoint

```c
void *Scene_GetPlatformRoutePoint(Shared_World *world, s32 routeIndex, s32 pointIndex);
```

Gets one point record of a platform route.

Behavior:

- Reads only; no bounds check.

Parameters:

- `world`: World.
- `routeIndex`: Route index.
- `pointIndex`: Point index.

Returns: The point address.

### Scene_FindNearestRouteFrame

```c
s32 Scene_FindNearestRouteFrame(Shared_World *worldPointer, s32 routeIndex, void *queryPosition);
```

Finds the route point nearest to a position.

Behavior:

- Compares squared distances to every frame of the route; writes nothing.

Parameters:

- `worldPointer`: World.
- `routeIndex`: Route index.
- `queryPosition`: Position to match.

Returns: The frame index, or -1 when the route is empty.

### Scene_CopyLevelName

```c
void Scene_CopyLevelName(Shared_World *world, s32 type, void *levelName, s32 maximumBytes);
```

Copies a level's name out of its index pack.

Behavior:

- Loads the level index and name section, copies at most maximumBytes and releases them; the index of the current level is kept.

Parameters:

- `world`: World with the level directory.
- `type`: Level index.
- `levelName`: Receives the bytes; no terminator is added.
- `maximumBytes`: Maximum bytes to copy.

### Scene_GetBlLevelData

```c
void *Scene_GetBlLevelData(Shared_World *world, s32 record);
```

Gets the challenge data of a level, loading and caching it when needed.

Behavior:

- When another level is cached it releases it and requests this level's block, updating the world's cached handle and key.

Parameters:

- `world`: World that caches the block.
- `record`: Level index.

Returns: The data, or 0 when it cannot be loaded.

### Scene_ReleaseCachedGeometry

```c
void Scene_ReleaseCachedGeometry(Shared_World *world);
```

Frees the cached geometry pack.

Behavior:

- Unlocks every resource listed in the pack, releases the pack and clears the world's pointers.

Parameters:

- `world`: World.

Note: Does nothing when no pack exists.

### Scene_CollectVisibleEffects

```c
void Scene_CollectVisibleEffects(s32 results);
```

Collects the world's visible model effects into its lists.

Behavior:

- Calls SetN64_CollectVisibleEffectNodes on the effect slots.

Parameters:

- `results`: Address of the world.

### Scene_ClearTransparentInstanceCount

```c
void Scene_ClearTransparentInstanceCount(void *object);
```

Empties the drawable list.

Behavior:

- Sets drawableCount to 0.

Parameters:

- `object`: The world.

### Scene_ClearSceneObjectCounts

```c
void Scene_ClearSceneObjectCounts(Shared_World *object);
```

Empties the world's per-frame lists.

Behavior:

- Zeroes the interactive, mover, queued, registered, kind, flagged, model, drawable and sector counts.

Parameters:

- `object`: World.

### Scene_UpdateStaticEventInstances

```c
void Scene_UpdateStaticEventInstances(Shared_World *scene);
```

Delivers the attachment effects of the queued event props.

Behavior:

- Adds 1 to eventPhase; when positive it wraps the phase below zero and dispatches all attachments of every queued prop, otherwise only type 8.

Parameters:

- `scene`: World.

### Scene_GetLevelActorIndex

```c
s32 Scene_GetLevelActorIndex(void *container, void *actorStorage);
```

Converts an actor address to its index in the world's actor array.

Behavior:

- Reads only.

Parameters:

- `container`: World.
- `actorStorage`: Actor address.

Returns: The index, or -1 for an actor flagged 0x80000 or outside the array.

### Scene_FindSelectedTriggerRange

```c
void Scene_FindSelectedTriggerRange(Shared_World *world, s32 useAlternateRecords, s32 group, s32 *recordsOutput, s32 *countOutput);
```

Finds a group's trigger records in the primary or alternate list.

Behavior:

- Searches the chosen key list and reports the group's 20-byte records.

Parameters:

- `world`: World.
- `useAlternateRecords`: Nonzero for the alternate list.
- `group`: Group key.
- `recordsOutput`: Receives the address of the first record, or 0.
- `countOutput`: Receives the record count, or 0.

### Scene_UnlockActiveSectionResources

```c
void Scene_UnlockActiveSectionResources(Shared_World *owner);
```

Unlocks the active sector resources at the end of a frame.

Behavior:

- Unlocks each sector, zeroes the interactive, queued, drawable and sector counts and keeps the old count in sectorEntryCount.

Parameters:

- `owner`: World.

### Scene_ResetTransitionViewport

```c
void Scene_ResetTransitionViewport(void);
```

Sets up the cinema viewport for a level transition.

Behavior:

- Turns loop mode off, sets the transition response and a centred viewport of 380 by 220 in video mode 0 and 480 by 360 otherwise.

### Scene_CacheBlLevelData

```c
void Scene_CacheBlLevelData(Shared_World *world, s32 sectionIndex);
```

Makes a level's challenge data the world's cached block.

Behavior:

- When another level is cached it releases it and requests this level's block.

Parameters:

- `world`: World.
- `sectionIndex`: Level index.

### Scene_ReleaseCachedLevelData

```c
void Scene_ReleaseCachedLevelData(Shared_World *world);
```

Releases the cached challenge block.

Behavior:

- Releases the handle, clears it and sets the key to -1; does nothing without one.

Parameters:

- `world`: World.

### Scene_AccessLevelStateSection

```c
void Scene_AccessLevelStateSection(struct Shared_World *world, s32 usePrimaryLevels, s32 index, s32 levelIndex);
```

Looks up a level's state bit section and discards it.

Behavior:

- Walks the pack accessors and keeps no result.

Parameters:

- `world`: World.
- `usePrimaryLevels`: Nonzero for the bit sections, zero for the secondary levels.
- `index`: Section number within the level.
- `levelIndex`: Level index.

### Scene_SetSelectedLevelStateBit

```c
void Scene_SetSelectedLevelStateBit(struct Shared_World *world, s32 usePrimaryLevels, s32 index, s32 levelIndex, s32 bitIndex, s32 enabled);
```

Sets or clears a bit of any level state section.

Behavior:

- Writes one bit without a bounds check.

Parameters:

- `world`: World.
- `usePrimaryLevels`: Nonzero for the bit sections, zero for the secondary levels.
- `index`: Section number within the level.
- `levelIndex`: Level index.
- `bitIndex`: Bit number.
- `enabled`: Nonzero sets the bit, zero clears it.

### Scene_TestSelectedLevelStateBit

```c
s32 Scene_TestSelectedLevelStateBit(struct Shared_World *world, s32 usePrimaryLevels, s32 index, s32 levelIndex, s32 bitIndex);
```

Tests a bit of any level state section.

Behavior:

- Reads only.

Parameters:

- `world`: World.
- `usePrimaryLevels`: Nonzero for the bit sections, zero for the secondary levels.
- `index`: Section number within the level.
- `levelIndex`: Level index.
- `bitIndex`: Bit number.

Returns: 1 when set, otherwise 0.

### Scene_TestSecondaryLevelBit

```c
s32 Scene_TestSecondaryLevelBit(Shared_World *worldStorage, s32 index, s32 bitIndex);
```

Tests a state bit of a level in the secondary bit sections.

Behavior:

- Reads only.

Parameters:

- `worldStorage`: World.
- `index`: Level index.
- `bitIndex`: Bit number.

Returns: 1 when set, otherwise 0.

### Scene_TestActorBitForLevel

```c
s32 Scene_TestActorBitForLevel(Shared_World *world, s32 index, s32 actorIndex);
```

Tests the saved actor bit of a level.

Behavior:

- Reads section 0 of the level's bit sections.

Parameters:

- `world`: World.
- `index`: Level index.
- `actorIndex`: Bit number.

Returns: 1 when set, otherwise 0.

### Scene_TestRecordBitForLevel

```c
s32 Scene_TestRecordBitForLevel(Shared_World *world, s32 index, s32 recordIndex);
```

Tests an instance bit of a level.

Behavior:

- Reads section 1 of the level's bit sections.

Parameters:

- `world`: World.
- `index`: Level index.
- `recordIndex`: Bit number.

Returns: 1 when set, otherwise 0.

### Scene_TestTriggerBitForLevel

```c
s32 Scene_TestTriggerBitForLevel(Shared_World *world, s32 index, s32 triggerIndex);
```

Tests a trigger bit of a level.

Behavior:

- Reads section 2 of the level's bit sections.

Parameters:

- `world`: World.
- `index`: Level index.
- `triggerIndex`: Bit number.

Returns: 1 when set, otherwise 0.

### Scene_GetTriggerCounterAddress

```c
s32 Scene_GetTriggerCounterAddress(Shared_World *world, s32 triggerIndex);
```

Gets the address of a trigger counter byte.

Behavior:

- Computes the address in bit section 1; no bounds check.

Parameters:

- `world`: World.
- `triggerIndex`: Counter index.

Returns: The address as an integer.

### Scene_SwapDistanceSortEntries

```c
void Scene_SwapDistanceSortEntries(WorldSortEntry *left, WorldSortEntry *right);
```

Swaps two distance sort entries.

Behavior:

- Exchanges both records.

Parameters:

- `left`: First entry.
- `right`: Second entry.

### Scene_CompareDistanceAscending

```c
s32 Scene_CompareDistanceAscending(WorldSortEntry *left, WorldSortEntry *right);
```

Orders two sort entries nearest first.

Behavior:

- Reads the distances only.

Parameters:

- `left`: First entry.
- `right`: Second entry.

Returns: -1 when left is nearer, otherwise 1.

### Scene_CompareDistanceDescending

```c
s32 Scene_CompareDistanceDescending(WorldSortEntry *left, WorldSortEntry *right);
```

Orders two sort entries farthest first.

Behavior:

- Reads the distances only.

Parameters:

- `left`: First entry.
- `right`: Second entry.

Returns: -1 when left is farther, otherwise 1.

### Scene_CollectTypeFourteenActors

```c
void Scene_CollectTypeFourteenActors(Shared_World *world);
```

Rebuilds the world's list of kind 14 actors.

Behavior:

- Clears the 16 slots and stores up to 16 actors of definition kind 14 and their count.

Parameters:

- `world`: World.

### Scene_FindTrackedActors

```c
void Scene_FindTrackedActors(Shared_World *world);
```

Records the frag tag objective and the four tracked actors.

Behavior:

- Clears the globals, then stores the kind 10 actors of types 1619 to 1622 in g_sceneTrackedActors. A kind 3 actor with model 3031 becomes the objective and ends the scan.

Parameters:

- `world`: World.

Note: Tracked actors after the objective in the array are not recorded.

### Scene_CollectSecondarySpecialActors

```c
void Scene_CollectSecondarySpecialActors(Shared_World *scene);
```

Records the flag return pickup and up to ten special actors.

Behavior:

- Clears the globals, stores a kind 3 actor with id 3030 as the pickup and kind 10 actors of type 1614 in g_sceneSpecialActorTables. When the scan ends with fewer than ten, picks a random frag tag skin from 0 to 2.

Parameters:

- `scene`: World.

Note: The function returns at the tenth special actor without choosing a skin.

### Scene_RemapFourBitImagePixels

```c
void Scene_RemapFourBitImagePixels(void *cacheContext, void *table, u8 *remap);
```

Recolours 4-bit images through a 16-entry nibble table.

Behavior:

- For image table entries 0 to 255 it rewrites both nibbles of every pixel byte of every image in place.

Parameters:

- `cacheContext`: Not read.
- `table`: Loaded image table handle.
- `remap`: Table of 16 replacement values.

Note: Entry indexes wrap by the table size, so a table of fewer than 256 entries has images remapped more than once.

### Scene_UnpackImagesWithLowBoost

```c
void Scene_UnpackImagesWithLowBoost(void *cacheContext, void **resource);
```

Unpacks a graphics set and applies the low brightness remap.

Behavior:

- Unpacks the resource, then remaps every pixel through g_imageLowBoostNibbleRemap for entries 0 to 255.

Parameters:

- `cacheContext`: Not read.
- `resource`: Resource handle, replaced by the unpacked block.

Note: Entry indexes wrap by the table size, so small tables are remapped more than once.

### Scene_UnpackImagesWithHighBoost

```c
void Scene_UnpackImagesWithHighBoost(void *cacheContext, void **resource);
```

Unpacks a graphics set and applies the high brightness remap.

Behavior:

- Unpacks the resource, then remaps every pixel through g_imageHighBoostNibbleRemap for entries 0 to 255.

Parameters:

- `cacheContext`: Not read.
- `resource`: Resource handle, replaced by the unpacked block.

Note: Entry indexes wrap by the table size, so small tables are remapped more than once.

### Scene_TestSectorSectionTwoEntries

```c
s32 Scene_TestSectorSectionTwoEntries(Shared_World *world);
```

Tests whether any active sector has entries in its pack section 2.

Behavior:

- Reads each sector's count.

Parameters:

- `world`: World.

Returns: 1 when one does, otherwise 0.

### Scene_GetStridedActorRecord

```c
void *Scene_GetStridedActorRecord(struct Shared_World *object, int index);
```

Gets an indexed event clip definition.

Behavior:

- Computes the address from the table stride; no bounds check.

Parameters:

- `object`: World.
- `index`: Record index.

Returns: The record address.

### Scene_TestNearbyActiveActor

```c
s32 Scene_TestNearbyActiveActor(LevelActor *actor, CVector3 *rightVector);
```

Tests whether an active kind 1 actor is close to a position.

Behavior:

- Excludes types 1102, 1104, 1105 and 1107 to 1110, inactive actors and animation marker 61.

Parameters:

- `actor`: Actor to test.
- `rightVector`: World position.

Returns: 1 when the squared distance is within g_sceneImageVectorTolerance, otherwise 0.

### Scene_ClassifyNearbySpecialActor

```c
s32 Scene_ClassifyNearbySpecialActor(LevelActor *player, CVector3 *rightVector);
```

Classifies an actor as one of the special kinds, with a range check for kind 7.

Behavior:

- A kind 1 actor of definition kind 7 qualifies within 512 units in the xz plane. A definition kind 1 actor of types 1102, 1104, 1105 or 1107 to 1110 qualifies at any distance.

Parameters:

- `player`: Actor to test.
- `rightVector`: World position.

Returns: 0xFF when it qualifies, otherwise 0.

### Scene_FindLightVolumes

```c
void Scene_FindLightVolumes(Shared_World *world, CVector3 *point, SceneLightVolume **volumes, s32 *total);
```

No docblock yet.

### sampleDot

```c
static inline f32 sampleDot(CVector3 *a, f32 *b, s32 index);
```

No docblock yet.

### Scene_SampleVolumeLighting

```c
void Scene_SampleVolumeLighting(SceneLightVolume **volumes, s32 count, CVector3 *position, Shared_ParticleLighting *lighting);
```

No docblock yet.

### Scene_UpdateMovementTriggers

```c
void Scene_UpdateMovementTriggers(Shared_World *world, LevelActor *actor, CVector3 *before, CVector3 *after);
```

Fires the movement triggers an actor crosses between two positions.

Behavior:

- Only actors of kinds 11 and 1 trip triggers. Kind 6 triggers are rings that fire on crossing the enter radius inward or the exit radius outward. Kinds 10 and 7 fire inside their radius while the two actors overlap in height, and kind 10 asks for its message first. Distances are measured in the xz plane.

Parameters:

- `world`: World that lists the triggers.
- `actor`: Actor that moved.
- `before`: Position before the move.
- `after`: Position after the move.

### transitionId

```c
static inline s32 transitionId(Shared_World *scene);
```

No docblock yet.

### Scene_UpdateSelectionTransition

```c
void Scene_UpdateSelectionTransition(Shared_World *scene);
```

No docblock yet.

### copyLevelName

```c
static inline void copyLevelName(Shared_World *world, s32 level, char *out, s32 limit);
```

No docblock yet.

### findLevelChallenge

```c
static inline LevelChallenge *findLevelChallenge(Shared_World *world, s32 level);
```

No docblock yet.

### Scene_ShowResultsGoal

```c
void Scene_ShowResultsGoal(void);
```

No docblock yet.

### Scene_GetLinkedResourceSection

```c
char *Scene_GetLinkedResourceSection(Shared_World *world, s32 resourceId);
```

No docblock yet.

### Scene_GetStridedWorldRecord

```c
void *Scene_GetStridedWorldRecord(struct Shared_World *object, int index);
```

Return an indexed record from the table.

### Scene_DrawOpaqueActors

```c
void Scene_DrawOpaqueActors(Shared_World *scene, void *camera);
```

No docblock yet.

### Scene_DrawWorldParticles

```c
void Scene_DrawWorldParticles(s32 world, s32 view);
```

No docblock yet.

### Scene_FindModelIdIndex

```c
s32 Scene_FindModelIdIndex(struct Shared_World *world, s32 modelId);
```

No docblock yet.

### Scene_GetModelIdAtIndex

```c
int Scene_GetModelIdAtIndex(Shared_World *world, int modelIndex);
```

No docblock yet.

### find

```c
static inline s32 find(SceneModelIdTable *table,u16 id);
```

No docblock yet.

### Scene_ChangeInstanceModel

```c
void Scene_ChangeInstanceModel(Shared_World *modelBank,ObjectSceneChangeInstanceModel *draw,s32 modelId,s32 extra);
```

No docblock yet.

### Scene_GetModelRecordByIndexPointer

```c
void *Scene_GetModelRecordByIndexPointer(Shared_World *world, u16 *modelIndex);
```

No docblock yet.

### Scene_GetModelSectionTwoIndex

```c
u32 Scene_GetModelSectionTwoIndex(Shared_World *world, s32 modelId);
```

No docblock yet.

### Scene_GetModelSectionTwoRecord

```c
s32 Scene_GetModelSectionTwoRecord(Shared_World *world, s32 modelId);
```

No docblock yet.

### Scene_SetSecondaryLevelBit

```c
void Scene_SetSecondaryLevelBit(struct Shared_World *world, s32 index, s32 bitIndex, s32 enabled);
```

No docblock yet.

### Scene_EmptyHandlerAfterSetSecondaryLevelBit

```c
void Scene_EmptyHandlerAfterSetSecondaryLevelBit(void);
```

No docblock yet.

### Scene_SetCurrentSecondaryLevelBit

```c
void Scene_SetCurrentSecondaryLevelBit(struct Shared_World *world, s32 bitIndex, s32 enabled);
```

No docblock yet.

### Scene_TestCurrentSecondaryLevelBit

```c
s32 Scene_TestCurrentSecondaryLevelBit(struct Shared_World *world, s32 bitIndex);
```

No docblock yet.

### Scene_SetLevelActorStateBit

```c
void Scene_SetLevelActorStateBit(void *world, s32 index, s32 actorIndex, s32 enabled);
```

No docblock yet.

### Scene_SetRecordBitForLevel

```c
void Scene_SetRecordBitForLevel(Shared_World *worldState, s32 index, s32 recordBitIndex, s32 enabled);
```

No docblock yet.

### Scene_SetLevelRecordStateBit

```c
void Scene_SetLevelRecordStateBit(void *world, struct ObjB *levelBitRecord, s32 recordIndex);
```

No docblock yet.

### Scene_TestLevelRecordStateBit

```c
s32 Scene_TestLevelRecordStateBit(void *world, struct ObjB *levelBitRecord);
```

No docblock yet.

### Scene_SetTriggerBitForLevel

```c
void Scene_SetTriggerBitForLevel(Shared_World *worldState, s32 index, s32 triggerBitIndex, s32 enabled);
```

No docblock yet.

### Scene_SetTriggerStateBit

```c
void Scene_SetTriggerStateBit(void *world, void *trigger, s32 triggerIndex);
```

No docblock yet.

### Scene_TestTriggerStateBit

```c
s32 Scene_TestTriggerStateBit(Shared_World *world, WorldTrigger *trigger);
```

No docblock yet.

### Scene_GetTriggerCounterById

```c
s32 Scene_GetTriggerCounterById(Shared_World *counterOwner, s32 counterId);
```

No docblock yet.

### Scene_DecrementTriggerCounter

```c
void Scene_DecrementTriggerCounter(struct Shared_World *world, s32 triggerIndex);
```

No docblock yet.

### Scene_TestTriggerCounterZero

```c
s32 Scene_TestTriggerCounterZero(struct Shared_World *world, s32 triggerIndex);
```

No docblock yet.

### Scene_RequestBinaryResourceByKey

```c
void *Scene_RequestBinaryResourceByKey(Shared_World *world, s32 resourceId, s32 mode, s32 direct);
```

No docblock yet.

### Scene_StartWorldEffect

```c
s32 Scene_StartWorldEffect(Shared_World *world, s32 id, s32 flags, s32 extra);
```

No docblock yet.

### Scene_SpawnUnrotatedEffect

```c
void Scene_SpawnUnrotatedEffect(s32 worldAddress, s32 ownerId, Triple position, s32 modelId, f32 lifetime);
```

No docblock yet.

### Scene_ResolveFloorPolygon

```c
void *Scene_ResolveFloorPolygon(Triangle *triangle, CVector3 *position);
```

No docblock yet.

### Scene_FindSwitchByDefinitionId

```c
LevelActor *Scene_FindSwitchByDefinitionId(Shared_World *world, s32 id);
```

No docblock yet.

### Scene_LocateTextureResource

```c
void Scene_LocateTextureResource(void *world, s32 sectionIndex, s32 *resourceAddressOutput, s32 *sectionSizeOut);
```

No docblock yet.

### Scene_GetIndexedModelResource

```c
s32 Scene_GetIndexedModelResource(Shared_World *world, s32 type);
```

No docblock yet.

### Scene_FindAlternateTriggerRange

```c
s32 Scene_FindAlternateTriggerRange(Shared_World *world, u16 *triggerIds, s32 *firstIndex, s32 *lastIndex);
```

No docblock yet.

### Scene_FindActorTriggerRange

```c
void Scene_FindActorTriggerRange(Shared_World *world, LevelActor *levelActor, s32 *firstIndex, s32 *lastIndex);
```

No docblock yet.

### Scene_ActivateTriggersOfKind

```c
void Scene_ActivateTriggersOfKind(Shared_World *world, s32 triggerKind);
```

No docblock yet.

### Scene_TestTriggerKindFlags

```c
s32 Scene_TestTriggerKindFlags(Shared_World *object, s32 type);
```

No docblock yet.

### Scene_DispatchSecondaryTriggersOfKind

```c
void Scene_DispatchSecondaryTriggersOfKind(Shared_World *world, s32 triggerKind);
```

No docblock yet.

### Scene_QueueTriggerTimer

```c
s32 Scene_QueueTriggerTimer(Shared_World *world, WorldTrigger *trigger);
```

No docblock yet.

### Scene_UpdateTriggerTimers

```c
void Scene_UpdateTriggerTimers(Shared_World *world);
```

No docblock yet.

### worldHasLightVolumes

```c
static inline s32 worldHasLightVolumes(Shared_World *world);
```

No docblock yet.

### Scene_SampleWorldLighting

```c
void Scene_SampleWorldLighting(Shared_World *world, CVector3 *position, Shared_ParticleLighting *out);
```

No docblock yet.

### Scene_FindTypeFourteenActorByDefinitionId

```c
LevelActor *Scene_FindTypeFourteenActorByDefinitionId(Shared_World *world, s32 id);
```

No docblock yet.

### Scene_FindNearestObjectToFirstPlayer

```c
Player *Scene_FindNearestObjectToFirstPlayer(Shared_World *world);
```

No docblock yet.

### Scene_RegisterActorInSceneLists

```c
void Scene_RegisterActorInSceneLists(Shared_World *world, LevelActor *object);
```

No docblock yet.

### Scene_FindNearestMatchingActor

```c
LevelActor *Scene_FindNearestMatchingActor(Shared_World *world, LevelActor *self, s32 team, s32 kind, s32 activeOnly);
```

No docblock yet.

### Scene_FindNearestListedEntry

```c
LevelActor *Scene_FindNearestListedEntry(Shared_World *owner, LevelActor *pos);
```

No docblock yet.

### Scene_ResolveActorLinkGroup

```c
LevelActor *Scene_ResolveActorLinkGroup(Shared_World *obj, int id);
```

No docblock yet.

### Scene_ClearActorLinksById

```c
void Scene_ClearActorLinksById(Shared_World *scene, s32 linkId);
```

No docblock yet.

### Scene_ApplyDamageToTypeOneActors

```c
void Scene_ApplyDamageToTypeOneActors(Shared_World *world, s32 damage, s32 flags);
```

No docblock yet.

### Scene_SetTypeThreeActorStateBits

```c
void Scene_SetTypeThreeActorStateBits(Shared_World *world);
```

No docblock yet.

### Scene_ClearTypeThreeActorStateBits

```c
void Scene_ClearTypeThreeActorStateBits(Shared_World *world);
```

No docblock yet.

### Scene_GetEffectCurveRecord

```c
void *Scene_GetEffectCurveRecord(Shared_World *world, s32 index);
```

Return an indexed record from the world's strided table.

### CScene_StartEventClips

```c
void CScene_StartEventClips(Shared_World *scene,s32 resource,s32 group,Triple pos,f32 firstValue,f32 secondValue);
```

No docblock yet.

### Scene_GetActorDefinition

```c
void *Scene_GetActorDefinition(void *world, s32 index);
```

No docblock yet.

### Scene_FindActorDefinition

```c
void *Scene_FindActorDefinition(Shared_World *world, s32 selection, s32 modelKind);
```

No docblock yet.

### Scene_CollectMatchingLevelActors

```c
s32 Scene_CollectMatchingLevelActors(Shared_World *container, s32 key0, s32 key1, s32 key2, LevelActor **out, s32 max);
```

No docblock yet.

### Scene_DrawTransitionColorOverlay

```c
void Scene_DrawTransitionColorOverlay(Shared_World *world);
```

No docblock yet.

### Scene_GetPlatformRoute

```c
char *Scene_GetPlatformRoute(void *world, s32 index);
```

No docblock yet.

### Scene_GetPlatformRoutePoint

```c
void *Scene_GetPlatformRoutePoint(Shared_World *world, s32 routeIndex, s32 pointIndex);
```

No docblock yet.

### Scene_FindNearestRouteFrame

```c
s32 Scene_FindNearestRouteFrame(Shared_World *worldPointer, s32 routeIndex, void *queryPosition);
```

No docblock yet.

### Scene_CopyLevelName

```c
void Scene_CopyLevelName(Shared_World *world, s32 type, void *levelName, s32 maximumBytes);
```

No docblock yet.

### Scene_GetBlLevelData

```c
void *Scene_GetBlLevelData(Shared_World *world, s32 record);
```

No docblock yet.

### Scene_ReleaseCachedGeometry

```c
void Scene_ReleaseCachedGeometry(Shared_World *world);
```

No docblock yet.

### Scene_CollectVisibleEffects

```c
void Scene_CollectVisibleEffects(s32 results);
```

No docblock yet.

### Scene_ClearTransparentInstanceCount

```c
void Scene_ClearTransparentInstanceCount(void *object);
```

Clear the object field.

### Scene_ClearSceneObjectCounts

```c
void Scene_ClearSceneObjectCounts(Shared_World *object);
```

Clear the scene counters and linked state fields.

### Scene_UpdateStaticEventInstances

```c
void Scene_UpdateStaticEventInstances(Shared_World *scene);
```

No docblock yet.

### Scene_GetLevelActorIndex

```c
s32 Scene_GetLevelActorIndex(void *container, void *actorStorage);
```

No docblock yet.

### Scene_FindSelectedTriggerRange

```c
void Scene_FindSelectedTriggerRange(Shared_World *world, s32 useAlternateRecords, s32 group, s32 *recordsOutput, s32 *countOutput);
```

No docblock yet.

### Scene_UnlockActiveSectionResources

```c
void Scene_UnlockActiveSectionResources(Shared_World *owner);
```

No docblock yet.

### Scene_ResetTransitionViewport

```c
void Scene_ResetTransitionViewport(void);
```

No docblock yet.

### Scene_CacheBlLevelData

```c
void Scene_CacheBlLevelData(Shared_World *world, s32 sectionIndex);
```

No docblock yet.

### Scene_ReleaseCachedLevelData

```c
void Scene_ReleaseCachedLevelData(Shared_World *world);
```

No docblock yet.

### Scene_AccessLevelStateSection

```c
void Scene_AccessLevelStateSection(struct Shared_World *world, s32 usePrimaryLevels, s32 index, s32 levelIndex);
```

No docblock yet.

### Scene_SetSelectedLevelStateBit

```c
void Scene_SetSelectedLevelStateBit(struct Shared_World *world, s32 usePrimaryLevels, s32 index, s32 levelIndex, s32 bitIndex, s32 enabled);
```

No docblock yet.

### Scene_TestSelectedLevelStateBit

```c
s32 Scene_TestSelectedLevelStateBit(struct Shared_World *world, s32 usePrimaryLevels, s32 index, s32 levelIndex, s32 bitIndex);
```

No docblock yet.

### Scene_TestSecondaryLevelBit

```c
s32 Scene_TestSecondaryLevelBit(Shared_World *worldStorage, s32 index, s32 bitIndex);
```

No docblock yet.

### Scene_TestActorBitForLevel

```c
s32 Scene_TestActorBitForLevel(Shared_World *world, s32 index, s32 actorIndex);
```

No docblock yet.

### Scene_TestRecordBitForLevel

```c
s32 Scene_TestRecordBitForLevel(Shared_World *world, s32 index, s32 recordIndex);
```

No docblock yet.

### Scene_TestTriggerBitForLevel

```c
s32 Scene_TestTriggerBitForLevel(Shared_World *world, s32 index, s32 triggerIndex);
```

No docblock yet.

### Scene_GetTriggerCounterAddress

```c
s32 Scene_GetTriggerCounterAddress(Shared_World *world, s32 triggerIndex);
```

No docblock yet.

### Scene_SwapDistanceSortEntries

```c
void Scene_SwapDistanceSortEntries(WorldSortEntry *left, WorldSortEntry *right);
```

No docblock yet.

### Scene_CompareDistanceAscending

```c
s32 Scene_CompareDistanceAscending(WorldSortEntry *left, WorldSortEntry *right);
```

No docblock yet.

### Scene_CompareDistanceDescending

```c
s32 Scene_CompareDistanceDescending(WorldSortEntry *left, WorldSortEntry *right);
```

No docblock yet.

### Scene_CollectTypeFourteenActors

```c
void Scene_CollectTypeFourteenActors(Shared_World *world);
```

No docblock yet.

### Scene_FindTrackedActors

```c
void Scene_FindTrackedActors(Shared_World *world);
```

No docblock yet.

### Scene_CollectSecondarySpecialActors

```c
void Scene_CollectSecondarySpecialActors(Shared_World *scene);
```

No docblock yet.

### Scene_RemapFourBitImagePixels

```c
void Scene_RemapFourBitImagePixels(void *cacheContext, void *table, u8 *remap);
```

No docblock yet.

### Scene_UnpackImagesWithLowBoost

```c
void Scene_UnpackImagesWithLowBoost(void *cacheContext, void **resource);
```

No docblock yet.

### Scene_UnpackImagesWithHighBoost

```c
void Scene_UnpackImagesWithHighBoost(void *cacheContext, void **resource);
```

No docblock yet.

### Scene_TestSectorSectionTwoEntries

```c
s32 Scene_TestSectorSectionTwoEntries(Shared_World *world);
```

No docblock yet.

### Scene_GetStridedActorRecord

```c
void *Scene_GetStridedActorRecord(struct Shared_World *object, int index);
```

Return an indexed record from the table.

### Scene_TestNearbyActiveActor

```c
s32 Scene_TestNearbyActiveActor(LevelActor *actor, CVector3 *rightVector);
```

No docblock yet.

### Scene_ClassifyNearbySpecialActor

```c
s32 Scene_ClassifyNearbySpecialActor(LevelActor *player, CVector3 *rightVector);
```

No docblock yet.

---

## Related

- Uses: [farthest](../../Include/Ai/Nav/farthest.md), [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [colorentry](../../Include/Common/colorentry.md), [hud_effects](../../Include/Common/hud_effects.md), [level_actor](../../Include/Common/level_actor.md), [level_goal](../../Include/Common/level_goal.md), [objb](../../Include/Common/objb.md), [player_join_requests](../../Include/Common/player_join_requests.md), [results_text](../../Include/Common/results_text.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [scene_switch](../../Include/Common/scene_switch.md), [sharedplayer](../../Include/Common/sharedplayer.md), [small_records](../../Include/Common/small_records.md), [track_spline](../../Include/Common/track_spline.md), [world](../../Include/Common/world.md), [character_preview](../../Include/Data/CharacterPreview/character_preview.md), [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [Include/Engine/cache](../../Include/Engine/cache.md), [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md), [ovlgame_initializeplayerpool](../../Include/Ovlgame/ovlgame_initializeplayerpool.md), [scene_dispatchandrecyclequeuedtriggers](../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [sceneprimaryactors](../../Include/Scene/sceneprimaryactors.md), [simple_instance_record](../../Include/Scene/simple_instance_record.md), [engine_data_source](../../Include/System/engine_data_source.md), [types](../../Include/types.md), [cbarrel](../Ai/cbarrel.md), [link](link.md), [map](map.md), [Source/Engine/session](session.md)
- Used By: [level_spawn](../../Include/Common/level_spawn.md), [player_controller_reset_views](../../Include/Render/player_controller_reset_views.md), [scene_updateanddrawworld](../../Include/Scene/scene_updateanddrawworld.md), [Source/Menu/Items/scene](../Menu/Items/scene.md), [Source/Ovlgame/scene](../Ovlgame/scene.md)
- Related Blobs: none
