<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player.md) | [Up](../../Home.md) | [Next](../Pickup/early_definitions.md)

# scene

Source: `Source/Ovlgame/scene.c`

## Data

### struct PlacedObjectKeys

```c
struct PlacedObjectKeys
```

No docblock yet.

### struct PlacedObjectList

```c
struct PlacedObjectList
```

No docblock yet.

## Functions

### Scene_LoadSceneResources

```c
void Scene_LoadSceneResources(struct Shared_World *sceneToLoad, s32 cartridgeBankKey);
```

No docblock yet.

### Scene_LoadSceneLight

```c
void Scene_LoadSceneLight(Shared_World *scene);
```

No docblock yet.

### Scene_FreeSceneResources

```c
void Scene_FreeSceneResources(Shared_World *sceneToFree);
```

No docblock yet.

### groupHas

```c
static inline s32 groupHas(Shared_World *world, s32 n);
```

No docblock yet.

### Scene_UnpackVisibilityGeometry

```c
void Scene_UnpackVisibilityGeometry(Shared_World *world, void ***handle);
```

No docblock yet.

### testBit

```c
static inline s32 testBit(s32 n, u8 *bits);
```

No docblock yet.

### Scene_BuildCollisionGeometry

```c
void Scene_BuildCollisionGeometry(Shared_World *world, CollisionBuildMeshHandle **handle);
```

No docblock yet.

### Scene_BuildPlacedActors

```c
void Scene_BuildPlacedActors(Shared_World *world, struct CacheResourceNode **handle);
```

No docblock yet.

### Scene_LoadGridCells

```c
void Scene_LoadGridCells(Shared_World *level);
```

No docblock yet.

### Scene_InitPreview

```c
void Scene_InitPreview(Shared_World *world, s32 level);
```

No docblock yet.

### Scene_LoadPreviewBufferA

```c
void Scene_LoadPreviewBufferA(Shared_World *previewToLoad);
```

No docblock yet.

### Scene_LoadPreviewBufferB

```c
void Scene_LoadPreviewBufferB(Shared_World *state);
```

No docblock yet.

### Scene_ChangePreviewSelection

```c
void Scene_ChangePreviewSelection(Shared_World *state,int selection);
```

No docblock yet.

### Scene_ResetSelectionState

```c
void Scene_ResetSelectionState(char *state);
```

No docblock yet.

### Scene_FindPlacedObjectsByKey

```c
s32 Scene_FindPlacedObjectsByKey(void *world, s32 kind, s32 key, Shared_Placed *out, s32 max);
```

No docblock yet.

### Scene_FindNearestPlacedObject

```c
s32 Scene_FindNearestPlacedObject(Shared_World *world, f32 *position, s32 kind, Shared_Placed *out);
```

No docblock yet.

### Scene_SetSelection

```c
void Scene_SetSelection(Shared_World *state,int selection,int mode);
```

No docblock yet.

### Scene_LoadSelectionLighting

```c
void Scene_LoadSelectionLighting(Shared_World *state);
```

No docblock yet.

### Scene_UpdatePendingObjects

```c
void Scene_UpdatePendingObjects(Shared_World *pendingWorld);
```

No docblock yet.

### Scene_DispatchSelectedEntityKinds

```c
void Scene_DispatchSelectedEntityKinds(Level *level);
```

No docblock yet.

### Scene_DispatchAndRecycleQueuedTriggers

```c
void Scene_DispatchAndRecycleQueuedTriggers(SceneTriggerQueueOwner *scene);
```

No docblock yet.

### Scene_RelocateParticleEffectData

```c
void Scene_RelocateParticleEffectData(s32 world, void ***handle);
```

No docblock yet.

### Scene_ScaleDefinitionFields

```c
void Scene_ScaleDefinitionFields(s32 requestOwner, void ***handle);
```

No docblock yet.

### Scene_ResolveFrameItemReferences

```c
void Scene_ResolveFrameItemReferences(SceneTriggerQueueOwner *scene, void ***handle);
```

No docblock yet.

---

## Related

- Uses: [farthest](../../Include/Ai/Nav/farthest.md), [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [game_player_and_menu_state](../../Include/Common/game_player_and_menu_state.md), [level_spawn](../../Include/Common/level_spawn.md), [game_and_player_options](../../Include/Menu/Items/game_and_player_options.md), [ovlgame_initializeplayerpool](../../Include/Ovlgame/ovlgame_initializeplayerpool.md), [scene_dispatchandrecyclequeuedtriggers](../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [rangenode](../../Include/Render/rangenode.md), [aim_types](../../Include/Weapons/aim_types.md), [Source/Engine/Cache/cache](../Engine/Cache/cache.md), [defs](../Engine/defs.md), [Source/Engine/scene](../Engine/scene.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
