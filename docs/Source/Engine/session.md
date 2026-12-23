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

### struct RecordOutputFieldsView

```c
struct RecordOutputFieldsView
```

Record whose output fields SetN64_GetRecordOutputs reads.

Behavior:

- Holds the second, third and fourth scalar and the output word of the record.

### struct TimedSessionTransitionView

```c
struct TimedSessionTransitionView
```

Transition fields of the game session.

Behavior:

- Holds the transition timer, the transition target and the transition phase.

### struct SessionHandlerRow

```c
struct SessionHandlerRow
```

One state-dispatch row of the session update handlers.

Behavior:

- Holds the update function of one session mode. The row is 0xC bytes long.

### struct SessionPlayerItemResetView

```c
struct SessionPlayerItemResetView
```

Session fields the player item reset reads.

Behavior:

- Holds the first byte of the player pool and of the actor pools.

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

### struct IntroBackdropStateView

```c
struct IntroBackdropStateView
```

Intro backdrop state.

Behavior:

- Holds the word that records whether the backdrop pool was cleared.

### struct RoundSessionItemStateView

```c
struct RoundSessionItemStateView
```

Round state fields of the game session.

Behavior:

- Holds a reserved word and the base of the selection key.

## Functions

### SetN64_GetPackSize

```c
s32 SetN64_GetPackSize(s32 *bitSet);
```

Returns the total size of a pack.

Behavior:

- Reads the pack base and size through SetN64_GetPackBaseAndSize and returns the size.

Parameters:

- `bitSet`: Pack directory.

Returns: The pack size in bytes.

### SetN64_GetPackSection

```c
void *SetN64_GetPackSection(void *table, s32 index);
```

Return the byte address named by an indexed word offset from the base.

Behavior:

- Reads the offset in the directory entry at the index and adds it to the pack address.

Parameters:

- `table`: Pack directory.
- `index`: Section index.

Returns: Address of the section.

### SetN64_GetSizedPackSection

```c
s32 SetN64_GetSizedPackSection(s32 packAddress, s32 sectionIndex, s32 *sectionSizeOut);
```

Returns a section of a pack and its size.

Behavior:

- Computes the size as the next entry offset minus the entry offset and returns the pack address plus the entry offset.

Parameters:

- `packAddress`: Pack address.
- `sectionIndex`: Section index.
- `sectionSizeOut`: Receives the section size.

Returns: Address of the section.

### SetN64_GetPackSectionSize

```c
s32 SetN64_GetPackSectionSize(s32 *table, s32 index);
```

Returns the size of a pack section.

Behavior:

- Returns the next entry offset minus the entry offset of the section.

Parameters:

- `table`: Pack directory.
- `index`: Section index.

Returns: The section size in bytes.

### SetN64_GetDirectoryEntry

```c
int SetN64_GetDirectoryEntry(int *directory, int bankOffset, int level);
```

Add an indexed word from the first argument to the second argument.

Behavior:

- Adds the offset stored in the entry at the level to the bank offset.

Parameters:

- `directory`: Directory.
- `bankOffset`: Base offset.
- `level`: Entry index.

Returns: The resolved offset.

### SetN64_LocatePackSection

```c
s32 SetN64_LocatePackSection(void *directory, s32 bankOffset, s32 sectionIndex, s32 *sectionSizeOut);
```

Locates a section of a pack in a bank and returns its size.

Behavior:

- Computes the size from the neighbouring entry offsets and returns the bank offset plus the entry offset.

Parameters:

- `directory`: Pack directory.
- `bankOffset`: Base offset.
- `sectionIndex`: Section index.
- `sectionSizeOut`: Receives the section size.

Returns: Offset of the section.

### SetN64_GetPackSectionOffsetAndSize

```c
s32 SetN64_GetPackSectionOffsetAndSize(s32 directoryAddress, s32 sectionIndex, s32 *sectionSizeOut);
```

