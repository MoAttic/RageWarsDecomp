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

### struct ScreenModeState

```c
struct ScreenModeState
```

No docblock yet.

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

### SetN64_BeginFrameDisplayList

```c
void SetN64_BeginFrameDisplayList(void *world);
```

Starts the display list of the current frame.

Behavior:

- Points the cursor at the ring frame commands and emits segment 0, two setup lists, the depth image, a full screen viewport and scissor.

Parameters:

- `world`: Unused.

### SetN64_SubmitFrameTasks

```c
void SetN64_SubmitFrameTasks(Display *display, Frame *frame);
```

Sends the graphics tasks of a frame to the scheduler and advances the ring.

Behavior:

- Fills the frame task, and the second task of a dual frame with the alternate microcode, writes back the data cache and submits them. It bumps the frame counters, flips the buffer index and assigns the next frame its command buffers.

Parameters:

- `display`: Display ring to advance.
- `frame`: Built frame to submit.

### SetN64_ClearDepthRect

```c
void SetN64_ClearDepthRect(void *session, s32 ulx, s32 lrx, s32 uly, s32 lry, s32 interlaced);
```

Clears a rectangle of the depth buffer by drawing into it.

Behavior:

- Targets the depth image in fill mode and fills the far value. Interlaced, it alternates far and 0 by single lines in video mode 0, else by line pairs. It restores the frame colour image and leaves 2-cycle mode.

Parameters:

- `session`: Unused.
- `ulx`: Left x in pixels.
- `lrx`: Right x in pixels.
- `uly`: Top y in pixels.
- `lry`: Bottom y in pixels.
- `interlaced`: Nonzero selects the alternating line pattern.

### SetN64_DrawTextLines

```c
void SetN64_DrawTextLines(void *state, s32 drawBackdrop, char **lines, s32 x, s32 y, s32 lineStep, f32 scaleX, f32 scaleY);
```

Draws a list of centered text lines, optionally on a black screen.

Behavior:

- Scales y to the screen height, can clear depth and fill the screen black first, sets grey-white text with a one pixel shadow and draws each line.

Parameters:

- `state`: Session, passed on to the depth clear.
- `drawBackdrop`: Nonzero fills a black backdrop first.
- `lines`: Null terminated string list.
- `x`: Center x in pixels.
- `y`: First line y on a 222-line screen.
- `lineStep`: Line spacing, multiplied by the computed y scale.
- `scaleX`: Horizontal text scale factor.
- `scaleY`: Vertical text scale factor.

### hasFadeMode

```c
static __inline__ s32 hasFadeMode(u8 *mode);
```

Tells whether a screen fade is running.

Behavior:

- Reads the mode byte and writes nothing.

Parameters:

- `mode`: Fade mode byte.

Returns: 1 when nonzero, otherwise 0.

### SetN64_BuildAndSubmitSessionFrame

```c
void SetN64_BuildAndSubmitSessionFrame(TimingWorld *world);
```

Builds, times and submits one frame, then advances the screen fade.

Behavior:

- Builds the display list through the mode draw handler and fade overlay, records its size and build time, and submits it, or posts the done message when the cache slot says not to. Fade mode 1 fades in; mode 2 fades out and then enters mode 20. It then updates the cinema sequence.

Parameters:

- `world`: Session being drawn.

### averageFour

```c
static inline u32 averageFour(void);
```

Averages the recent frame retrace counts while ignoring the largest.

Behavior:

- Sums the last four counts, removes the maximum, adds 2 and divides by 3. Writes nothing.

Returns: The rounded up mean of the three smallest counts.

### idlePause

```c
static inline s32 idlePause(TimingWorld *world);
```

Tells whether the paused final sequence should lead to the credits.

Behavior:

- While no team wheel node is live and sequence request 120 is in its window, the first idle frame sets the round counters flag and requests a camera refresh. With the flag set it reports the playback pause state.

Parameters:

- `world`: Session; its live menu node count gates the flag.

Returns: 1 when the flag is involved and playback is paused, otherwise 0.

### SetN64_UpdateFrameTiming

```c
void SetN64_UpdateFrameTiming(TimingWorld *world);
```

Sets the frame time step, renders a frame and advances the session clocks.

Behavior:

- Derives ticks from recent retrace counts (at least 2, or 4 during a sequence outside the short-screen credits) and g_frameElapsedTime in fifteenths of a second, real time during a sequence. It compacts the cache, draws, advances clocks and may start a fade to the credits.

Parameters:

- `world`: Session being updated.

### SetN64_StartSessionThreads

```c
void SetN64_StartSessionThreads(void);
```

Starts the bootstrap thread of the game.

Behavior:

- Passes g_gameSession to SetN64_StartBootstrapThread.

### SetN64_StartBootstrapThread

```c
void SetN64_StartBootstrapThread(s32 *session);
```

Creates and starts the bootstrap thread.

Behavior:

- Zero fills its stack, creates thread 0 running SetN64_RunBootstrapThread with a zero argument and starts it.

Parameters:

- `session`: Unused.

### SetN64_StartGameThreadAndIdle

```c
void SetN64_StartGameThreadAndIdle(s32 *gameSession, s32 threadArgument);
```

Starts the game thread and turns the caller into the idle thread.

Behavior:

- Creates and starts thread 1 running SetN64_RunGameThread, clears the session enabled flag, sets the caller priority to g_videoFrameSchedulingMode and loops forever.

Parameters:

- `gameSession`: Game session.
- `threadArgument`: Argument handed to the game thread.

Note: Never returns.

### SetN64_AdvanceDisplayFrame

```c
void SetN64_AdvanceDisplayFrame(Display *display);
```

Selects the next frame of the display ring.

Behavior:

- Bumps the frame counters, flips the buffer index, makes the next ring frame current and assigns its primary and secondary command buffers.

Parameters:

- `display`: Display ring.

### SetN64_DrawColorRectangle

```c
void SetN64_DrawColorRectangle(void *session, u8 *color, s32 left, s32 top, s32 right, s32 bottom);
```

Draws a blended rectangle of one colour.

Behavior:

- Does nothing for zero alpha. Otherwise it emits 1-cycle state, the primitive colour and a fill rectangle with negative coordinates clamped to 0.

Parameters:

- `session`: Unused.
- `color`: Four bytes of red, green, blue and alpha.
- `left`: Left x in pixels.
- `top`: Top y.
- `right`: Right x.
- `bottom`: Bottom y.

