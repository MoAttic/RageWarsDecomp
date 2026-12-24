<!-- cakeunbake:generated, do not edit by hand -->

[Prev](camera.md) | [Up](../../Home.md) | [Next](sky.md)

# gsky

Source: `Source/Camera/gsky.c`

## Data

None.

## Functions

### Gsky_SetPlayerViewInputs

```c
void Gsky_SetPlayerViewInputs(GameplayCamera *camera, s32 bobSuppression, f32 lensFlareInputOne, f32 lensFlareInputTwo, f32 lensFlareInputThree, f32 lensFlareInputFour, f32 floorSampleX, f32 floorSampleY, f32 floorSampleZ, f32 floorHeightOffset, Shared_Quad floorSampleData, s32 floorPolygon, f32 requestedZoomBlend, f32 requestedZoomFov);
```

Stores the view inputs in the camera, then refreshes its floor polygon and picks its floor surface type from the ground under it.

Behavior:

- The camera takes its bob, lens flare and floor inputs for the frame, which drive its sway and its lens effects.

Parameters:

- `camera`: Gameplay camera whose view inputs are set.
- `bobSuppression`: Nonzero to suppress head bob.
- `lensFlareInputOne`: First lens flare input.
- `lensFlareInputTwo`: Second lens flare input.
- `lensFlareInputThree`: Third lens flare input.
- `lensFlareInputFour`: Fourth lens flare input.
- `floorSampleX`: Floor sample x position.
- `floorSampleY`: Floor sample y position.
- `floorSampleZ`: Floor sample z position.
- `floorHeightOffset`: Height offset above the floor sample.
- `floorSampleData`: Floor sample quaternion data.
- `floorPolygon`: Floor polygon under the camera.
- `requestedZoomBlend`: Zoom blend amount.
- `requestedZoomFov`: Zoom field of view.

### Gsky_CopyObjectPosition

```c
void *Gsky_CopyObjectPosition(void *destination, void *source);
```

Copies the camera's first corner vector into the destination.

Behavior:

- The destination receives the camera's corner position.

Parameters:

- `destination`: Vector that receives the copy.
- `source`: Gameplay camera to read.

Returns: The destination pointer.

### Gsky_SetGameplayMode

```c
void Gsky_SetGameplayMode(void *gameplayCamera, s16 requestedMode);
```

Sets the camera mode, clears its timers and calls the mode's init callback when present.

Behavior:

- The camera switches to the requested mode with fresh timers, and the new mode gets its start routine.

Parameters:

- `gameplayCamera`: Gameplay camera to change.
- `requestedMode`: Mode index to select.

### Gsky_ResetHeadBob

```c
void Gsky_ResetHeadBob(GameplayCamera *camera);
```

Resets the camera's head bob phases, amplitudes and rates to their initial values.

Behavior:

- The view stops swaying and the head bob starts over from its resting values.

Parameters:

- `camera`: Gameplay camera to reset, ignored when null.

### Gsky_HeadBobInitializeNoOp

```c
void Gsky_HeadBobInitializeNoOp(void);
```

Empty head bob initialize hook.

Behavior:

- Does nothing, so the head bob start has no extra step.

### Gsky_HeadBobUpdateNoOp

```c
void Gsky_HeadBobUpdateNoOp(void);
```

Empty head bob update hook.

Behavior:

- Does nothing, so the head bob update has no extra step.

### Gsky_SetDamageEffect

```c
void Gsky_SetDamageEffect(GameplayCamera *racer, signed char effectMode, signed char delay);
```

Stores the damage effect mode and delay on the camera.

Behavior:

- The screen shows the chosen damage effect after the given delay.

Parameters:

- `racer`: Gameplay camera to change, ignored when null.
- `effectMode`: Damage effect mode.
- `delay`: Damage effect delay.

### Gsky_StartFade

```c
void Gsky_StartFade(void *camera, s32 requestedFadeMode, s32 startValue, s32 endValue, s32 stepAmount, s32 redChannel, s32 greenChannel, s32 blueChannel);
```

Starts a screen fade on the camera with the given mode, range, step and color.

Behavior:

- The screen fades from the start value to the end value in steps, tinted by the given color.

Parameters:

- `camera`: Gameplay camera to fade, ignored when null.
- `requestedFadeMode`: Fade mode.
- `startValue`: Fade start value.
- `endValue`: Fade end value.
- `stepAmount`: Fade step, narrowed to a byte.
- `redChannel`: Fade red channel, narrowed to a byte.
- `greenChannel`: Fade green channel, narrowed to a byte.
- `blueChannel`: Fade blue channel, narrowed to a byte.

