<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Ai/Nav/wheel.md) | [Up](../../Home.md) | [Next](gsky.md)

# camera

Source: `Source/Camera/camera.c`

## Data

None.

## Functions

### Camera_SampleShakeAxis

```c
static inline f32 Camera_SampleShakeAxis(CShakeAxis *wave, f32 *angleScale);
```

Samples one shake axis: a random value within the amplitude for mode 0, a sine of the scaled angle for mode 1, otherwise zero.

Parameters:

- `wave`: Shake axis with the mode, angle and amplitude.
- `angleScale`: Scale applied to the axis angle in mode 1.

Returns: The sampled offset along the axis.

### Camera_AccumulateDistanceScaledShake

```c
void Camera_AccumulateDistanceScaledShake(CShake *shake, CVector3 position, CVector3 *out);
```

Adds the shake's three axis samples, scaled by a cosine falloff with distance, to the output when the position is inside the shake radius.

Behavior:

- Shakes shake the view less the farther the camera is from them.

Parameters:

- `shake`: Shake with the center, radius and axis waves.
- `position`: Position whose distance to the shake is measured.
- `out`: Vector that accumulates the scaled offsets.

### Camera_AdvanceOverlayFade

```c
void Camera_AdvanceOverlayFade(Overlay *overlay);
```

Advances an overlay's fade through fade in, hold and fade out and advances its timer by the frame time.

Behavior:

- A screen overlay fades in, holds and fades out over time.

Parameters:

- `overlay`: Overlay with the state, timer and fade lengths.

### Camera_FindPlayerOwningView

```c
static inline SharedPlayer *Camera_FindPlayerOwningView(View *entity);
```

Finds the player in the transient player list whose entity is the given view.

Parameters:

- `entity`: View to look up.

Returns: The owning player, or null when none owns the view.

### Camera_DrawViewportOverlays

```c
void Camera_DrawViewportOverlays(View *entity);
```

Draws the owner's outline rectangle in the view color when its outline flag is set, updates the view projection and draws the sequence overlay.

Behavior:

- A view shows its colored outline, its projection stays current and its sequence overlays appear on top.

Parameters:

- `entity`: View whose viewport and color are used.

### Camera_AnimateViewColorsAndLight

```c
void Camera_AnimateViewColorsAndLight(View *actor);
```

Animates the shared player model light colors and direction from the frame count and sets both tint colors of the view.

Behavior:

- Player models are lit by a light whose color and direction drift with time, and the view tints follow.

Parameters:

- `actor`: View whose color and secondary color are set.

### Camera_BlendEnvironmentColors

```c
void Camera_BlendEnvironmentColors(View *self);
```

Blends the view color, fog scalar and previous values toward the environment record of its key, easing by a smoothstep.

Behavior:

- View color and fog change smoothly toward the environment of the area the camera is in.

Parameters:

- `self`: View whose color, secondary color and blend state are updated.

### Camera_BuildShakenViewTransform

```c
void Camera_BuildShakenViewTransform(void *cameraTransform);
```

Builds the view orientation and transform from the camera angles, adding floor surface shake and distance scaled shake effects.

Behavior:

- The view looks where the camera angles point and jitters with rough floors and nearby shakes.

Parameters:

- `cameraTransform`: Gameplay camera whose orientation and view matrices are written.

### Camera_UpdateFrustumBounds

```c
void Camera_UpdateFrustumBounds(GameplayCamera *camera);
```

Rebuilds an active camera's view volume corners, clip planes and bounds from its field of view or orthographic extents.

Behavior:

- An active camera knows the box of space it can see, from its field of view or its flat extents, so hidden objects can be skipped.

Parameters:

- `camera`: Gameplay camera whose corners, clip planes and bounds are rebuilt.

### Camera_UpdateViewProjectionAndEffects

```c
void Camera_UpdateViewProjectionAndEffects(GameplayCamera *camera);
```

Updates the camera's view and projection matrices, applies the mode callback, head bob, zoom and light setup, and updates the frustum and sky effects.

Behavior:

- Each frame the camera's view and projection follow its mode, head bob, zoom and lights.

Parameters:

- `camera`: Gameplay camera whose matrices and effects are updated.

### Camera_UnpackColor

```c
static inline void Camera_UnpackColor(u32 color, u8 *red, u8 *green, u8 *blue);
```

Splits a 0x00BBGGRR fade color into its three channels.

Parameters:

- `color`: Packed fade color.
- `red`: Receives the red channel.
- `green`: Receives the green channel.
- `blue`: Receives the blue channel.

### Camera_SetupViewportAndFog

```c
void Camera_SetupViewportAndFog(GameplayCamera *view);
```

Sets the projection, viewport and look at, then draws the view's clear rectangle and fog.

Behavior:

- The view gets its screen rectangle, a cleared background and its fog before anything is drawn.

Parameters:

- `view`: Gameplay camera whose viewport rectangle, projection and fog are used.

### Camera_DrawWorldViewLayers

```c
void Camera_DrawWorldViewLayers(char *view, char *world);
```

Draws one view of the world in order: instances, players, opaque actors, particles, effects and transparent passes, plus an optional depth clear.

Behavior:

- One view of the world is drawn back to front, with solid things before particles and transparent things.

Parameters:

- `view`: Gameplay camera view being drawn.
- `world`: World whose instances, actors and particles are drawn.