### SetN64_CommitSessionInputs

```c
void SetN64_CommitSessionInputs(void *session);
```

Commits the controller input of the frame.

Behavior:

- Calls Control_CommitControllerInputs.

Parameters:

- `session`: Unused.

### SetN64_SelectSpawnAndStartSession

```c
void SetN64_SelectSpawnAndStartSession(GameSession *gameSession, s32 target);
```

Picks a spawn and starts a new round with a reset clock.

Behavior:

- Falls back to 0 when no placed object has the key, zeroes the game clock and first flag, then stores the selector and begins a fade to the round mode.

Parameters:

- `gameSession`: Game session.
- `target`: Spawn key.

### SetN64_ResetSessionPlayerPools

```c
void SetN64_ResetSessionPlayerPools(GameSession *owner, s32 count, s32 forceActive);
```

Rebuilds the camera and player pools of a session.

Behavior:

- Calls Pools_ResetActorPools and Player_InitializePlayerPool.

Parameters:

- `owner`: Game session.
- `count`: Number of players, 0 to only free.
- `forceActive`: Nonzero forces the single player active.

### SetN64_DrawSessionFade

```c
void SetN64_DrawSessionFade(struct GameSession *session);
```

Draws the black overlay of the session fade.

Behavior:

- Maps the session timer to alpha, opaque at 0 or below and clear above the fade limit, and draws it over the screen.

Parameters:

- `session`: Game session.

### SetN64_CompareByteStrings

```c
int SetN64_CompareByteStrings(u8 *a, u8 *b);
```

Compares two byte strings lexicographically.

Behavior:

- Compares unsigned bytes up to the first terminator. Writes nothing.

Parameters:

- `a`: NUL terminated string.
- `b`: NUL terminated string.

Returns: -1 when a sorts first or either pointer is null, 1 when b sorts first, 0 when equal.

### SetN64_CopyString

```c
u8 *SetN64_CopyString(u8 *destination, u8 *source);
```

Pointer hazard: No bounds check.

Copies a NUL terminated byte string.

Behavior:

- Copies bytes including the terminator, without a length limit.

Parameters:

- `destination`: Buffer large enough for the string.
- `source`: String to copy.

Returns: The destination.

### SetN64_IsModeThirteen

```c
int SetN64_IsModeThirteen(void);
```

Tells whether the session is in the round mode (13).

Behavior:

- Reads g_gameSession.mode and writes nothing.

Returns: 1 for mode 13, otherwise 0.

### SetN64_RunBootstrapThread

```c
void SetN64_RunBootstrapThread(s32 threadArgument);
```

Entry of the bootstrap thread.

Behavior:

- Calls SetN64_StartGameThreadAndIdle with g_gameSession.

Parameters:

- `threadArgument`: Thread argument, passed to the game thread.

### SetN64_RunGameThread

```c
void SetN64_RunGameThread(void);
```

Entry of the game thread.

Behavior:

- Formats the build version text, enables the FPU divide by zero exception and runs the game loop.

### SetN64_BeginSessionFadeIn

```c
void SetN64_BeginSessionFadeIn(struct GameSession *gameSession);
```

Starts a fade in from black.

Behavior:

- Sets phase 1, timer 0 and the normal fade rate.

Parameters:

- `gameSession`: Game session.

### SetN64_UpdateFadeTransition

```c
void SetN64_UpdateFadeTransition(GameSession *session);
```

Steps the session fade by the frame time.

Behavior:

- Phase 2 lowers the timer to 0, then by 1 per call until below -4, and switches to mode 20 fading in. Phase 1 raises it to 1 and ends. The rate is 0.1, or 0.5 when fast, per time unit.

Parameters:

- `session`: Game session.

### SetN64_BeginModeTransition

```c
void SetN64_BeginModeTransition(GameSession *session, s32 targetMode);
```

Enters the transition mode on the way to a target mode.

Behavior:

- Saves the previous mode, switches to mode 20 with a fade in and stores the target. With an actor snapshot active the timer starts at g_snapshotModeTransitionTimer.

Parameters:

- `session`: Game session.
- `targetMode`: Mode to enter after the transition.

### SetN64_SetTransitionTarget

```c
void SetN64_SetTransitionTarget(GameSession *object, int value);
```

Starts a fade out toward a mode.

Behavior:

- Sets phase 2 and the target mode.

Parameters:

- `object`: Game session.
- `value`: Target session mode.

### SetN64_UpdateGameMode

```c
void SetN64_UpdateGameMode(GameSession *session);
```

Runs one scheduler tick of the current session mode.

Behavior:

- Ticks the snapshot countdown, calls the mode update handler and, outside mode 20, consumes one counted frame by running the frame timing. It counts the update.

Parameters:

- `session`: Game session.

### SetN64_CheckTimedSessionTransition

```c
s32 SetN64_CheckTimedSessionTransition(GameSession *session, f32 duration, s32 eight, s32 inputTargetMode);
```

Leaves a timed screen on a button press or a timeout.

Behavior:

- On any pressed button, when a skip target is given, it fades to it and clears the press. Past the duration it fades to the timeout target.

Parameters:

- `session`: Game session.
- `duration`: Timeout in seconds.
- `eight`: Mode entered on timeout.
- `inputTargetMode`: Mode entered on a press, or -1 to ignore buttons.

Returns: 1 when a fade was started, otherwise 0.

### SetN64_ResetPlayerItems

```c
void SetN64_ResetPlayerItems(s32 sessionAddress, s32 selectionKey);
```

Sets up one player and the scene for a cinema or credits track.

Behavior:

- Rebuilds the pools for one player, requests the track, selects the complement of its target id and loads both preview buffers.

Parameters:

- `sessionAddress`: Game session address.
- `selectionKey`: Track request key.

### SetN64_HandleSessionTransitionInput

```c
void SetN64_HandleSessionTransitionInput(GameSession *session, s32 cancelTarget, s32 target);
```

Handles skipping and finishing of a cinema mode.

Behavior:

- START, ignored in modes 11 and 12, fades to the skip target. Otherwise, once the cinema is idle, it enters mode 20 toward the end target.

Parameters:

- `session`: Game session.
- `cancelTarget`: Mode entered when the cinema has ended.
- `target`: Mode entered on START, or -1 for no skip.

### SetN64_DrawSessionWithAttractTimeout

