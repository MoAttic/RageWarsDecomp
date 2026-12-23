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

No docblock yet.

### SetN64_GetPackSection

```c
void *SetN64_GetPackSection(void *table, s32 index);
```

Return the byte address named by an indexed word offset from the base.

### SetN64_GetSizedPackSection

```c
s32 SetN64_GetSizedPackSection(s32 packAddress, s32 sectionIndex, s32 *sectionSizeOut);
```

No docblock yet.

### SetN64_GetPackSectionSize

```c
s32 SetN64_GetPackSectionSize(s32 *table, s32 index);
```

No docblock yet.

### SetN64_GetDirectoryEntry

```c
int SetN64_GetDirectoryEntry(int *directory, int bankOffset, int level);
```

Add an indexed word from the first argument to the second argument.

### SetN64_LocatePackSection

```c
s32 SetN64_LocatePackSection(void *directory, s32 bankOffset, s32 sectionIndex, s32 *sectionSizeOut);
```

No docblock yet.

### SetN64_GetPackSectionOffsetAndSize

```c
s32 SetN64_GetPackSectionOffsetAndSize(s32 directoryAddress, s32 sectionIndex, s32 *sectionSizeOut);
```

No docblock yet.

### SetN64_GetPackBaseAndSize

```c
void SetN64_GetPackBaseAndSize(int *directory, int **packBaseOut, int *packSizeOut);
```

No docblock yet.

### SetN64_GetRecordBlockSize

```c
int SetN64_GetRecordBlockSize(int *recordHeader);
```

No docblock yet.

### SetN64_GetChunkStorage

```c
void SetN64_GetChunkStorage(struct ActorAnimationEventTable *chunk, void **storageOut, s32 *sizeOut);
```

No docblock yet.

### SetN64_GetChunkPayload

```c
void *SetN64_GetChunkPayload(int *chunk, int *sizeOut);
```

No docblock yet.

### SetN64_TransposeRecords

```c
void SetN64_TransposeRecords(void *sourceBlock, void *destinationBlock, s32 copyBack);
```

No docblock yet.

### SetN64_SpawnModelEffect

```c
void *SetN64_SpawnModelEffect(char *container, s32 *referenceCounter, s32 modelId, CVector3 rotation, CVector3 position, s32 effectOwner, f32 initialLifetime);
```

No docblock yet.

### SetN64_UpdateEffectPool

```c
void SetN64_UpdateEffectPool(EffectSlotPool *world);
```

No docblock yet.

### SetN64_InitializeEffectSlot

```c
void SetN64_InitializeEffectSlot(struct EffectSlot *effectSlot);
```

No docblock yet.

### SetN64_UpdateEffectMotionAndBounds

```c
void SetN64_UpdateEffectMotionAndBounds(EffectSlot *effect);
```

No docblock yet.

### SetN64_RecycleGlobalEffectNode

```c
void SetN64_RecycleGlobalEffectNode(EffectSlot *node);
```

Unlink an active node and return it to the global free list.

### SetN64_DrawVisibleEffects

```c
void SetN64_DrawVisibleEffects(char *effectPool, char *view);
```

No docblock yet.

### SetN64_CollectVisibleEffectNodes

```c
void SetN64_CollectVisibleEffectNodes(EffectSlotPool *effectPool, Shared_World *results);
```

No docblock yet.

### SetN64_AllocateActorFromPool

```c
void *SetN64_AllocateActorFromPool(EffectSlotPool *container);
```

No docblock yet.

### SetN64_RecycleEffectNode

```c
void SetN64_RecycleEffectNode(void *container, EffectSlot *actor);
```

Unlink an active node and return it to the container's free list.

### SetN64_OnWorldViewDraw

```c
void SetN64_OnWorldViewDraw(void);
```

Perform the no-op callback.

### SetN64_ClearFrameDirection

```c
void SetN64_ClearFrameDirection(Frame *frame);
```

No docblock yet.

### SetN64_OnFrameComplete

```c
void SetN64_OnFrameComplete(void *schedule);
```

No docblock yet.

### SetN64_SetFrameDirection

```c
void SetN64_SetFrameDirection(Frame *frame, CVector3 *directionStorage);
```

No docblock yet.

### SetN64_GetRecordOutputs

```c
void SetN64_GetRecordOutputs(RecordOutputFieldsView *source, int *word, float *third, float *fourth, float *second);
```

Copy four scalar fields from the source into output pointers.

### SetN64_EmptyFrameDirectionHookUs

```c
void SetN64_EmptyFrameDirectionHookUs(void);
```

Perform no operation.

### SetN64_EmptyFrameDirectionHookSecondUs

```c
void SetN64_EmptyFrameDirectionHookSecondUs(void);
```