### Gsky_GetMaskedEffectColor

```c
void Gsky_GetMaskedEffectColor(ThreeChannels *threeChannels, s8 *red, s8 *green, s8 *blue);
```

Returns the effect color channels masked to 0xF8, or black when the monochrome option flag is set.

Behavior:

- The caller gets a screen effect color trimmed to the display's precision, or black when monochrome is on.

Parameters:

- `threeChannels`: Source color channels.
- `red`: Receives the red channel.
- `green`: Receives the green channel.
- `blue`: Receives the blue channel.

### Gsky_ProjectToScreen

```c
void Gsky_ProjectToScreen(s32 view, s32 point, f32 *screenX, f32 *screenY);
```

Projects a world point through the view matrix to screen pixel coordinates.

Behavior:

- The caller learns where a world point lands on the screen in pixels.

Parameters:

- `view`: Address of the view holding the projection.
- `point`: World point to project.
- `screenX`: Receives the screen x pixel.
- `screenY`: Receives the screen y pixel.

### Gsky_FindScreenMessage

```c
void *Gsky_FindScreenMessage(int messageId);
```

Finds the player in the transient player list whose camera matches the id.

Behavior:

- The caller gets the player whose camera shows the message, or nothing when no player matches.

Parameters:

- `messageId`: Camera address to look up.

Returns: The matching player, or null when none matches.

### Camera_InitShakeEmitter

```c
static inline void Camera_InitShakeEmitter(GameplayCamera *obj, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos);
```

Fills an emitter with a position, scale and a shared value for each of its three channels with their rates.

Parameters:

- `obj`: Emitter to fill.
- `a`: First channel rate.
- `b`: Second channel rate.
- `c`: Third channel rate.
- `scale`: Emitter scale.
- `value`: Value stored in all three channels.
- `pos`: Emitter position.

### Gsky_StartScaledShake

```c
void Gsky_StartScaledShake(GameplayCamera *obj, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos);
```

Configures an emitter with its position, scale, value and three rates converted by the shake rate constant.

Behavior:

- A shake emitter starts at a position with three rates and a strength, and the camera shakes as the player nears it.

Parameters:

- `obj`: Emitter to configure, ignored when null.
- `a`: First channel rate.
- `b`: Second channel rate.
- `c`: Third channel rate.
- `scale`: Emitter scale.
- `value`: Value stored in all three channels.
- `pos`: Emitter position.

### Gsky_ContainsVisiblePoint

```c
s32 Gsky_ContainsVisiblePoint(s32 cameraAddress, Triple testPoint);
```

Tests whether a point lies inside the camera's clip planes.

Behavior:

- A nonzero result means the point is inside the camera's view volume.

Parameters:

- `cameraAddress`: Address of the gameplay camera.
- `testPoint`: Point to test.

Returns: Nonzero when the point is visible, otherwise 0.

### Gsky_ResetFadeState

```c
void Gsky_ResetFadeState(void *cameraStorage);
```

Resets every fade parameter of the camera.

Behavior:

- Any running screen fade ends and its settings return to idle.

Parameters:

- `cameraStorage`: Gameplay camera whose fade parameters are cleared.

### Gsky_ViewportUpdateNoOp

```c
void Gsky_ViewportUpdateNoOp(void);
```

Empty hook of the viewport update.

Behavior:

- Does nothing, so the viewport update has no extra step.

### Gsky_StartFadeModeOne

```c
void Gsky_StartFadeModeOne(char *object);
```

Clears the contact value and sets the fade mode flag to 1.

Behavior:

- The screen fade starts in its first mode with no contact value.

Parameters:

- `object`: Collision result record to change.

### Gsky_StartFadeModeTwo

```c
int Gsky_StartFadeModeTwo(void *outputStorage);
```

Clears the contact value and sets the fade mode flag to 2.

Behavior:

- The screen fade starts in its second mode with no contact value.

Parameters:

- `outputStorage`: Collision result record to change.

Returns: Always 2.

### Gsky_LoadProjectionMatrix

```c
void Gsky_LoadProjectionMatrix(u32 cameraAddress);
```

Loads the camera's double buffered HUD projection matrix for the current frame buffer.

Behavior:

- The HUD draws with this camera's projection for the frame being built.

Parameters:

- `cameraAddress`: Address of the gameplay camera.