```c
void SetN64_DrawSessionWithAttractTimeout(void *session);
```

Draws a cinema session and ends the attract loop when due.

Behavior:

- With the attract timeout enabled and past its start time, the finish time returns to the intro and a held button opens the main menu, starting the frontend. It then draws the world, status bars and fade.

Parameters:

- `session`: Game session.

### SetN64_AdvanceGameClock

```c
void SetN64_AdvanceGameClock(GameSession *world);
```

Advances the game clock by the frame time.

Behavior:

- Unless paused it adds the frame time to the fifteenths and carries at most once into seconds, minutes and hours.

Parameters:

- `world`: Game session.

### SetN64_DrawSessionWithRoundTimeout

```c
void SetN64_DrawSessionWithRoundTimeout(GameSession *session);
```

Draws a round or menu session and applies its idle timeout.

Behavior:

- While counters.transitionActive is 1 and past the start time, the finish time returns to the intro and a held button opens the main menu, restarting the frontend. It then draws the world, status bars and fade.

Parameters:

- `session`: Game session.

### SetN64_OnOpeningCinemaDrawn

```c
void SetN64_OnOpeningCinemaDrawn(s32 session);
```

Empty hook after the opening cinema draw.

Behavior:

- Does nothing.

Parameters:

- `session`: Unused.

### SetN64_InitializeFrontendScreenState

```c
void SetN64_InitializeFrontendScreenState(GameSession *gameSession);
```

Initializes the frontend start mode.

Behavior:

- Resets the intro selection and pak flags, requests screen mode 0, sets the fade timer and switches to screen 29.

Parameters:

- `gameSession`: Game session.

### SetN64_ExitSessionAndDisablePaks

```c
void SetN64_ExitSessionAndDisablePaks(void *session);
```

Updates the frontend start mode.

Behavior:

- Once g_pakRecheckRequested is set it fades to mode 1 and disables all controller paks.

Parameters:

- `session`: Game session.

### SetN64_DrawRoundTimeoutSession

```c
void SetN64_DrawRoundTimeoutSession(GameSession *session);
```

Draw handler of the frontend start mode.

Behavior:

- Calls SetN64_DrawSessionWithRoundTimeout.

Parameters:

- `session`: Game session.

### SetN64_ResetSceneForIntro

```c
void SetN64_ResetSceneForIntro(void *owner);
```

Initializes the intro mode with an empty scene.

Behavior:

- Fades out the music, clears the round flags, sets three bytes of the menu data ahead of the counters, frees the player pools, loads level 0, gives the menu object one camera and turns off its monochrome flag and the texture effect.

Parameters:

- `owner`: Game session.

### SetN64_AdvanceIntroForMemorySize

```c
void SetN64_AdvanceIntroForMemorySize(GameSession *session);
```

Updates the intro mode.

Behavior:

- Times out after 12 seconds to mode 4, or mode 3 with more than 4 MiB while the expansion intro is enabled. Buttons skip only after the delay, once no exit is pending.

Parameters:

- `session`: Game session.

### SetN64_DrawIntroBackdrop

```c
void SetN64_DrawIntroBackdrop(void);
```

Draws the intro image across the screen.

Behavior:

- Sets the frame colour image and draws image 904 scaled to the viewport when it has a size.

### SetN64_ClearSessionPlayerPools

```c
void SetN64_ClearSessionPlayerPools(void *owner);
```

Initializes the loading backdrop mode by freeing the player pools.

Behavior:

- Resets the session pools to zero players.

Parameters:

- `owner`: Game session.

### SetN64_AdvanceLoadingToSplashImage

```c
void SetN64_AdvanceLoadingToSplashImage(struct GameSession *value);
```

Updates the loading backdrop mode.

Behavior:

- After 4 seconds or a button it fades to mode 4 and disables the expansion intro.

Parameters:

- `value`: Game session.

### SetN64_InitializeIntroText

```c
void SetN64_InitializeIntroText(void);
```

Empty initialize hook of the intro text mode.

Behavior:

- Does nothing.

### SetN64_AdvanceIntroTextToOpeningCinema

```c
void SetN64_AdvanceIntroTextToOpeningCinema(struct GameSession *session);
```

Updates the intro text mode.

Behavior:

- After 14 seconds or a button it fades to mode 5.

Parameters:

- `session`: Game session.

### SetN64_DrawCenteredIntroText

```c
void SetN64_DrawCenteredIntroText(void *state);
```

Draws the intro text lines on a black screen.

Behavior:

- Draws the list, per language in EU builds, centered with a backdrop.

Parameters:

- `state`: Game session.

### SetN64_ResetSplashImageEffects

```c
void SetN64_ResetSplashImageEffects(void);
```

Initializes the splash image mode.

Behavior:

- Clears the splash texture effect state and turns off the texture effect.

### SetN64_AdvanceSplashImageToMainMenu

```c
void SetN64_AdvanceSplashImageToMainMenu(struct GameSession *session);
```

Updates the splash image mode.

Behavior:

- After 12 seconds or a button it fades to the main menu (8).

Parameters:

- `session`: Game session.

### SetN64_DrawSplashImage

```c
void SetN64_DrawSplashImage(void);
```

Draws the splash image across the screen.

Behavior:

- Turns off the fog effect and draws image 905 scaled to the viewport when it has a size.

### SetN64_StartOpeningCinema

```c
void SetN64_StartOpeningCinema(s32 sessionAddress);
```

Initializes the opening cinema mode.

Behavior:

- Resets the transition viewport and sets up the scene for track 90.

Parameters:

- `sessionAddress`: Game session address.

### SetN64_HandleOpeningCinemaInput

```c
void SetN64_HandleOpeningCinemaInput(s32 session);
```

Updates the opening cinema mode.

Behavior:

- Both START and the end of the cinema lead to mode 7.

Parameters:

- `session`: Game session address.

### SetN64_DrawOpeningCinema

```c
void SetN64_DrawOpeningCinema(s32 session);
```

Draws the opening cinema mode.

Behavior:

- Draws with the attract timeout, then calls the empty hook.

Parameters:

- `session`: Game session address.

### SetN64_InitializeUnusedModeAfterOpeningCinema

```c
void SetN64_InitializeUnusedModeAfterOpeningCinema(void);
```

Empty initialize handler of unused session mode 6.

Behavior:

- Does nothing.

### SetN64_UpdateUnusedModeAfterOpeningCinema