Perform no operation.

### SetN64_EmptyFrameDirectionHookEu

```c
void SetN64_EmptyFrameDirectionHookEu(void);
```

Perform no operation.

### SetN64_EmptyFrameDirectionHookSecondEu

```c
void SetN64_EmptyFrameDirectionHookSecondEu(void);
```

Perform no operation.

### SetN64_EmptySessionHookRev1A

```c
void SetN64_EmptySessionHookRev1A(void);
```

No docblock yet.

### SetN64_EmptySessionHookRev1B

```c
void SetN64_EmptySessionHookRev1B(void);
```

No docblock yet.

### SetN64_EmptySessionHookRev1C

```c
void SetN64_EmptySessionHookRev1C(void);
```

No docblock yet.

### SetN64_EmptySessionHookDeA

```c
void SetN64_EmptySessionHookDeA(void);
```

No docblock yet.

### SetN64_EmptySessionHookDeB

```c
void SetN64_EmptySessionHookDeB(void);
```

Perform no operation.

### SetN64_SetupLoadingBackdrop

```c
void SetN64_SetupLoadingBackdrop(TimedSessionTransitionView *state);
```

No docblock yet.

### SetN64_DrawFullscreenBackdrop

```c
void SetN64_DrawFullscreenBackdrop(void *session);
```

No docblock yet.

### SetN64_DrawCreditsLines

```c
void SetN64_DrawCreditsLines(s32 session);
```

No docblock yet.

### CCredits_UpdateScroll

```c
void CCredits_UpdateScroll(void *session);
```

No docblock yet.

### SetN64_InitFrameRing

```c
void SetN64_InitFrameRing(RenderState *state);
```

No docblock yet.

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

Parameters:

- `session`: The game session the main loop drives.

---

## Related

- Uses: [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [display](../../Include/Common/display.md), [gameplay_camera](../../Include/Common/gameplay_camera.md), [menu_model_preview](../../Include/Common/menu_model_preview.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [rendersettings](../../Include/Common/rendersettings.md), [Include/Common/results](../../Include/Common/results.md), [round_session](../../Include/Common/round_session.md), [timing_world](../../Include/Common/timing_world.md), [vector](../../Include/Common/vector.md), [vector4f](../../Include/Common/vector4f.md), [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md), [ovlgame_initializeplayerpool](../../Include/Ovlgame/ovlgame_initializeplayerpool.md), [render_buffer_resources](../../Include/Ovlgame/render_buffer_resources.md), [scene_dispatchandrecyclequeuedtriggers](../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [resident_texture_menu_views](../../Include/Render/resident_texture_menu_views.md), [engine_data_source](../../Include/System/engine_data_source.md), [cartridge_dma_and_audio_timing_views](../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [types](../../Include/types.md), [insthdr](Instance/insthdr.md), [defs](defs.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [Source/Ai/Devices/movingai](../Ai/Devices/movingai.md), [spawnai](../Ai/Devices/spawnai.md), [portal](../Ai/Nav/portal.md), [nav](../Ai/nav.md), [Source/Ai/player](../Ai/player.md), [playerai](../Ai/playerai.md), [camera](../Camera/camera.md), [BitArray](Anim/BitArray.md), [GAState](Anim/GAState.md), [compressed_motion](Anim/compressed_motion.md), [RAXPlayer](Audio/RAXPlayer.md), [audioworld](Audio/audioworld.md), [sequencer](Audio/sequencer.md), [Source/Engine/Cache/cache](Cache/cache.md), [gobjinst](Instance/gobjinst.md), [simpinst](Instance/simpinst.md), [instcol](Unicol/instcol.md), [polycol](Unicol/polycol.md), [vhandler](Virtual/vhandler.md), [actor_state_bits](actor_state_bits.md), [animpool](animpool.md), [events](events.md), [geometry](geometry.md), [lighting](lighting.md), [link](link.md), [particle](particle.md), [Source/Engine/scene](scene.md), [simppool](simppool.md), [tengine](tengine.md), [textload](textload.md), [visdata_decoderegiongrid](visdata_decoderegiongrid.md), [volume](volume.md), [preview](../Frontend/preview.md), [pools](../Menu/Items/pools.md), [Source/Menu/Items/scene](../Menu/Items/scene.md), [Source/Menu/Items/session](../Menu/Items/session.md), [track](../Menu/track.md), [track_angles](../Menu/track_angles.md), [Source/Ovlgame/scene](../Ovlgame/scene.md), [smp_overlay](../Ui/Tsmos/Smp/smp_overlay.md), [ai](../ai.md), [ovlgame](../ovlgame.md), [pickup](../pickup.md)
- Related Blobs: none
