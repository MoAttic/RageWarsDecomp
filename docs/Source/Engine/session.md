<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sched.md) | [Up](../../Home.md) | [Next](simppool.md)

# session

Source: `Include/Engine/session.h`, `Source/Engine/session.c`

## Data

### enum SessionMode

```c
enum SessionMode
```

No docblock yet.

### struct Draw

```c
struct Draw
```

Draw state of an object.

Behavior:

- Holds the draw model and animation update flags, the resource allocation mode, the model handle and the list of recycled models.

### struct SessionHandlerRow

```c
struct SessionHandlerRow
```

One state-dispatch row of the session update handlers.

Behavior:

- Holds the update function of one session mode. The row is 0xC bytes long.

### struct RenderState

```c
struct RenderState
```

Render state of the game session.

Behavior:

- Holds the display frame ring, the render settings, the session handle, mode and target, the fade flags and phase, the timer, and the enabled, transition blocked and clock paused flags.

### struct IntegerStateB0

```c
struct IntegerStateB0
```

Counter fields of a session record.

Behavior:

- Holds the first counter and the transition active flag.

## Functions

### SetN64_GetPackSize

```c
s32 SetN64_GetPackSize(s32 *bitSet);
```

Returns the total size of a pack.

Behavior:

- Reads the pack size through SetN64_GetPackBaseAndSize. Writes nothing.

Parameters:

- `bitSet`: Pack directory: a count word followed by byte offsets from the pack start.

Returns: The offset stored after the last section, which is the size in bytes.

### SetN64_GetPackSection

```c
void *SetN64_GetPackSection(void *table, s32 index);
```

Returns the address of a pack section.

Behavior:

- Adds the stored offset of the section to the pack address. Writes nothing.

Parameters:

- `table`: Pack directory: a count word followed by byte offsets from the pack start.
- `index`: Section index, not checked against the count.

Returns: Address of the section.

### SetN64_GetSizedPackSection

```c
s32 SetN64_GetSizedPackSection(s32 packAddress, s32 sectionIndex, s32 *sectionSizeOut);
```

Returns the address and size of a section of a loaded pack.

Behavior:

- Takes the size as the next offset minus the section offset.

Parameters:

- `packAddress`: Address of the pack directory.
- `sectionIndex`: Section index, not checked against the count.
- `sectionSizeOut`: Receives the section size in bytes.

Returns: Address of the section.

### SetN64_GetPackSectionSize

```c
s32 SetN64_GetPackSectionSize(s32 *table, s32 index);
```

Returns the size of a pack section.

Behavior:

- Subtracts the section offset from the next offset. Writes nothing.

Parameters:

- `table`: Pack directory: a count word followed by byte offsets from the pack start.
- `index`: Section index, not checked against the count.

Returns: The section size in bytes.

### SetN64_GetDirectoryEntry

```c
int SetN64_GetDirectoryEntry(int *directory, int bankOffset, int level);
```

Rebases a directory entry onto another address.

Behavior:

- Adds the offset of the entry to the bank offset. Writes nothing.

Parameters:

- `directory`: Pack directory: a count word followed by byte offsets from the pack start.
- `bankOffset`: Address of the pack data, for example in ROM.
- `level`: Entry index.

Returns: The bank offset plus the entry offset.

### SetN64_LocatePackSection

```c
s32 SetN64_LocatePackSection(void *directory, s32 bankOffset, s32 sectionIndex, s32 *sectionSizeOut);
```

Locates a section of a pack whose data lies at another address than its directory.

Behavior:

- Takes the size from the neighbouring offsets and rebases the section offset.

Parameters:

- `directory`: Loaded copy of the pack directory.
- `bankOffset`: Address of the pack data.
- `sectionIndex`: Section index, not checked against the count.
- `sectionSizeOut`: Receives the section size in bytes.

Returns: The bank offset plus the section offset.

### SetN64_GetPackSectionOffsetAndSize

```c
s32 SetN64_GetPackSectionOffsetAndSize(s32 directoryAddress, s32 sectionIndex, s32 *sectionSizeOut);
```