```c
void SetN64_UpdateUnusedModeAfterOpeningCinema(void);
```

Empty update handler of unused session mode 6.

Behavior:

- Does nothing.

### SetN64_DrawUnusedModeAfterOpeningCinema

```c
void SetN64_DrawUnusedModeAfterOpeningCinema(void);
```

Empty draw handler of unused session mode 6.

Behavior:

- Does nothing.

### SetN64_StartTitleMusic

```c
void SetN64_StartTitleMusic(void);
```

Initializes the title screen mode.

Behavior:

- Requests music sequence 16.

### SetN64_HandleTitleScreenInput

```c
void SetN64_HandleTitleScreenInput(struct GameSession *session);
```

Updates the title screen mode.

Behavior:

- A button fades to the main menu (8); after 20 seconds it fades to mode 9.

Parameters:

- `session`: Game session.

### SetN64_InitializeMainMenuScene

```c
void SetN64_InitializeMainMenuScene(void *owner);
```

Initializes the main menu mode.

Behavior:

- Frees the player pools, loads level 0, clears the idle timeout flag, switches to screen 24 and requests music 52.

Parameters:

- `owner`: Game session.

### SetN64_UpdateMainMenu

```c
void SetN64_UpdateMainMenu(void);
```

Empty update handler of the main menu mode.

Behavior:

- Does nothing.

### SetN64_DrawMainMenu

```c
void SetN64_DrawMainMenu(GameSession *session);
```

Draws the main menu mode.

Behavior:

- Calls SetN64_DrawSessionWithRoundTimeout.

Parameters:

- `session`: Game session.

### SetN64_StartAttractCinema

```c
void SetN64_StartAttractCinema(s32 sessionAddress);
```

Initializes the attract cinema mode.

Behavior:

- Counts the start, resets the transition viewport, sets the cinema field of view override to 0.5 and sets up track 111.

Parameters:

- `sessionAddress`: Game session address.

### SetN64_HandleAttractCinemaInput

```c
void SetN64_HandleAttractCinemaInput(s32 session);
```

Updates the attract cinema mode.

Behavior:

- START leads to the main menu (8) and the end of the cinema to mode 7.

Parameters:

- `session`: Game session address.

### SetN64_DrawAttractCinema

```c
void SetN64_DrawAttractCinema(void *session);
```

Draws the attract cinema mode.

Behavior:

- Calls SetN64_DrawSessionWithAttractTimeout.

Parameters:

- `session`: Game session.

### SetN64_StartPreRoundCinema

```c
void SetN64_StartPreRoundCinema(s32 sessionAddress);
```

Initializes the pre-round cinema mode.

Behavior:

- Resets the transition viewport and sets up track 111.

Parameters:

- `sessionAddress`: Game session address.

### SetN64_HandlePreRoundCinemaInput

```c
void SetN64_HandlePreRoundCinemaInput(s32 session);
```

Updates the pre-round cinema mode.

Behavior:

- Both START, ignored in mode 11, and the end of the cinema target mode 12.

Parameters:

- `session`: Game session address.

### SetN64_DrawPreRoundCinema

```c
void SetN64_DrawPreRoundCinema(void *session);
```

Draws the pre-round cinema mode.

Behavior:

- Calls SetN64_DrawSessionWithAttractTimeout.

Parameters:

- `session`: Game session.

### SetN64_StartSkippablePreRoundCinema

```c
void SetN64_StartSkippablePreRoundCinema(s32 sessionAddress);
```

Initializes the skippable pre-round cinema mode.

Behavior:

- Resets the transition viewport and sets up track 111.

Parameters:

- `sessionAddress`: Game session address.

### SetN64_HandleSkippablePreRoundCinemaInput

```c
void SetN64_HandleSkippablePreRoundCinemaInput(s32 session);
```

Updates the skippable pre-round cinema mode.

Behavior:

- START leads to the main menu (8) and the end of the cinema to the round (13).

Parameters:

- `session`: Game session address.

### SetN64_DrawSkippablePreRoundCinema

```c
void SetN64_DrawSkippablePreRoundCinema(void *session);
```

Draws the skippable pre-round cinema mode.

Behavior:

- Calls SetN64_DrawSessionWithAttractTimeout.

Parameters:

- `session`: Game session.

### SetN64_StartLevelIntroCinema

```c
void SetN64_StartLevelIntroCinema(int sessionAddress);
```

Initializes the level intro cinema mode.

Behavior:

- Resets the transition viewport and sets up the track keyed by the selector plus 601.

Parameters:

- `sessionAddress`: Game session address.

### SetN64_HandleLevelIntroCinemaInput

```c
void SetN64_HandleLevelIntroCinemaInput(s32 session);
```

Updates the level intro cinema mode.

Behavior:

- Both START, ignored in mode 12, and the end of the cinema target the round (13).

Parameters:

- `session`: Game session address.

### SetN64_DrawLevelIntroCinema

```c
void SetN64_DrawLevelIntroCinema(void *session);
```

Draws the level intro cinema mode.

Behavior:

- Calls SetN64_DrawSessionWithAttractTimeout.

Parameters:

- `session`: Game session.

### SetN64_ResumeSelectedSession

```c
void SetN64_ResumeSelectedSession(GameSession *session);
```

Initializes the resume mode and drops straight into the round.

Behavior:

- Clears the first flag and loop count, commits input, sets up collision, resets three time scales to 1, selects the stored selector and switches to mode 13.

Parameters:

- `session`: Game session.

### SetN64_StartRound

```c
void SetN64_StartRound(GameSession *session);
```

Initializes a new round.

Behavior:

- Takes the selector from an active snapshot, sets the local game counters, rebuilds pools for the arena player count, restores the snapshot actors, sets up collision, resets the time scales and loads the preview and selection.

Parameters:

- `session`: Game session.

### SetN64_UpdateActiveSession

```c
void SetN64_UpdateActiveSession(void);
```

Empty update handler of the round and resume modes.

Behavior:

- Does nothing.

### SetN64_InitializeUnusedModeAfterResume

```c
void SetN64_InitializeUnusedModeAfterResume(void);
```

Empty initialize handler of unused session mode 15.

Behavior:

- Does nothing.

### SetN64_UpdateUnusedModeAfterResume

```c
void SetN64_UpdateUnusedModeAfterResume(void);
```

Empty update handler of unused session mode 15.

Behavior:

- Does nothing.