### Gsky_GetDistanceTo

```c
f32 Gsky_GetDistanceTo(void *gameplayCamera, CVector3 *targetPosition);
```

Computes the distance from the camera position to a target position.

Behavior:

- The caller learns how far the camera is from a target position.

Parameters:

- `gameplayCamera`: Gameplay camera whose position is used.
- `targetPosition`: Position to measure to.

Returns: The distance.

### Gsky_DrawPlayerListNoOp

```c
void Gsky_DrawPlayerListNoOp(void *players);
```

Empty hook that the attract and round timeout draws pass the session players to.

Behavior:

- Does nothing, so the attract and round timeout draws add nothing for the players.

Parameters:

- `players`: Players field of the session, unused.

### Camera_InitShakeNode

```c
static inline void Camera_InitShakeNode(CShake *node, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos);
```

Fills a shake node with a position, radius and a shared mode and value for each of its three axes.

Parameters:

- `node`: Shake node to fill.
- `a`: X axis value.
- `b`: Y axis value.
- `c`: Z axis value.
- `scale`: Shake radius.
- `value`: Mode stored on all three axes.
- `pos`: Shake position.

### Camera_RecycleOldestMessage

```c
static inline CCameraText *Camera_RecycleOldestMessage(void *owner, void *pool);
```

Clears the oldest active message and moves it to the pool's object list.

Parameters:

- `owner`: Screen message owner with the active message list.
- `pool`: Gameplay camera whose object list receives the message.

Returns: The recycled message, or null when none is available.

### Camera_PostMessageLines

```c
static inline CCameraText *Camera_PostMessageLines(void *owner, void *pool, u8 *text, s32 kind, f32 size, s32 target);
```

Splits a text at newlines and posts each non empty line as a message centered 80 pixels above the screen bottom.

Parameters:

- `owner`: Screen message owner that supplies recycled nodes.
- `pool`: Gameplay camera whose object list receives the messages, ignored when null.
- `text`: Message text, replaced by its substitution when matching the source.
- `kind`: Message kind assigned to the new messages.
- `size`: Display time scale in seconds.
- `target`: Target value stored in each message.

Returns: The last message posted, or null when none.

### Gsky_StartEmitter

```c
void Gsky_StartEmitter(char *obj, f32 a, f32 b, f32 c, f32 scale, s32 value, CVector3 pos);
```

Spawns a shake emitter from the free list, reusing the oldest active one when none is free, and configures it.

Behavior:

- A new shake emitter starts, and when all are busy the oldest one is replaced.

Parameters:

- `obj`: Screen message owner with the free and active effect lists.
- `a`: First channel rate.
- `b`: Second channel rate.
- `c`: Third channel rate.
- `scale`: Emitter radius.
- `value`: Value stored on all three axes.
- `pos`: Emitter position.

### Gsky_FindNearestCamera

```c
void *Gsky_FindNearestCamera(MenuMatchGlobals *menuMatchGlobals, CVector3 *zero);
```

Finds the camera nearest to a position, falling back to the fallback camera.

Behavior:

- The caller gets the camera closest to a position, or the fallback camera when none is near.

Parameters:

- `menuMatchGlobals`: Match globals with the camera list and fallback camera.
- `zero`: Position to measure from, limited to 20000 in length.

Returns: The nearest camera, or the fallback camera when none is found or it is forced.

### Gsky_GetMeanViewDistance

```c
f32 Gsky_GetMeanViewDistance(ScreenMessageOwner *viewOwner, void *targetPosition);
```

Computes the mean distance from the owner's views to a target position.

Behavior:

- The caller learns the average distance from all of an owner's views to a position, which is used to fade sounds and effects.

Parameters:

- `viewOwner`: Screen message owner with the view list.
- `targetPosition`: Position to measure to.

Returns: The mean distance, or 0 when there are no views.

### Gsky_PostFlaggedScreenMessage

```c
void *Gsky_PostFlaggedScreenMessage(struct ScreenMessageOwner *owner, struct GameplayCamera *pool, u8 *text);
```

Posts a screen message and marks it to use scaled text.

Behavior:

- A message appears on screen and is drawn with scaled text.

Parameters:

- `owner`: Screen message owner that supplies recycled nodes.
- `pool`: Gameplay camera whose object list receives the message.
- `text`: Message text to post.

Returns: The posted message, or null when none.

### Gsky_PostScaledScreenMessage