Returns the offset and size of a pack section.

Behavior:

- Takes the size from the neighbouring offsets.

Parameters:

- `directoryAddress`: Address of the pack directory.
- `sectionIndex`: Section index, not checked against the count.
- `sectionSizeOut`: Receives the section size in bytes.

Returns: Offset of the section from the pack start.

### SetN64_GetPackBaseAndSize

```c
void SetN64_GetPackBaseAndSize(int *directory, int **packBaseOut, int *packSizeOut);
```

Returns the base and total size of a pack.

Behavior:

- Stores the directory address as the base and the offset after the last section as the size.

Parameters:

- `directory`: Pack directory: a count word followed by byte offsets from the pack start.
- `packBaseOut`: Receives the base address.
- `packSizeOut`: Receives the size in bytes.

### SetN64_GetRecordBlockSize

```c
int SetN64_GetRecordBlockSize(int *recordHeader);
```

Returns the byte size of a record block.

Behavior:

- Multiplies the two header words and adds the 8-byte header. Writes nothing.

Parameters:

- `recordHeader`: Block header of record size and record count.

Returns: The block size in bytes.

### SetN64_GetChunkStorage

```c
void SetN64_GetChunkStorage(struct ActorAnimationEventTable *chunk, void **storageOut, s32 *sizeOut);
```

Returns the storage span of a chunk.

Behavior:

- Outputs the chunk address and entry size times entry count plus the 8-byte header.

Parameters:

- `chunk`: Chunk header.
- `storageOut`: Receives the chunk address.
- `sizeOut`: Receives the byte size.

### SetN64_GetChunkPayload

```c
void *SetN64_GetChunkPayload(int *chunk, int *sizeOut);
```

Returns the payload of a chunk and its size.

Behavior:

- Outputs the product of the two header words and points past the header.

Parameters:

- `chunk`: Chunk header.
- `sizeOut`: Receives the payload size in bytes.

Returns: Address of the payload.

### SetN64_TransposeRecords

```c
void SetN64_TransposeRecords(void *sourceBlock, void *destinationBlock, s32 copyBack);
```

Transposes a byte matrix of fixed size records into columns.

Behavior:

- Copies the 8-byte header, then writes each column of the source in turn. With copyBack it copies header and matrix over the source.

Parameters:

- `sourceBlock`: Header of row count and row width followed by the matrix.
- `destinationBlock`: Output of the same size; it MUST NOT overlap the source.
- `copyBack`: Nonzero to copy the result back into the source.

### SetN64_SpawnModelEffect

```c
void *SetN64_SpawnModelEffect(char *container, s32 *referenceCounter, s32 modelId, CVector3 rotation, CVector3 position, s32 effectOwner, f32 initialLifetime);
```

Spawns a short lived model effect in a pool.

Behavior:

- Does nothing when screen images are off or the model is unknown. Otherwise it takes a slot, recycling the tail if none is free, and fills model, position raised by 10.24, rotation, owner, lifetime, default or local-setting definition and an 81.92 half-extent box. It increments the reference counter and samples world lighting.

Parameters:

- `container`: Effect pool.
- `referenceCounter`: Live effect counter, or 0.
- `modelId`: Model id of the effect.
- `rotation`: Copied into the slot rotation vector.
- `position`: Spawn position in world units.
- `effectOwner`: Stored as the slot owner; callers pass a ground polygon.
- `initialLifetime`: Lifetime in fifteenths of a second; 0 or less never times out.

Returns: The effect slot, or null when nothing was spawned.

### SetN64_UpdateEffectPool

```c
void SetN64_UpdateEffectPool(EffectSlotPool *world);
```

Ages and moves every active effect of a pool.

Behavior:

- Subtracts the frame time from positive lifetimes. An effect that times out, or leaves g_cameraVolumeBounds without flag 0x200, returns to the free list and lowers its counter. Others update motion and bounds.

Parameters:

- `world`: Effect pool.

