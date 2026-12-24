<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player.md) | [Up](../../Home.md) | [Next](../Pickup/early_definitions.md)

# scene

Source: `Source/Ovlgame/scene.c`

## Data

### struct PlacedObjectKeys

```c
struct PlacedObjectKeys
```

Section 0 of the placed object table: one key per placed object.

Behavior:

- Keys MUST be in the same order as the objects of section 1.

### struct PlacedObjectList

```c
struct PlacedObjectList
```

Section 1 of the placed object table: the placed objects.

Behavior:

- Objects MUST be in the same order as the keys of section 0.

## Functions

### Scene_LoadSceneResources

```c
void Scene_LoadSceneResources(struct Shared_World *sceneToLoad, s32 cartridgeBankKey);
```

Resets the scene state, then requests every pack section and directory of the cartridge bank into the scene and loads the level resources.

Behavior:

- The scene is reset and all the level's packs, directories and resources are requested so the level can be built.

Parameters:

- `sceneToLoad`: World whose resource handles and counters are filled.
- `cartridgeBankKey`: Cartridge bank key that selects the level data.

### Scene_LoadSceneLight

```c
void Scene_LoadSceneLight(Shared_World *scene);
```

Copies the level's ambient and directional light into the player model lighting and normalizes the light direction.

Behavior:

- The level's ambient and directional light become the player model lighting, and the light direction is normalised.

Parameters:

- `scene`: World whose level info supplies the lighting.

### Scene_FreeSceneResources

```c
void Scene_FreeSceneResources(Shared_World *sceneToFree);
```

Stops the voices, releases every scene resource handle and frees the navigation search nodes.

Behavior:

- All sound stops and every resource of the scene is released.

Parameters:

- `sceneToFree`: World whose resources are released.

### groupHas

```c
static inline s32 groupHas(Shared_World *world, s32 n);
```

Tests a bit of the current level's visibility group bitmap.

Parameters:

- `world`: World whose current level selects the bitmap.
- `n`: Bit index to test.

Returns: Nonzero when the bit is set, otherwise 0.

### Scene_UnpackVisibilityGeometry

```c
void Scene_UnpackVisibilityGeometry(Shared_World *world, void ***handle);
```

Binds a loaded collision mesh to the world: records the vertex and face lists, files the 48 trigger timers and sets the flags of each record by its visibility group.

Behavior:

- The collision mesh is unpacked and the world gets its record lists and trigger timers.

Parameters:

- `world`: World that receives the record arrays and trigger timers.
- `handle`: Resource handle of the unpacked mesh.

### testBit

```c
static inline s32 testBit(s32 n, u8 *bits);
```

Tests a bit in a byte array.

Parameters:

- `n`: Bit index to test.
- `bits`: Byte array holding the bits.

Returns: Nonzero when the bit is set, otherwise 0.

### Scene_BuildCollisionGeometry

```c
void Scene_BuildCollisionGeometry(Shared_World *world, CollisionBuildMeshHandle **handle);
```

Packs a collision mesh into one allocated block, building a triangle record per face and flagging triangles by group bit, callback and neighbours.

Behavior:

- The collision mesh becomes one block of triangle records that the game can test shots and movement against.

Parameters:

- `world`: World whose minimum collision height is lowered to the vertices.
- `handle`: Resource handle of the unpacked mesh, replaced by the built block.

### Scene_BuildPlacedActors

```c
void Scene_BuildPlacedActors(Shared_World *world, struct CacheResourceNode **handle);
```

Builds the placed actor array from the resource, assigns spawn points to the players and links each actor to its nearest peer.

Behavior:

- The level's actors are created and the players are given their spawn points.

Parameters:

- `world`: World that receives the actor array and counts.
- `handle`: Resource handle of the placed actor records.

### Scene_LoadGridCells

```c
void Scene_LoadGridCells(Shared_World *level);
```

Loads every empty cell of the level tile grid, registers the geometry and model variants of its objects and releases the temporary handles.

Behavior:

- Every cell of the level grid is loaded with the geometry and models its objects need.

Parameters:

- `level`: World whose grid bounds and sections are scanned.

### Scene_InitPreview

```c
void Scene_InitPreview(Shared_World *world, s32 level);
```

Loads both preview buffers and resets the preview state and timer.

Behavior:

- The preview starts from its two stored buffers with its timer set.

Parameters:

- `world`: World whose preview state is reset.
- `level`: Level number, unused.

### Scene_LoadPreviewBufferA

```c
void Scene_LoadPreviewBufferA(Shared_World *previewToLoad);
```

Loads the persistent preview resource into the shared note buffer when no snapshot is active.

Behavior:

- The saved preview data is copied into the shared note buffer unless a snapshot is active.

Parameters:

- `previewToLoad`: World that supplies the preview resource keys.

### Scene_LoadPreviewBufferB

```c
void Scene_LoadPreviewBufferB(Shared_World *state);
```

Loads the second preview resource into the scene collision storage when no snapshot is active.

Behavior:

- The second preview data is copied into the collision storage unless a snapshot is active.

Parameters:

- `state`: World that supplies the preview resource keys.

### Scene_ChangePreviewSelection

```c
void Scene_ChangePreviewSelection(Shared_World *state,int selection);
```

Resets the selection and starts the selection change when the level differs from the current one.

Behavior:

- Choosing a different level clears the selection flags and starts the selection change.

Parameters:

- `state`: World whose selection is reset.
- `selection`: Level selection to switch to.