Returns the offset and size of a pack section.

Behavior:

- Computes the size from the neighbouring entry offsets and returns the entry offset.

Parameters:

- `directoryAddress`: Directory address.
- `sectionIndex`: Section index.
- `sectionSizeOut`: Receives the section size.

Returns: Offset of the section.

### SetN64_GetPackBaseAndSize

```c
void SetN64_GetPackBaseAndSize(int *directory, int **packBaseOut, int *packSizeOut);
```

Returns the base and total size of a pack.

Behavior:

- Stores the directory address as the base and the offset of the last entry as the size.

Parameters:

- `directory`: Pack directory.
- `packBaseOut`: Receives the base address.
- `packSizeOut`: Receives the size.

### SetN64_GetRecordBlockSize

```c
int SetN64_GetRecordBlockSize(int *recordHeader);
```

Returns the byte size of a record block.

Behavior:

- Returns the record size times the record count plus the 8 byte header.

Parameters:

- `recordHeader`: Block header with the count and size.

Returns: The block size.

### SetN64_GetChunkStorage

```c
void SetN64_GetChunkStorage(struct ActorAnimationEventTable *chunk, void **storageOut, s32 *sizeOut);
```

Returns the storage span of a chunk.

Behavior:

- Stores the chunk address and the entry size times the count plus 8.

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

- Stores the first word times the second word as the size and returns the data after the header.

Parameters:

- `chunk`: Chunk header.
- `sizeOut`: Receives the payload size.

Returns: Address of the payload.

### SetN64_TransposeRecords

```c
void SetN64_TransposeRecords(void *sourceBlock, void *destinationBlock, s32 copyBack);
```

Transposes a block of fixed size records.

Behavior:

- Copies the 8 byte header to the destination, then writes the bytes of each column of the source rows as the rows of the destination. With copyBack set it copies the result over the source.

Parameters:

- `sourceBlock`: Source block.
- `destinationBlock`: Destination block.
- `copyBack`: Nonzero to copy the result back into the source.

### SetN64_SpawnModelEffect

```c
void *SetN64_SpawnModelEffect(char *container, s32 *referenceCounter, s32 modelId, CVector3 rotation, CVector3 position, s32 effectOwner, f32 initialLifetime);
```

Spawns a short lived model effect in a pool.

Behavior:

- Returns without an effect when screen images are off or the model id is unknown. It recycles the oldest effect when none is free, moves a free slot to the front of the active list and resets its motion. The slot gets the model, the position raised by 10.24, the owner, the lifetime and a 81.92 bounding box. It counts the reference counter, takes the definition from the local flag, samples the world lighting at the center and returns the slot.

Parameters:

- `container`: Effect pool.
- `referenceCounter`: Optional counter that tracks live effects.
- `modelId`: Model id of the effect.
- `rotation`: Rotation of the effect.
- `position`: Position of the effect.
- `effectOwner`: Owner of the effect.
- `initialLifetime`: Lifetime in seconds.

Returns: The effect slot, or null.

### SetN64_UpdateEffectPool

```c
void SetN64_UpdateEffectPool(EffectSlotPool *world);
```

Updates every active effect of a pool.

Behavior:

- Walks the active list, lowers each effect's lifetime by the frame time and recycles it when it ends. Other effects update their motion and bounds.

Parameters:

- `world`: Effect pool.

### SetN64_InitializeEffectSlot

```c
void SetN64_InitializeEffectSlot(struct EffectSlot *effectSlot);
```

Initializes an effect slot.

Behavior:

- Points the slot at the default effect definition and sets its active value to 3 and its state to 0.

Parameters:

- `effectSlot`: Slot to initialize.

### SetN64_UpdateEffectMotionAndBounds

```c
void SetN64_UpdateEffectMotionAndBounds(EffectSlot *effect);
```

Moves an effect for the frame and updates its bounds.

Behavior:

- Picks the collision context by the definition's gate flag, counts down the motion hold time and moves the effect with collision when it is not held. It then rebuilds the bounding box from the position and the radius.

Parameters:

- `effect`: Effect to update.

### SetN64_RecycleGlobalEffectNode

```c
void SetN64_RecycleGlobalEffectNode(EffectSlot *node);
```

Unlink an active node and return it to the global free list.

Behavior:

- For an effect still in use it clears the in-use flag, lowers its reference counter, unlinks it from the active list and pushes it on the free list.

Parameters:

- `node`: Effect to recycle.

### SetN64_DrawVisibleEffects

```c
void SetN64_DrawVisibleEffects(char *effectPool, char *view);
```

Draws the visible effects of a pool.

Behavior:

- Begins a model batch, draws each active effect inside the view bounds as a cached model and flushes the batch.

Parameters:

- `effectPool`: Effect pool.
- `view`: Camera used.

### SetN64_CollectVisibleEffectNodes

```c
void SetN64_CollectVisibleEffectNodes(EffectSlotPool *effectPool, Shared_World *results);
```

Collects the visible effects into the world's lists.

Behavior:

- Clears each effect's cached resource and adds the ones that pass the bounds and flag checks to the interactive list, up to 512.

Parameters:

- `effectPool`: Effect pool.
- `results`: World that receives the lists.

### SetN64_AllocateActorFromPool

```c
void *SetN64_AllocateActorFromPool(EffectSlotPool *container);
```

Takes an actor from an effect pool.

Behavior:

- Recycles the oldest actor when none is free, moves the first free slot to the front of the active list, sets its in-use flag, resets its motion and zeroes its lifetime.

Parameters:

- `container`: Effect pool.

Returns: The actor.

### SetN64_RecycleEffectNode

```c
void SetN64_RecycleEffectNode(void *container, EffectSlot *actor);
```

Unlink an active node and return it to the container's free list.

Behavior:

- For an effect still in use it clears the in-use flag, lowers its reference counter, unlinks it from the pool's active list and pushes it on the free list.

Parameters:

- `container`: Effect pool.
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
void SetN64_GetRecordOutputs(RecordOutputFieldsView *source, int *word, float *third, float *fourth, float *second);
```

Copy four scalar fields from the source into output pointers.

Behavior:

- Copies the output word and the second, third and fourth scalars to the outputs.

Parameters:

- `source`: Record to read.
- `word`: Receives the output word.
- `third`: Receives the third scalar.
- `fourth`: Receives the fourth scalar.
- `second`: Receives the second scalar.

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
void SetN64_SetupLoadingBackdrop(TimedSessionTransitionView *state);
```

Draws the loading backdrop.

Behavior:

- Turns off the fog and the model fill and looks up the backdrop model 3600. When it exists it sets up the viewport, builds a view matrix turned by the transition timer, draws the model and draws the backdrop text lines.

Parameters:

- `state`: Session transition state.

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

Draws the visible lines of the credits.

Behavior:

- Sets up the text drawing, then draws each credit line from the current line down the screen from the scroll position with a fade alpha, until the lines pass the bottom of the viewport.

Parameters:

- `session`: Game session.

### CCredits_UpdateScroll

```c
void CCredits_UpdateScroll(void *session);
```

Scrolls the credits by one frame.

Behavior:

- While the skip request is set it counts down the line timer and then leaves the credits, to the selected spawn or the front end, and records that the credits were seen. Otherwise it moves the scroll up by a step by the viewport height, advances to the next line when the scroll passes the boundary and requests the skip at the last line.

Parameters:

- `session`: Game session.

### SetN64_InitFrameRing

```c
void SetN64_InitFrameRing(RenderState *state);
```

Initializes the frame ring and the scheduler.

Behavior:

- Creates the scheduler message queue, starts the scheduler thread and registers the game as its client. It starts the session fade in, resets the display list cursor and the sky matrix, resets the options on a cold boot, initializes each frame of the ring and the display state, and initializes the sound context.