### SetN64_InitializeEffectSlot

```c
void SetN64_InitializeEffectSlot(struct EffectSlot *effectSlot);
```

Initializes an effect slot.

Behavior:

- Sets the default effect definition, active to 3 and state to 0.

Parameters:

- `effectSlot`: Slot to initialize.

### SetN64_UpdateEffectMotionAndBounds

```c
void SetN64_UpdateEffectMotionAndBounds(EffectSlot *effect);
```

Moves an effect for the frame and rebuilds its bounds.

Behavior:

- Counts down a positive hold time, updates model and scale, zeroes the rotation vector for a non-default definition and moves the effect with collision, using the secondary context for gate flag 4. The box is rebuilt from g_effectDefaultRadius.

Parameters:

- `effect`: Effect to update.

### SetN64_RecycleGlobalEffectNode

```c
void SetN64_RecycleGlobalEffectNode(EffectSlot *node);
```

Returns an effect of the global pool to its free list.

Behavior:

- For a slot in use it clears the flag, lowers its counter, unlinks it from the global active list and pushes it on the global free list. Otherwise it does nothing.

Parameters:

- `node`: Effect to recycle.

### SetN64_DrawVisibleEffects

```c
void SetN64_DrawVisibleEffects(char *effectPool, char *view);
```

Draws the effects of a pool that the camera can see.

Behavior:

- Queues each active effect that overlaps the clip bounds and frustum as a cached model in one batch. A lifetime above 0 and up to g_effectDefaultUpperBound sets the model fill alpha to fade it.

Parameters:

- `effectPool`: Effect pool.
- `view`: Gameplay camera.

### SetN64_CollectVisibleEffectNodes

```c
void SetN64_CollectVisibleEffectNodes(EffectSlotPool *effectPool, Shared_World *results);
```

Adds the interactive effects in view to the world list.

Behavior:

- Clears every active effect cached resource. Effects with visibility bits 0x30000 equal to 0x20000, no flag 0x100, an allowed interaction and bounds overlapping g_cameraVolumeBounds are appended until the list holds 512.

Parameters:

- `effectPool`: Effect pool.
- `results`: World receiving the interactive entries.

### SetN64_AllocateActorFromPool

```c
void *SetN64_AllocateActorFromPool(EffectSlotPool *container);
```

Takes an actor from an effect pool.

Behavior:

- Recycles the tail actor when none is free, moves the first free slot to the front of the active list, marks it in use, resets its motion and zeroes its lifetime.

Parameters:

- `container`: Effect pool with at least one slot.

Returns: The actor.

### SetN64_RecycleEffectNode

```c
void SetN64_RecycleEffectNode(void *container, EffectSlot *actor);
```

Returns an effect to the free list of its pool.

Behavior:

- For a slot in use it clears the flag, lowers its counter, unlinks it from the pool active list and pushes it on the free list. Otherwise it does nothing.

Parameters:

- `container`: Effect pool that holds the effect.
- `actor`: Effect to recycle.

### SetN64_OnWorldViewDraw

```c
void SetN64_OnWorldViewDraw(void);
```

Perform the no-op callback.

Behavior:

- Does nothing.

### SetN64_ClearFrameDirection

```c
void SetN64_ClearFrameDirection(Frame *frame);
```

Clears the direction of a frame.

Behavior:

- Sets the x and y of the frame direction to 0.

Parameters:

- `frame`: Frame to clear.

### SetN64_OnFrameComplete

```c
void SetN64_OnFrameComplete(void *schedule);
```

Hook called when a frame completes.

Behavior:

- Does nothing.

Parameters:

- `schedule`: Scheduler task.

### SetN64_SetFrameDirection

```c
void SetN64_SetFrameDirection(Frame *frame, CVector3 *directionStorage);
```

Sets and normalizes the direction of a frame.

Behavior:

- Copies the vector into the frame and normalizes it.

Parameters:

- `frame`: Frame to update.
- `directionStorage`: Direction vector.

### SetN64_GetRecordOutputs