### SetN64_DrawUnusedModeAfterResume

```c
void SetN64_DrawUnusedModeAfterResume(void);
```

Empty draw handler of unused session mode 15.

Behavior:

- Does nothing.

### SetN64_SelectSpawnAfterCredits

```c
void SetN64_SelectSpawnAfterCredits(GameSession *scene, s32 spawnIndex);
```

Picks a spawn and returns to the resumed round after the credits.

Behavior:

- Falls back to 0 when no placed object has the key, stores the selector and fades to mode 14.

Parameters:

- `scene`: Game session.
- `spawnIndex`: Spawn key.

### SetN64_InitializeCreditsRoll

```c
void SetN64_InitializeCreditsRoll(s32 sessionAddress);
```

Initializes the credits mode reached from the game.

Behavior:

- Resets the scroll to the bottom of the screen and the skip state, clears the return and spawn flags and sets up track 130.

Parameters:

- `sessionAddress`: Game session address.

### SetN64_HandleCreditsRollInput

```c
void SetN64_HandleCreditsRollInput(s32 session);
```

Updates the credits mode.

Behavior:

- With the frontend return flag it behaves as a skippable cinema to mode 1. Otherwise START arms the skip timer once.

Parameters:

- `session`: Game session address.

### SetN64_DrawCreditsRoll

```c
void SetN64_DrawCreditsRoll(s32 session);
```

Draws the credits mode.

Behavior:

- Draws the cinema session and credit lines, then scrolls.

Parameters:

- `session`: Game session address.

### SetN64_InitializeSkippableCreditsRoll

```c
void SetN64_InitializeSkippableCreditsRoll(s32 sessionAddress);
```

Initializes the credits mode that returns to the frontend.

Behavior:

- Clears the local game flag, resets the scroll and skip state, sets up track 130 and sets the frontend return flag.

Parameters:

- `sessionAddress`: Game session address.

### SetN64_HandleSkippableCreditsRollInput

```c
void SetN64_HandleSkippableCreditsRollInput(s32 session);
```

Updates the skippable credits mode.

Behavior:

- With the return flag set, as after initialization, START or the end of the cinema leads to mode 1. Otherwise START arms a 15 unit skip timer.

Parameters:

- `session`: Game session address.

### SetN64_DrawSkippableCreditsRoll

```c
void SetN64_DrawSkippableCreditsRoll(s32 session);
```

Draws the skippable credits mode.

Behavior:

- Draws the cinema session and credit lines, then scrolls.

Parameters:

- `session`: Game session address.

### SetN64_InitializeTransitionMode

```c
void SetN64_InitializeTransitionMode(void);
```

Empty initialize handler of the transition mode.

Behavior:

- Does nothing.

### SetN64_ConfigureVideoAndEnterModeUs

```c
void SetN64_ConfigureVideoAndEnterModeUs(ScreenModeState *state);
```

Updates the transition mode in the US build.

Behavior:

- Applies a requested video mode change. Otherwise, after two counted frames, it makes the requested mode active, ends the cinema, stops audio and rumble and runs the mode initialize handler.

Parameters:

- `state`: View of the game session.

### SetN64_EnterPendingSessionMode

```c
void SetN64_EnterPendingSessionMode(void *gameSession);
```

Updates the transition mode outside the US build.

Behavior:

- After two counted frames and unless blocked, it enters the target mode, ends the cinema, stops audio and rumble and runs the mode initialize handler.

Parameters:

- `gameSession`: Game session.

### SetN64_DrawTransitionMode

```c
void SetN64_DrawTransitionMode(void);
```

Empty draw handler of the transition mode.

Behavior:

- Does nothing.

### SetN64_InitializeUnusedModeAfterCredits

```c
void SetN64_InitializeUnusedModeAfterCredits(void);
```

Empty initialize handler of unused session mode 18.

Behavior:

- Does nothing.

### SetN64_UpdateUnusedModeAfterCredits

```c
void SetN64_UpdateUnusedModeAfterCredits(void);
```

Empty update handler of unused session mode 18.

Behavior:

- Does nothing.

### SetN64_DrawUnusedModeAfterCredits

```c
void SetN64_DrawUnusedModeAfterCredits(void);
```

Empty draw handler of unused session mode 18.

Behavior:

- Does nothing.

### SetN64_InitializeUnusedModeBeforeTransition

```c
void SetN64_InitializeUnusedModeBeforeTransition(void);
```

Empty initialize handler of unused session mode 19.

Behavior:

- Does nothing.

### SetN64_UpdateUnusedModeBeforeTransition

```c
void SetN64_UpdateUnusedModeBeforeTransition(void);
```

Empty update handler of unused session mode 19.

Behavior:

- Does nothing.

### SetN64_DrawUnusedModeBeforeTransition

```c
void SetN64_DrawUnusedModeBeforeTransition(void);
```

Empty draw handler of unused session mode 19.

Behavior:

- Does nothing.

### SetN64_EmptyVideoModeHookUs

```c
void SetN64_EmptyVideoModeHookUs(void);
```

Empty hook with no work to do in this build.

Behavior:

- Does nothing.

### SetN64_EmptyVideoModeHookSecondUs

```c
void SetN64_EmptyVideoModeHookSecondUs(void);
```

Empty hook with no work to do in this build.

Behavior:

- Does nothing.

### Simppool_CheckSequencePromptRequest

```c
s32 Simppool_CheckSequencePromptRequest(struct GameSession *request);
```

Tells whether the paused final sequence should lead to the credits (DE).

Behavior:

- While no team wheel node is live and request 120 is in its window, an unpaused clock opens the prompt once and refreshes the camera. It then reports the playback pause state when a prompt or round flag is set.

Parameters:

- `request`: Game session.

Returns: 1 when playback is paused under those conditions, otherwise 0.

### Simppool_ResetEffectsAndControllers

```c
void Simppool_ResetEffectsAndControllers(void);
```

Stops all rumble and resets player controllers (DE).

Behavior:

- Frees the rumble nodes and resets the controller state of each player.

### CCredits_UpdateScroll

```c
void CCredits_UpdateScroll(void *object);
```

Scrolls the credits by one frame in the EU builds.

Behavior:

- While a skip is pending it counts down the timer, then selects the spawn after credits or fades to mode 1 and marks the credits seen. Otherwise it raises the scroll, steps to the next line of the current language and requests the skip at the end.

Parameters:

- `object`: Game session.