```c
CCameraText *Gsky_PostScaledScreenMessage(void *owner, void *pool, u8 *text, f32 size);
```

Posts a kind 2 screen message with the given size.

Behavior:

- A message appears on screen at the requested text size.

Parameters:

- `owner`: Screen message owner that supplies recycled nodes.
- `pool`: Gameplay camera whose object list receives the messages.
- `text`: Message text to post.
- `size`: Display time scale in seconds.

Returns: The last message posted, or null when none.

### Camera_PostTargetedMessageLines

```c
static inline CCameraText *Camera_PostTargetedMessageLines(void *owner, void *pool, u8 *text, s32 kind, f32 size, s32 target);
```

Splits a text at newlines and posts each non empty line as a message for the target, centered 80 pixels above the screen bottom.

Parameters:

- `owner`: Screen message owner that supplies recycled nodes.
- `pool`: Gameplay camera whose object list receives the messages, ignored when null.
- `text`: Message text, replaced by its substitution when matching the source.
- `kind`: Message kind assigned to the new messages.
- `size`: Display time scale in seconds.
- `target`: Target value stored in each message.

Returns: The last message posted, or null when none.

### Gsky_PostTargetedScreenMessage

```c
CCameraText *Gsky_PostTargetedScreenMessage(void *owner, void *pool, u8 *text, s32 target, f32 size);
```

Returns the target's pending messages to the owner, then posts the text as new kind 2 messages for the target.

Behavior:

- A new message replaces the target's earlier ones and appears on the target's screen at the requested size.

Parameters:

- `owner`: Screen message owner that takes back and supplies message nodes.
- `pool`: Gameplay camera whose object list is searched and filled.
- `text`: Message text to post.
- `target`: Target whose old messages are retired.
- `size`: Display time scale in seconds.

Returns: The last message posted, or null when none or no pool.

### Gsky_ActivateMessagePool

```c
void Gsky_ActivateMessagePool(struct ScreenMessageOwner *owner, struct GameplayCamera *pool);
```

Moves every message of the pool to the owner's active list, from the tail so that order is preserved.

Behavior:

- Waiting messages of a pool go on screen in their original order.

Parameters:

- `owner`: Screen message owner whose active list receives the messages.
- `pool`: Gameplay camera whose object list is emptied, ignored when null.

### Gsky_ActivateAllMessagePools

```c
void Gsky_ActivateAllMessagePools(s32 messageOwner);
```

Moves the messages of the owner's embedded pool and of every camera in the camera list to the owner's active list.

Behavior:

- Waiting messages of every camera go on screen together.

Parameters:

- `messageOwner`: Address of the screen message owner.

### Gsky_InitializeMessageEntryPool

```c
void Gsky_InitializeMessageEntryPool(int viewAddress);
```

Initializes the screen message entry pool held in the scene effects of the gameplay camera.

Behavior:

- A camera starts with a full pool of free message entries.

Parameters:

- `viewAddress`: Address of the gameplay camera.

### Gsky_RecycleFirstScreenMessage

```c
void *Gsky_RecycleFirstScreenMessage(void *screenMessageOwner, struct GameplayCamera *screenMessagePool);
```

Clears the first active message of the owner and moves it to the pool's object list.

Behavior:

- The oldest message on screen is cleared and its entry is free for a new message.

Parameters:

- `screenMessageOwner`: Screen message owner with the active message list.
- `screenMessagePool`: Gameplay camera whose object list receives the message.

Returns: The recycled message, or null when none.

### Gsky_ActivateScreenMessage

```c
void Gsky_ActivateScreenMessage(s32 destinationOwner, s32 sourcePool, s32 messageNode);
```

Moves a message node from a camera's object list to the owner's active list.

Behavior:

- One waiting message goes on screen.

Parameters:

- `destinationOwner`: Address of the screen message owner.
- `sourcePool`: Address of the gameplay camera holding the message.
- `messageNode`: Message node to move.

### Gsky_ClearScreenMessage

```c
void Gsky_ClearScreenMessage(void *screenMessage);
```

Clears a message's kind and target so that it is retired.

Behavior:

- The message disappears from the screen.

Parameters:

- `screenMessage`: Message to clear.

### Gsky_InitializeShakeChannel

```c
void Gsky_InitializeShakeChannel(void *channelStorage);
```

Clears the level and the three state words of a shake channel.

Behavior:

- A shake channel starts quiet, with no level and no wave state.

Parameters:

- `channelStorage`: Shake channel to clear.

### Gsky_SetShakeChannel