### Camera_ApproachValue

```c
static inline f32 Camera_ApproachValue(f32 value, f32 target, f32 step);
```

Moves a value toward its target by a step, snapping to the target on a cut and restarting the framing transition timer when it moves.

Parameters:

- `value`: Current value.
- `target`: Target value.
- `step`: Maximum change per call.

Returns: The new value.

### Camera_EaseViewportRectangle

```c
void Camera_EaseViewportRectangle(GameplayCamera *camera, f32 a, f32 b, f32 c, f32 d);
```

Eases the camera's view width, height, left and top toward the targets by 16 each.

Behavior:

- A view's screen rectangle slides toward its target size and position in small steps.

Parameters:

- `camera`: Gameplay camera whose view rectangle is eased.
- `a`: Target view width.
- `b`: Target view height.
- `c`: Target view left.
- `d`: Target view top.

### Camera_UpdateViewportLayoutAndBounds

```c
void Camera_UpdateViewportLayoutAndBounds(ScreenMessageOwner *state);
```

Updates the split screen rectangles, advances the transient shake effects, updates every view and merges the visible clip and volume bounds.

Behavior:

- Split screen views take their places on the screen, and every view updates and shares what it can see.

Parameters:

- `state`: Screen message owner holding the views, effects and primary camera.

### Camera_DrawActiveViews

```c
void Camera_DrawActiveViews(ScreenMessageOwner *race, s32 world);
```

Per frame draw of all views: runs the framing flash clear, then draws each view with its fog, layers, overlays, messages and border, and the owner's own view.

Behavior:

- Every frame all active views are drawn in turn, each with its fog, world layers, overlays and messages.

Parameters:

- `race`: Screen message owner holding the view list and its own view.
- `world`: World address drawn in every view.

### Camera_DrawViewportBorder

```c
void Camera_DrawViewportBorder(GameplayCamera *racer);
```

Draws a two pixel black border around the view's viewport rectangle.

Behavior:

- A thin black frame separates this view from its neighbors on the screen.

Parameters:

- `racer`: Gameplay camera whose viewport rectangle is outlined.

### Camera_RecycleOldestMessage

```c
static inline CCameraText *Camera_RecycleOldestMessage(struct ScreenMessageOwner *owner, struct GameplayCamera *pool);
```

Takes the oldest message node from the owner's active list and moves it to the pool's object list.

Parameters:

- `owner`: Screen message owner with the active message list.
- `pool`: Camera whose object list receives the node.

Returns: The recycled node, or null when none is free.

### Camera_PostMessageLines

```c
static inline CCameraText *Camera_PostMessageLines(struct ScreenMessageOwner *owner, struct GameplayCamera *pool, u8 *text, s32 kind, f32 size, s32 target);
```

Splits a text at newlines and posts each non empty line as an on screen message, centered 80 pixels above the screen bottom.

Parameters:

- `owner`: Screen message owner that supplies recycled nodes.
- `pool`: Camera whose object list receives the messages.
- `text`: Message text, replaced by its substitution when matching the source.
- `kind`: Message kind assigned to the new messages.
- `size`: Display time scale in seconds.
- `target`: Target value stored in each message.

Returns: The last message node posted, or null when none.

### Camera_PostScreenMessage

```c
CCameraText *Camera_PostScreenMessage(struct ScreenMessageOwner *owner, struct GameplayCamera *pool, u8 *text);
```

Posts a text as on screen messages, flagging the pool's current messages to leave during an active sequence.

Behavior:

- New messages appear on screen, and earlier messages of the view are marked so they scroll away.

Parameters:

- `owner`: Screen message owner that supplies recycled nodes.
- `pool`: Camera whose object list receives the messages.
- `text`: Message text to post.

Returns: The last message node posted, or null when none or no pool.

### Camera_UpdateScreenMessages

```c
void Camera_UpdateScreenMessages(struct ScreenMessageOwner *owner, struct GameplayCamera *pool);
```

Draws the pool's messages in a column and steps their fade state, returning finished ones to the owner.

Behavior:

- Messages stack in a column and fade out, and finished ones are given back for reuse.

Parameters:

- `owner`: Screen message owner that takes back finished messages.
- `pool`: Camera whose message objects are drawn and advanced.

### Camera_DrawAndAdvanceMessages

```c
void Camera_DrawAndAdvanceMessages(ScreenMessageOwner *race, GameplayCamera *racer);
```

Draws and advances the screen messages of one view with scale by view size, retiring finished ones.

Behavior:

- A view shows its messages sized to the view, and finished messages are retired.

Parameters:

- `race`: Screen message owner that takes back finished messages.
- `racer`: Gameplay camera whose messages and view size are used.

---

## Related

- Uses: [playerai_findtransientplayer](../../Include/Ai/Player/playerai_findtransientplayer.md), [camera_layouts](../../Include/Camera/camera_layouts.md), [obj](../../Include/Common/obj.md), [player_sequence_state](../../Include/Common/player_sequence_state.md), [trigger_and_float_value_operations](../../Include/Common/trigger_and_float_value_operations.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [rangenode](../../Include/Render/rangenode.md), [engine_data_source](../../Include/System/engine_data_source.md), [types](../../Include/types.md), [defs](../Engine/defs.md), [gregion](../Engine/gregion.md), [Source/Engine/session](../Engine/session.md)
- Used By: none
- Related Blobs: none