```c
void SetN64_GetRecordOutputs(Player *source, int *word, float *third, float *fourth, float *second);
```

Reads a player motion word and position into separate outputs.

Behavior:

- Stores the second actor motion word and the position z, x and y.

Parameters:

- `source`: Player to read.
- `word`: Receives actorMotionWords[1].
- `third`: Receives the position x.
- `fourth`: Receives the position y.
- `second`: Receives the position z.

### SetN64_EmptyFrameDirectionHookUs

```c
void SetN64_EmptyFrameDirectionHookUs(void);
```

Perform no operation.

Behavior:

- Does nothing.

### SetN64_EmptyFrameDirectionHookSecondUs

```c
void SetN64_EmptyFrameDirectionHookSecondUs(void);
```

Perform no operation.

Behavior:

- Does nothing.

### SetN64_EmptyFrameDirectionHookEu

```c
void SetN64_EmptyFrameDirectionHookEu(void);
```

Perform no operation.

Behavior:

- Does nothing.

### SetN64_EmptyFrameDirectionHookSecondEu

```c
void SetN64_EmptyFrameDirectionHookSecondEu(void);
```

Perform no operation.

Behavior:

- Does nothing.

### SetN64_EmptySessionHookRev1A

```c
void SetN64_EmptySessionHookRev1A(void);
```

First empty session hook of the US rev 1 build.

Behavior:

- Does nothing.

### SetN64_EmptySessionHookRev1B

```c
void SetN64_EmptySessionHookRev1B(void);
```

Second empty session hook of the US rev 1 build.

Behavior:

- Does nothing.

### SetN64_EmptySessionHookRev1C

```c
void SetN64_EmptySessionHookRev1C(void);
```

Third empty session hook of the US rev 1 build.

Behavior:

- Does nothing.

### SetN64_EmptySessionHookDeA

```c
void SetN64_EmptySessionHookDeA(void);
```

First empty session hook of the DE build.

Behavior:

- Does nothing.

### SetN64_EmptySessionHookDeB

```c
void SetN64_EmptySessionHookDeB(void);
```

Perform no operation.

Behavior:

- Does nothing.

### SetN64_SetupLoadingBackdrop

```c
void SetN64_SetupLoadingBackdrop(GameSession *state);
```

Draws the loading backdrop with its spinning model.

Behavior:

- Turns off the fog effect and model fill. When model 3600 exists it sets up the view, yaws the model by the transition time, draws it and draws the backdrop text of this build.

Parameters:

- `state`: Game session.

### SetN64_DrawFullscreenBackdrop

```c
void SetN64_DrawFullscreenBackdrop(void *session);
```

Draws the full screen backdrop image.

Behavior:

- Clears the depth rectangle, fills the frame with black and draws the sprite resource 902 scaled to the screen when it has a size.

Parameters:

- `session`: Game session.

### SetN64_DrawCreditsLines

```c
void SetN64_DrawCreditsLines(s32 session);
```

Draws the visible lines of the scrolling credits.

Behavior:

- Sets up text drawing and walks lines from the current one, stepping down the screen until past the bottom. Alpha is 16 times y, capped at 255, so lines fade near the top. EU builds pick the language table.

Parameters:

- `session`: Unused session word.

Note: The top edge is a zero-valued local, which keeps 0.0f in one saved register as the ROM does.

### CCredits_UpdateScroll

```c
void CCredits_UpdateScroll(void *session);
```

Scrolls the credits by one frame.

Behavior:

- While a skip is pending it counts down the timer, then selects the spawn after credits or fades to mode 1 and marks the credits seen. Otherwise it raises the scroll, steps to the next line past the boundary and requests the skip at the end of the list.

Parameters:

- `session`: Game session.

### SetN64_InitFrameRing

```c
void SetN64_InitFrameRing(RenderState *state);
```

Initializes the scheduler, the frame ring and the sound context.

Behavior:

- Starts the scheduler thread and registers the game client, begins the fade in, resets the sky matrix and cinema state, resets the options on a cold boot, links each frame of the ring with its colour buffer, advances the display and initializes sound.