### Scene_ResetSelectionState

```c
void Scene_ResetSelectionState(char *state);
```

Resets the selection state to 2 and clears the frozen flag, timer, flags and values.

Behavior:

- The selection starts over in its idle state with nothing frozen.

Parameters:

- `state`: World state block to reset.

### Scene_FindPlacedObjectsByKey

```c
s32 Scene_FindPlacedObjectsByKey(void *world, s32 kind, s32 key, Shared_Placed *out, s32 max);
```

Copies up to max placed objects of the given kind whose key matches into the output array.

Behavior:

- A caller gets the placed objects of a kind that share the key.

Parameters:

- `world`: World whose placed object table is searched.
- `kind`: Object kind to match, or -1 for any kind.
- `key`: Key to look up in the sorted key table.
- `out`: Output array that receives the matching objects.
- `max`: Maximum number of objects to copy.

Returns: Number of objects copied.

### Scene_FindNearestPlacedObject

```c
s32 Scene_FindNearestPlacedObject(Shared_World *world, f32 *position, s32 kind, Shared_Placed *out);
```

Finds the placed object of the given kind nearest to a position and copies it to the output.

Behavior:

- A caller gets the closest placed object of a kind to a point.

Parameters:

- `world`: World whose placed object table is searched.
- `position`: Position to measure from.
- `kind`: Object kind to match.
- `out`: Output that receives the nearest object.

Returns: The key of the nearest object, or 0 when none is found or the nearest is object 0.

### Scene_SetSelection

```c
void Scene_SetSelection(Shared_World *state,int selection,int mode);
```

Freezes the scene, stores the selection state and value and plays the selection sound for mode 2.

Behavior:

- The scene freezes on a selection and plays its sound when it is a normal choice.

Parameters:

- `state`: World whose selection is set.
- `selection`: Selection value to store.
- `mode`: Selection state, 2 plays the sound unless the selection is 999.

### Scene_LoadSelectionLighting

```c
void Scene_LoadSelectionLighting(Shared_World *state);
```

Loads the scene light and sets the fog effect flag from the level lighting flags.

Behavior:

- The scene light is loaded and the fog effect follows the level's lighting flags.

Parameters:

- `state`: World whose level info supplies the lighting.

### Scene_UpdatePendingObjects

```c
void Scene_UpdatePendingObjects(Shared_World *pendingWorld);
```

Dispatches the enabled trigger of every record in both record lists between the playback flag changes.

Behavior:

- Every enabled trigger of the scene's two record lists is run once.

Parameters:

- `pendingWorld`: World whose record arrays are processed.

### Scene_DispatchSelectedEntityKinds

```c
void Scene_DispatchSelectedEntityKinds(Level *level);
```

Dispatches the load time triggers of both record arrays.

Behavior:

- MUST dispatch the enabled trigger of every record with activation code 1, 2, 4 or 10. Cinema playback is flagged off for the duration and on afterwards.

Parameters:

- `level`: world whose two record arrays are walked

### Scene_DispatchAndRecycleQueuedTriggers

```c
void Scene_DispatchAndRecycleQueuedTriggers(SceneTriggerQueueOwner *scene);
```

Runs every queued trigger and recycles its timer entry.

Behavior:

- MUST dispatch each active entry and MUST move it to the free list.

Parameters:

- `scene`: world owning the trigger timer lists

### Scene_RelocateParticleEffectData

```c
void Scene_RelocateParticleEffectData(s32 world, void ***handle);
```

Resolves the model tags and section offsets of every particle effect piece after unpacking.

Behavior:

- The particle effect data of a level becomes usable, with its model references and offsets resolved.

Parameters:

- `world`: World address used to look up the indexed model resources.
- `handle`: Resource handle of the unpacked particle effect data.

### Scene_ScaleDefinitionFields

```c
void Scene_ScaleDefinitionFields(s32 requestOwner, void ***handle);
```

Scales actor definition dimensions after unpacking.

Behavior:

- MUST act only when unpacking completes now, and MUST scale the dimensions of kind 1 and kind 11 definitions. MUST NOT change other kinds.

Parameters:

- `requestOwner`: unused
- `handle`: resource handle of the definition pack

### Scene_ResolveFrameItemReferences

```c
void Scene_ResolveFrameItemReferences(SceneTriggerQueueOwner *scene, void ***handle);
```

Turns route frame item indexes into item pointers.

Behavior:

- MUST act only when unpacking completes now. Each index inside the bank MUST become an item pointer and every other index null. MUST store the pack as the world route set.

Parameters:

- `scene`: world whose model section holds the item bank
- `handle`: resource handle of the route pack

---

## Related

- Uses: [farthest](../../Include/Ai/Nav/farthest.md), [game_player_and_menu_state](../../Include/Common/game_player_and_menu_state.md), [level_spawn](../../Include/Common/level_spawn.md), [osviscale](../../Include/Common/osviscale.md), [world](../../Include/Common/world.md), [game_and_player_options](../../Include/Menu/Items/game_and_player_options.md), [ovlgame_initializeplayerpool](../../Include/Ovlgame/ovlgame_initializeplayerpool.md), [scene_dispatchandrecyclequeuedtriggers](../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [rangenode](../../Include/Render/rangenode.md), [aim_types](../../Include/Weapons/aim_types.md), [Source/Engine/Cache/cache](../Engine/Cache/cache.md), [Source/Engine/scene](../Engine/scene.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