### SetN64_EmptySessionHookEuX

```c
void SetN64_EmptySessionHookEuX(void);
```

Empty hook with no work to do in this build.

Behavior:

- Does nothing.

### SetN64_EmptySessionHookSecondEuX

```c
void SetN64_EmptySessionHookSecondEuX(void);
```

Empty hook with no work to do in this build.

Behavior:

- Does nothing.

### SetN64_EmptyBackdropHookUs

```c
void SetN64_EmptyBackdropHookUs(void);
```

Empty hook with no work to do in this build.

Behavior:

- Does nothing.

### SetN64_BeginFrameDisplayList

```c
void SetN64_BeginFrameDisplayList(void *world);
```

No docblock yet.

### SetN64_SubmitFrameTasks

```c
void SetN64_SubmitFrameTasks(Display *display, Frame *frame);
```

No docblock yet.

### SetN64_ClearDepthRect

```c
void SetN64_ClearDepthRect(void *session, s32 ulx, s32 lrx, s32 uly, s32 lry, s32 interlaced);
```

No docblock yet.

### SetN64_DrawTextLines

```c
void SetN64_DrawTextLines(void *state, s32 drawBackdrop, char **lines, s32 x, s32 y, s32 lineStep, f32 scaleX, f32 scaleY);
```

No docblock yet.

### hasFadeMode

```c
static __inline__ s32 hasFadeMode(u8 *mode);
```

No docblock yet.

### SetN64_BuildAndSubmitSessionFrame

```c
void SetN64_BuildAndSubmitSessionFrame(TimingWorld *world);
```

No docblock yet.

### averageFour

```c
static inline u32 averageFour(void);
```

No docblock yet.

### idlePause

```c
static inline s32 idlePause(TimingWorld *world);
```

No docblock yet.

### SetN64_UpdateFrameTiming

```c
void SetN64_UpdateFrameTiming(TimingWorld *world);
```

No docblock yet.

### SetN64_StartSessionThreads

```c
void SetN64_StartSessionThreads(void);
```

No docblock yet.

### SetN64_StartBootstrapThread

```c
void SetN64_StartBootstrapThread(s32 *session);
```

No docblock yet.

### SetN64_StartGameThreadAndIdle

```c
void SetN64_StartGameThreadAndIdle(s32 *gameSession, s32 threadArgument);
```

No docblock yet.

### SetN64_AdvanceDisplayFrame

```c
void SetN64_AdvanceDisplayFrame(Display *display);
```

No docblock yet.

### SetN64_DrawColorRectangle

```c
void SetN64_DrawColorRectangle(void *session, u8 *color, s32 left, s32 top, s32 right, s32 bottom);
```

No docblock yet.

### SetN64_CommitSessionInputs

```c
void SetN64_CommitSessionInputs(void *session);
```

Thin wrapper around Control_CommitControllerInputs.

### SetN64_SelectSpawnAndStartSession

```c
void SetN64_SelectSpawnAndStartSession(GameSession *gameSession, s32 target);
```

No docblock yet.

### SetN64_ResetSessionPlayerPools

```c
void SetN64_ResetSessionPlayerPools(GameSession *owner, s32 count, s32 forceActive);
```

No docblock yet.

### SetN64_DrawSessionFade

```c
void SetN64_DrawSessionFade(struct GameSession *session);
```

No docblock yet.

### SetN64_CompareByteStrings

```c
int SetN64_CompareByteStrings(u8 *a, u8 *b);
```

No docblock yet.

### SetN64_CopyString

```c
u8 *SetN64_CopyString(u8 *destination, u8 *source);
```

No docblock yet.

### SetN64_IsModeThirteen

```c
int SetN64_IsModeThirteen(void);
```

No docblock yet.

### SetN64_RunBootstrapThread

```c
void SetN64_RunBootstrapThread(s32 threadArgument);
```

No docblock yet.

### SetN64_RunGameThread

```c
void SetN64_RunGameThread(void);
```

No docblock yet.

### SetN64_BeginSessionFadeIn

```c
void SetN64_BeginSessionFadeIn(struct GameSession *gameSession);
```

Reset three large-offset fields and mark the record active.

### SetN64_UpdateFadeTransition

```c
void SetN64_UpdateFadeTransition(GameSession *session);
```

No docblock yet.

### SetN64_BeginModeTransition

```c
void SetN64_BeginModeTransition(GameSession *session, s32 targetMode);
```

No docblock yet.

### SetN64_SetTransitionTarget

```c
void SetN64_SetTransitionTarget(GameSession *object, int value);
```

Set the state byte and linked value in a large object.

### SetN64_UpdateGameMode

```c
void SetN64_UpdateGameMode(GameSession *session);
```

No docblock yet.

### SetN64_CheckTimedSessionTransition

```c
s32 SetN64_CheckTimedSessionTransition(GameSession *session, f32 duration, s32 eight, s32 inputTargetMode);
```

No docblock yet.

### SetN64_ResetPlayerItems

```c
void SetN64_ResetPlayerItems(s32 sessionAddress, s32 selectionKey);
```

No docblock yet.

### SetN64_HandleSessionTransitionInput

```c
void SetN64_HandleSessionTransitionInput(GameSession *session, s32 cancelTarget, s32 target);
```

No docblock yet.

### SetN64_DrawSessionWithAttractTimeout

```c
void SetN64_DrawSessionWithAttractTimeout(void *session);
```

No docblock yet.

### SetN64_AdvanceGameClock

```c
void SetN64_AdvanceGameClock(GameSession *world);
```

No docblock yet.

### SetN64_DrawSessionWithRoundTimeout

```c
void SetN64_DrawSessionWithRoundTimeout(GameSession *session);
```

No docblock yet.

### SetN64_OnOpeningCinemaDrawn

```c
void SetN64_OnOpeningCinemaDrawn(s32 session);
```

Perform no work for callers.

### SetN64_InitializeFrontendScreenState

```c
void SetN64_InitializeFrontendScreenState(GameSession *gameSession);
```

No docblock yet.

### SetN64_ExitSessionAndDisablePaks

```c
void SetN64_ExitSessionAndDisablePaks(void *session);
```

No docblock yet.

### SetN64_DrawRoundTimeoutSession

```c
void SetN64_DrawRoundTimeoutSession(GameSession *session);
```

Thin wrapper around SetN64_DrawSessionWithRoundTimeout.

### SetN64_ResetSceneForIntro