Parameters:

- `state`: Render state of the session.

### currentGame

```c
static inline Shared_Game *currentGame(void);
```

No docblock yet.

### gameStatus

```c
static inline CGameStatus *gameStatus(void);
```

No docblock yet.

### SetN64_RunGameLoop

```c
void SetN64_RunGameLoop(GameSession *session);
```

Main game thread: brings up video and the overlays, clears the frame buffers, starts the menu and player state, then serves the scheduler's messages forever.

Behavior:

- Starts the audio heap and the video manager and halts on an unsupported TV type. It allocates the render buffers, sets the refresh rate by the TV type, resets the scheduler counters, builds the frame ring, resets the player and actor pools and loads the scene resources and the front end. It then loops forever on scheduler messages, running the game mode update, the frame timing and the display work of each frame.

Parameters:

- `session`: The game session the main loop drives.

---

## Related

- Uses: [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [display](../../Include/Common/display.md), [gameplay_camera](../../Include/Common/gameplay_camera.md), [menu_model_preview](../../Include/Common/menu_model_preview.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [rendersettings](../../Include/Common/rendersettings.md), [Include/Common/results](../../Include/Common/results.md), [round_session](../../Include/Common/round_session.md), [timing_world](../../Include/Common/timing_world.md), [vector](../../Include/Common/vector.md), [vector4f](../../Include/Common/vector4f.md), [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md), [ovlgame_initializeplayerpool](../../Include/Ovlgame/ovlgame_initializeplayerpool.md), [render_buffer_resources](../../Include/Ovlgame/render_buffer_resources.md), [scene_dispatchandrecyclequeuedtriggers](../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [resident_texture_menu_views](../../Include/Render/resident_texture_menu_views.md), [engine_data_source](../../Include/System/engine_data_source.md), [cartridge_dma_and_audio_timing_views](../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [types](../../Include/types.md), [insthdr](Instance/insthdr.md), [defs](defs.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [Source/Ai/Devices/movingai](../Ai/Devices/movingai.md), [spawnai](../Ai/Devices/spawnai.md), [portal](../Ai/Nav/portal.md), [nav](../Ai/nav.md), [Source/Ai/player](../Ai/player.md), [playerai](../Ai/playerai.md), [camera](../Camera/camera.md), [BitArray](Anim/BitArray.md), [GAState](Anim/GAState.md), [compressed_motion](Anim/compressed_motion.md), [RAXPlayer](Audio/RAXPlayer.md), [audioworld](Audio/audioworld.md), [sequencer](Audio/sequencer.md), [Source/Engine/Cache/cache](Cache/cache.md), [gobjinst](Instance/gobjinst.md), [simpinst](Instance/simpinst.md), [instcol](Unicol/instcol.md), [polycol](Unicol/polycol.md), [vhandler](Virtual/vhandler.md), [actor_state_bits](actor_state_bits.md), [animpool](animpool.md), [events](events.md), [geometry](geometry.md), [lighting](lighting.md), [link](link.md), [particle](particle.md), [Source/Engine/scene](scene.md), [simppool](simppool.md), [tengine](tengine.md), [textload](textload.md), [visdata_decoderegiongrid](visdata_decoderegiongrid.md), [volume](volume.md), [preview](../Frontend/preview.md), [pools](../Menu/Items/pools.md), [Source/Menu/Items/scene](../Menu/Items/scene.md), [Source/Menu/Items/session](../Menu/Items/session.md), [track](../Menu/track.md), [track_angles](../Menu/track_angles.md), [Source/Ovlgame/scene](../Ovlgame/scene.md), [smp_overlay](../Ui/Tsmos/Smp/smp_overlay.md), [ai](../ai.md), [ovlgame](../ovlgame.md), [pickup](../pickup.md)
- Related Blobs: none