```c
void Gsky_SetShakeChannel(struct Channel *channel, float inputLevel, int waveMode);
```

Stores the scaled level and the wave mode of a shake channel.

Behavior:

- A shake channel takes its strength and wave kind from the caller.

Parameters:

- `channel`: Shake channel to change.
- `inputLevel`: Level before scaling.
- `waveMode`: Wave mode to store.

### Gsky_SampleShakeWave

```c
f32 Gsky_SampleShakeWave(struct Wave *wave);
```

Evaluates a wave: a scaled sine of its phase for kind 1, a random value within the amplitude for kind 0, otherwise zero.

Behavior:

- The caller gets the wave's value for this frame, smooth for a sine wave, random for a noise wave and zero otherwise.

Parameters:

- `wave`: Wave with the kind, phase and amplitude.

Returns: The sampled value.

### Gsky_InitializeShakeRecord

```c
void Gsky_InitializeShakeRecord(void *channelRecord);
```

Zeroes a shake record's vector and its three channels and resets its value to the default.

Behavior:

- A shake record starts quiet, with no offset and all three channels idle.

Parameters:

- `channelRecord`: Shake record to initialize.

### Gsky_SetShakeRecord

```c
void Gsky_SetShakeRecord(CShake *record, f32 first, f32 second, f32 third, f32 value, s32 mode, CVector3 triple);
```

Configures a shake record with its triple and value, and gives its three channels the same mode and a scaled level.

Behavior:

- A shake record shakes along three axes with one strength and one wave kind.

Parameters:

- `record`: Shake record to configure.
- `first`: Level of the first channel.
- `second`: Level of the second channel.
- `third`: Level of the third channel.
- `value`: Record value.
- `mode`: Wave mode of all three channels.
- `triple`: Record triple.

### Gsky_UpdateShakeRecord

```c
s32 Gsky_UpdateShakeRecord(s32 waveRecord);
```

Updates the three channels of a shake record and reports whether all have finished.

Behavior:

- The shake advances one frame, and a nonzero result means every channel has finished so the shake can be dropped.

Parameters:

- `waveRecord`: Address of the shake record.

Returns: 1 when all three channels are done, otherwise 0.

### Gsky_GetFloorSurfaceShake

```c
void Gsky_GetFloorSurfaceShake(void *gameplayCamera, CVector3 *out);
```

Eases the horizontal and vertical shake amplitudes toward the floor's shake target and draws a random offset within them.

Behavior:

- The view jitters more on rough floors, and the jitter eases in and out as the floor changes.

Parameters:

- `gameplayCamera`: Gameplay camera whose floor polygon and shake state are used.
- `out`: Receives the shake offset, zero when the floor has no record.

### Gsky_FloorSurfaceNoOp

```c
void Gsky_FloorSurfaceNoOp(void);
```

Empty hook of the floor surface update.

Behavior:

- Does nothing, so the floor surface update has no extra step.

### Gsky_DrawViewportEffectNoOp

```c
void Gsky_DrawViewportEffectNoOp(struct GameplayCamera *camera, s32 effect);
```

Empty hook that the monochrome draw branch calls with the camera and its effect argument.

Behavior:

- Does nothing, so the monochrome draw adds no viewport effect.

Parameters:

- `camera`: Gameplay camera, unused.
- `effect`: Effect argument, unused.

### Gsky_UpdateFloorSurface

```c
void Gsky_UpdateFloorSurface(void *gameplayCamera);
```

Refreshes the camera's floor polygon and sets its floor surface type from the ground under it.

Behavior:

- The camera knows what kind of ground it stands over, which sets the view jitter.

Parameters:

- `gameplayCamera`: Gameplay camera whose floor surface is updated.

### Gsky_AllocateMessageBuffer

```c
void Gsky_AllocateMessageBuffer(void *messageBuffer, s32 count);
```

Allocates and clears a message buffer of 3800 bytes per entry.

Behavior:

- Message text gets cleared storage sized for the entry count.

Parameters:

- `messageBuffer`: Buffer record that receives the allocation.
- `count`: Number of entries to allocate.

### Gsky_AllocateScreenMessageStorage

```c
void Gsky_AllocateScreenMessageStorage(void *screenMessageOwner, int count);
```

Allocates and clears the owner's screen message storage of 64 bytes per entry.

Behavior:

- Message records get cleared storage sized for the entry count.

Parameters:

- `screenMessageOwner`: Screen message owner that receives the storage.
- `count`: Number of entries to allocate.