```c
void SetN64_ResetSceneForIntro(void *owner);
```

No docblock yet.

### SetN64_AdvanceIntroForMemorySize

```c
void SetN64_AdvanceIntroForMemorySize(GameSession *session);
```

No docblock yet.

### SetN64_DrawIntroBackdrop

```c
void SetN64_DrawIntroBackdrop(void);
```

No docblock yet.

### SetN64_ClearSessionPlayerPools

```c
void SetN64_ClearSessionPlayerPools(void *owner);
```

No docblock yet.

### SetN64_AdvanceLoadingToSplashImage

```c
void SetN64_AdvanceLoadingToSplashImage(struct GameSession *value);
```

No docblock yet.

### SetN64_InitializeIntroText

```c
void SetN64_InitializeIntroText(void);
```

Preserve the empty hook.

### SetN64_AdvanceIntroTextToOpeningCinema

```c
void SetN64_AdvanceIntroTextToOpeningCinema(struct GameSession *session);
```

No docblock yet.

### SetN64_DrawCenteredIntroText

```c
void SetN64_DrawCenteredIntroText(void *state);
```

No docblock yet.

### SetN64_ResetSplashImageEffects

```c
void SetN64_ResetSplashImageEffects(void);
```

No docblock yet.

### SetN64_AdvanceSplashImageToMainMenu

```c
void SetN64_AdvanceSplashImageToMainMenu(struct GameSession *session);
```

No docblock yet.

### SetN64_DrawSplashImage

```c
void SetN64_DrawSplashImage(void);
```

No docblock yet.

### SetN64_StartOpeningCinema

```c
void SetN64_StartOpeningCinema(s32 sessionAddress);
```

No docblock yet.

### SetN64_HandleOpeningCinemaInput

```c
void SetN64_HandleOpeningCinemaInput(s32 session);
```

No docblock yet.

### SetN64_DrawOpeningCinema

```c
void SetN64_DrawOpeningCinema(s32 session);
```

No docblock yet.

### SetN64_InitializeUnusedModeAfterOpeningCinema

```c
void SetN64_InitializeUnusedModeAfterOpeningCinema(void);
```

Perform no operation.

### SetN64_UpdateUnusedModeAfterOpeningCinema

```c
void SetN64_UpdateUnusedModeAfterOpeningCinema(void);
```

Perform no operation.

### SetN64_DrawUnusedModeAfterOpeningCinema

```c
void SetN64_DrawUnusedModeAfterOpeningCinema(void);
```

Perform no operation.

### SetN64_StartTitleMusic

```c
void SetN64_StartTitleMusic(void);
```

Thin wrapper calling SoundElement_SetMusicPlaybackEnabled with a fixed argument.

### SetN64_HandleTitleScreenInput

```c
void SetN64_HandleTitleScreenInput(struct GameSession *session);
```

No docblock yet.

### SetN64_InitializeMainMenuScene

```c
void SetN64_InitializeMainMenuScene(void *owner);
```

No docblock yet.

### SetN64_UpdateMainMenu

```c
void SetN64_UpdateMainMenu(void);
```

No docblock yet.

### SetN64_DrawMainMenu

```c
void SetN64_DrawMainMenu(GameSession *session);
```

Thin wrapper around SetN64_DrawSessionWithRoundTimeout.

### SetN64_StartAttractCinema

```c
void SetN64_StartAttractCinema(s32 sessionAddress);
```

No docblock yet.

### SetN64_HandleAttractCinemaInput

```c
void SetN64_HandleAttractCinemaInput(s32 session);
```

No docblock yet.

### SetN64_DrawAttractCinema

```c
void SetN64_DrawAttractCinema(void *session);
```

No docblock yet.

### SetN64_StartPreRoundCinema

```c
void SetN64_StartPreRoundCinema(s32 sessionAddress);
```

No docblock yet.

### SetN64_HandlePreRoundCinemaInput

```c
void SetN64_HandlePreRoundCinemaInput(s32 session);
```

No docblock yet.

### SetN64_DrawPreRoundCinema

```c
void SetN64_DrawPreRoundCinema(void *session);
```

No docblock yet.

### SetN64_StartSkippablePreRoundCinema

```c
void SetN64_StartSkippablePreRoundCinema(s32 sessionAddress);
```

No docblock yet.

### SetN64_HandleSkippablePreRoundCinemaInput

```c
void SetN64_HandleSkippablePreRoundCinemaInput(s32 session);
```

No docblock yet.

### SetN64_DrawSkippablePreRoundCinema

```c
void SetN64_DrawSkippablePreRoundCinema(void *session);
```

No docblock yet.

### SetN64_StartLevelIntroCinema

```c
void SetN64_StartLevelIntroCinema(int sessionAddress);
```

No docblock yet.

### SetN64_HandleLevelIntroCinemaInput

```c
void SetN64_HandleLevelIntroCinemaInput(s32 session);
```

No docblock yet.

### SetN64_DrawLevelIntroCinema

```c
void SetN64_DrawLevelIntroCinema(void *session);
```

No docblock yet.

### SetN64_ResumeSelectedSession

```c
void SetN64_ResumeSelectedSession(GameSession *session);
```

No docblock yet.

### SetN64_StartRound

```c
void SetN64_StartRound(GameSession *session);
```

No docblock yet.

### SetN64_UpdateActiveSession

```c
void SetN64_UpdateActiveSession(void);
```

No docblock yet.

### SetN64_InitializeUnusedModeAfterResume

```c
void SetN64_InitializeUnusedModeAfterResume(void);
```

No docblock yet.

### SetN64_UpdateUnusedModeAfterResume

```c
void SetN64_UpdateUnusedModeAfterResume(void);
```

No docblock yet.

### SetN64_DrawUnusedModeAfterResume

```c
void SetN64_DrawUnusedModeAfterResume(void);
```

No docblock yet.

### SetN64_SelectSpawnAfterCredits

```c
void SetN64_SelectSpawnAfterCredits(GameSession *scene, s32 spawnIndex);
```

No docblock yet.

### SetN64_InitializeCreditsRoll

```c
void SetN64_InitializeCreditsRoll(s32 sessionAddress);
```

No docblock yet.

### SetN64_HandleCreditsRollInput

```c
void SetN64_HandleCreditsRollInput(s32 session);
```

No docblock yet.

### SetN64_DrawCreditsRoll