Parameters:

- `state`: Render state of the session.

### currentGame

```c
static inline Shared_Game *currentGame(void);
```

Returns the game settings record.

Behavior:

- Returns the address of g_gameSettings and writes nothing.

Returns: The game settings.

### gameStatus

```c
static inline CGameStatus *gameStatus(void);
```

Returns the round counters of the game settings.

Behavior:

- Returns the address of the counters and writes nothing.

Returns: The round counters.

### SetN64_RunGameLoop

```c
void SetN64_RunGameLoop(GameSession *session);
```

Runs the main game thread: brings up video and the game, then serves the scheduler forever.

Behavior:

- Sets up heap and video, hangs on an unsupported TV type, allocates buffers, builds the frame ring, player pools and frontend. Then it loops on messages: 1 updates the game mode, 2 records the finished frame and times the next, 4 (pre-reset) stops controllers and fades to mode 20.

Parameters:

- `session`: Game session driven by the loop.

---

## Related

- Uses: [display](../../Include/Common/display.md), [gameplay_camera](../../Include/Common/gameplay_camera.md), [menu_model_preview](../../Include/Common/menu_model_preview.md), [pak_profile_load](../../Include/Common/pak_profile_load.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [rendersettings](../../Include/Common/rendersettings.md), [Include/Common/results](../../Include/Common/results.md), [round_session](../../Include/Common/round_session.md), [timing_world](../../Include/Common/timing_world.md), [vector](../../Include/Common/vector.md), [vector4f](../../Include/Common/vector4f.md), [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md), [ovlgame_initializeplayerpool](../../Include/Ovlgame/ovlgame_initializeplayerpool.md), [render_buffer_resources](../../Include/Ovlgame/render_buffer_resources.md), [scene_dispatchandrecyclequeuedtriggers](../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [resident_texture_menu_views](../../Include/Render/resident_texture_menu_views.md), [engine_data_source](../../Include/System/engine_data_source.md), [cartridge_dma_and_audio_timing_views](../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [types](../../Include/types.md), [insthdr](Instance/insthdr.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [Source/Ai/Devices/movingai](../Ai/Devices/movingai.md), [spawnai](../Ai/Devices/spawnai.md), [portal](../Ai/Nav/portal.md), [nav](../Ai/nav.md), [Source/Ai/player](../Ai/player.md), [playerai](../Ai/playerai.md), [camera](../Camera/camera.md), [BitArray](Anim/BitArray.md), [GAState](Anim/GAState.md), [compressed_motion](Anim/compressed_motion.md), [RAXPlayer](Audio/RAXPlayer.md), [audioworld](Audio/audioworld.md), [sequencer](Audio/sequencer.md), [Source/Engine/Cache/cache](Cache/cache.md), [gobjinst](Instance/gobjinst.md), [simpinst](Instance/simpinst.md), [instcol](Unicol/instcol.md), [polycol](Unicol/polycol.md), [vhandler](Virtual/vhandler.md), [actor_state_bits](actor_state_bits.md), [animpool](animpool.md), [events](events.md), [geometry](geometry.md), [lighting](lighting.md), [link](link.md), [particle](particle.md), [Source/Engine/scene](scene.md), [simppool](simppool.md), [tengine](tengine.md), [textload](textload.md), [visdata_decoderegiongrid](visdata_decoderegiongrid.md), [volume](volume.md), [preview](../Frontend/preview.md), [pools](../Menu/Items/pools.md), [Source/Menu/Items/scene](../Menu/Items/scene.md), [Source/Menu/Items/session](../Menu/Items/session.md), [track](../Menu/track.md), [track_angles](../Menu/track_angles.md), [Source/Ovlgame/scene](../Ovlgame/scene.md), [smp_overlay](../Ui/Tsmos/Smp/smp_overlay.md), [ai](../ai.md), [ovlgame](../ovlgame.md), [pickup](../pickup.md)
- Related Blobs: none