### Gsky_ReleaseScreenMessageRendering

```c
void Gsky_ReleaseScreenMessageRendering(struct ScreenMessageOwner *owner);
```

Sets the owner's state to 1, resets the listener camera and releases its header allocation.

Behavior:

- Message drawing shuts down and its memory is given back.

Parameters:

- `owner`: Screen message owner whose header allocation is released.

### Gsky_ReleaseMessageBuffer

```c
void Gsky_ReleaseMessageBuffer(void *bufferOwner);
```

Releases the owner's message storage allocation and clears its fields.

Behavior:

- The owner's message storage is freed and the owner holds no messages.

Parameters:

- `bufferOwner`: Screen message owner whose storage is released.

### Gsky_StepValueTowardTarget

```c
f32 Gsky_StepValueTowardTarget(s32 stepContext, f32 value, f32 target, f32 step);
```

Steps a value toward its target, snapping on a cut and marking the framing timer when it moves.

Behavior:

- A camera value moves toward its goal one step per call, or jumps there on a camera cut.

Parameters:

- `stepContext`: Step context, unused.
- `value`: Current value.
- `target`: Target value.
- `step`: Maximum change per call.

Returns: The new value.

### Camera_RecycleOldestScreenMessage

```c
static inline CCameraText *Camera_RecycleOldestScreenMessage(void *owner, void *pool);
```

Clears the oldest active message and moves it to the pool's object list.

Parameters:

- `owner`: Screen message owner with the active message list.
- `pool`: Gameplay camera whose object list receives the message.

Returns: The recycled message, or null when none is available.

### Sky_PostScreenMessage

```c
CCameraText *Sky_PostScreenMessage(void *owner, void *pool, u8 *text, s32 kind, f32 size, s32 target);
```

Splits a text at newlines and posts each non empty line as a message with the given kind, target and size.

Behavior:

- Each non empty line of the text becomes its own on screen message of the same kind, target and size.

Parameters:

- `owner`: Screen message owner that supplies recycled nodes.
- `pool`: Gameplay camera whose object list receives the messages, ignored when null.
- `text`: Message text, replaced by its substitution when matching the source.
- `kind`: Message kind assigned to the new messages.
- `size`: Display time scale in seconds.
- `target`: Target value stored in each message.

Returns: The last message posted, or null when none.

### Sky_InitializeLensFlareState

```c
void Sky_InitializeLensFlareState(LensFlareEffectState *effectState);
```

Clears the lens flare state and sets its scalar, vector and resource defaults.

Behavior:

- A lens flare starts hidden with default size, position and sprite resources.

Parameters:

- `effectState`: Lens flare state to initialize.

### Sky_DrawLensFlare

```c
void Sky_DrawLensFlare(GameplayCamera *actor, f32 x, f32 y, f32 intensity, s32 special, s32 flareFlags);
```

Draws a chain of up to seven flare sprites from a screen position toward the screen center, fading with the distance from the edge.

Behavior:

- A line of up to seven flare sprites stretches from a light toward the screen center, and it fades as the light nears the edge.

Parameters:

- `actor`: Clip view that supplies the hidden flag.
- `x`: Screen x of the light source.
- `y`: Screen y of the light source.
- `intensity`: Flare intensity from 0 to 1.
- `special`: Nonzero for the bright edge fading flare.
- `flareFlags`: Flare flags, unused.

### ProjectToScreen

```c
static inline void ProjectToScreen(GameplayCamera *view, CVector3 *point, f32 *screenX, f32 *screenY);
```

Projects a world point through the view projection to screen pixel coordinates.

Parameters:

- `view`: Clip view holding the view projection.
- `point`: World point to project.
- `screenX`: Receives the screen x pixel.
- `screenY`: Receives the screen y pixel.

### Gsky_DrawObjectFlares

```c
void Gsky_DrawObjectFlares(GameplayCamera *view);
```

Draws the lens flares of every lit flare source the view can see.

Behavior:

- Every lit light in sight gets its lens flare on the view.

Parameters:

- `view`: Clip view whose index selects the visibility mask.

---

## Related

- Uses: [fade_and_color_blend_views](../../Include/Camera/fade_and_color_blend_views.md), [output](../../Include/Common/output.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [sky_postscreenmessage](../../Include/Sched/sky_postscreenmessage.md), [channel](../Engine/Audio/channel.md), [gregion](../Engine/gregion.md)
- Used By: none
- Related Blobs: none