```c
void SetN64_DrawCreditsRoll(s32 session);
```

No docblock yet.

### SetN64_InitializeSkippableCreditsRoll

```c
void SetN64_InitializeSkippableCreditsRoll(s32 sessionAddress);
```

No docblock yet.

### SetN64_HandleSkippableCreditsRollInput

```c
void SetN64_HandleSkippableCreditsRollInput(s32 session);
```

No docblock yet.

### SetN64_DrawSkippableCreditsRoll

```c
void SetN64_DrawSkippableCreditsRoll(s32 session);
```

No docblock yet.

### SetN64_InitializeTransitionMode

```c
void SetN64_InitializeTransitionMode(void);
```

Perform the no-op callback.

### SetN64_ConfigureVideoAndEnterModeUs

```c
void SetN64_ConfigureVideoAndEnterModeUs(ScreenModeState *state);
```

No docblock yet.

### SetN64_EnterPendingSessionMode

```c
void SetN64_EnterPendingSessionMode(void *gameSession);
```

No docblock yet.

### SetN64_DrawTransitionMode

```c
void SetN64_DrawTransitionMode(void);
```

No docblock yet.

### SetN64_InitializeUnusedModeAfterCredits

```c
void SetN64_InitializeUnusedModeAfterCredits(void);
```

No docblock yet.

### SetN64_UpdateUnusedModeAfterCredits

```c
void SetN64_UpdateUnusedModeAfterCredits(void);
```

No docblock yet.

### SetN64_DrawUnusedModeAfterCredits

```c
void SetN64_DrawUnusedModeAfterCredits(void);
```

No docblock yet.

### SetN64_InitializeUnusedModeBeforeTransition

```c
void SetN64_InitializeUnusedModeBeforeTransition(void);
```

No docblock yet.

### SetN64_UpdateUnusedModeBeforeTransition

```c
void SetN64_UpdateUnusedModeBeforeTransition(void);
```

No docblock yet.

### SetN64_DrawUnusedModeBeforeTransition

```c
void SetN64_DrawUnusedModeBeforeTransition(void);
```

No docblock yet.

### SetN64_EmptyVideoModeHookUs

```c
void SetN64_EmptyVideoModeHookUs(void);
```

Perform no operation.

### SetN64_EmptyVideoModeHookSecondUs

```c
void SetN64_EmptyVideoModeHookSecondUs(void);
```

Perform no operation.

### Simppool_CheckSequencePromptRequest

```c
s32 Simppool_CheckSequencePromptRequest(struct GameSession *request);
```

No docblock yet.

### Simppool_ResetEffectsAndControllers

```c
void Simppool_ResetEffectsAndControllers(void);
```

No docblock yet.

### CCredits_UpdateScroll

```c
void CCredits_UpdateScroll(void *object);
```

No docblock yet.

### SetN64_EmptySessionHookEuX

```c
void SetN64_EmptySessionHookEuX(void);
```

Perform no operation.

### SetN64_EmptySessionHookSecondEuX

```c
void SetN64_EmptySessionHookSecondEuX(void);
```

Perform no operation.

### SetN64_EmptyBackdropHookUs

```c
void SetN64_EmptyBackdropHookUs(void);
```

Perform no operation.

---

## Related

- Uses: [display](../../Include/Common/display.md), [gameplay_camera](../../Include/Common/gameplay_camera.md), [menu_model_preview](../../Include/Common/menu_model_preview.md), [pak_profile_load](../../Include/Common/pak_profile_load.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [rendersettings](../../Include/Common/rendersettings.md), [Include/Common/results](../../Include/Common/results.md), [round_session](../../Include/Common/round_session.md), [timing_world](../../Include/Common/timing_world.md), [vector](../../Include/Common/vector.md), [vector4f](../../Include/Common/vector4f.md), [frontend_address_symbols](../../Include/Frontend/frontend_address_symbols.md), [ovlgame_initializeplayerpool](../../Include/Ovlgame/ovlgame_initializeplayerpool.md), [render_buffer_resources](../../Include/Ovlgame/render_buffer_resources.md), [scene_dispatchandrecyclequeuedtriggers](../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [resident_texture_menu_views](../../Include/Render/resident_texture_menu_views.md), [engine_data_source](../../Include/System/engine_data_source.md), [cartridge_dma_and_audio_timing_views](../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [weapon_switch_actions](../../Include/Weapons/weapon_switch_actions.md), [types](../../Include/types.md), [insthdr](Instance/insthdr.md)
- Used By: [Include/Engine/Instance/Statinst/statinst](../../Include/Engine/Instance/Statinst/statinst.md), [Source/Ai/Devices/movingai](../Ai/Devices/movingai.md), [spawnai](../Ai/Devices/spawnai.md), [portal](../Ai/Nav/portal.md), [nav](../Ai/nav.md), [Source/Ai/player](../Ai/player.md), [playerai](../Ai/playerai.md), [camera](../Camera/camera.md), [BitArray](Anim/BitArray.md), [GAState](Anim/GAState.md), [compressed_motion](Anim/compressed_motion.md), [RAXPlayer](Audio/RAXPlayer.md), [audioworld](Audio/audioworld.md), [sequencer](Audio/sequencer.md), [Source/Engine/Cache/cache](Cache/cache.md), [gobjinst](Instance/gobjinst.md), [simpinst](Instance/simpinst.md), [instcol](Unicol/instcol.md), [polycol](Unicol/polycol.md), [vhandler](Virtual/vhandler.md), [actor_state_bits](actor_state_bits.md), [animpool](animpool.md), [events](events.md), [geometry](geometry.md), [lighting](lighting.md), [link](link.md), [particle](particle.md), [Source/Engine/scene](scene.md), [simppool](simppool.md), [tengine](tengine.md), [textload](textload.md), [visdata_decoderegiongrid](visdata_decoderegiongrid.md), [volume](volume.md), [preview](../Frontend/preview.md), [pools](../Menu/Items/pools.md), [Source/Menu/Items/scene](../Menu/Items/scene.md), [Source/Menu/Items/session](../Menu/Items/session.md), [track](../Menu/track.md), [track_angles](../Menu/track_angles.md), [Source/Ovlgame/scene](../Ovlgame/scene.md), [smp_overlay](../Ui/Tsmos/Smp/smp_overlay.md), [ai](../ai.md), [ovlgame](../ovlgame.md), [pickup](../pickup.md)
- Related Blobs: none
