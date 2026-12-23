<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game_session.md) | [Up](../../Home.md) | [Next](gameplay_movement.md)

# gameplay_camera

Source: `Include/Common/gameplay_camera.h`

## Data

### struct UnitVp

```c
struct UnitVp
```

No docblock yet.

Behavior:

- Viewport descriptor holding four signed 16 bit scale values and four translation values for the display list viewport command.

### struct UnitVtx

```c
struct UnitVtx
```

No docblock yet.

Behavior:

- Packed vertex with 16 bit position, flag, texture coordinates and an RGBA color, laid out for the display list vertex command.

### struct SkyLayerRuntimeView

```c
struct SkyLayerRuntimeView
```

No docblock yet.

Behavior:

- Runtime state of one sky layer, holding its descriptor, texture scroll offsets, two vertex rows, throttle, phase, depth, scale and opacity.

### struct Scene

```c
struct Scene
```

No docblock yet.

Behavior:

- Embedded camera effect pool of four sky layer entries with free and active intrusive lists and an effect mask.

### struct RaceHeader

```c
struct RaceHeader
```

No docblock yet.

Behavior:

- Header of a per player camera group, holding the camera allocation, camera array, active and view lists, last mode and layout timer.

### struct CameraRuntimeMode

```c
struct CameraRuntimeMode
```

No docblock yet.

Behavior:

- Holds the current camera mode word that the camera update and callback dispatch read.

### struct Lights

```c
struct Lights
```

No docblock yet.

Behavior:

- Pair of directional lights, each with a color, a copy of that color and a direction vector in signed bytes.

### struct SharedCameraOwnerView

```c
struct SharedCameraOwnerView
```

No docblock yet.

Behavior:

- Partial view of a camera owning actor, exposing its camera handle, movement flags, bob speed and next actor link.

### struct GameplayCamera

```c
struct GameplayCamera
```

No docblock yet.

Behavior:

- Complete camera record for one split screen view, holding projection and view matrices, clip planes, bob, shake, fade, floor sampling, lights and effect pool state.

### struct SharedCameraRenderView

```c
struct SharedCameraRenderView
```

No docblock yet.

Behavior:

- Render view that embeds a gameplay camera after the render mode words and ends with the camera runtime mode.

### struct CameraFloorSurfaceView

```c
struct CameraFloorSurfaceView
```

No docblock yet.

Behavior:

- Partial view of a floor polygon that exposes the surface type the camera samples.

### struct Shared_CameraModeCallback

```c
struct Shared_CameraModeCallback
```

No docblock yet.

Behavior:

- Table entry holding the function pointer that the camera calls for a given camera mode.

### struct MessageBuffer

```c
struct MessageBuffer
```

No docblock yet.

Behavior:

- Allocation handle with first index and count describing the message storage that follows an owner's primary camera.

### struct ScreenMessageOwner

```c
struct ScreenMessageOwner
```

No docblock yet.

Behavior:

- Per player screen message owner combining a camera group header, the primary camera, message storage and eight shake effects with free and active lists.

## Functions

None.

---

## Related

- Uses: [camera_shake](camera_shake.md), [session_state](session_state.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [frag_tag_scores](frag_tag_scores.md), [menu_match_globals](menu_match_globals.md), [runtime_declarations](runtime_declarations.md), [sky_layers](sky_layers.md), [timing_world](timing_world.md), [weapon_marker_and_profile_views](weapon_marker_and_profile_views.md), [Include/Engine/Instance/Statinst/statinst](../Engine/Instance/Statinst/statinst.md), [scene_resource_preview_and_collision_views](../Menu/scene_resource_preview_and_collision_views.md), [sky_postscreenmessage](../Sched/sky_postscreenmessage.md), [cteamselect](../../Source/Ai/cteamselect.md), [player_updateplayercamera](../../Source/Ai/player_updateplayercamera.md), [channel](../../Source/Engine/Audio/channel.md), [defs](../../Source/Engine/defs.md), [particle](../../Source/Engine/particle.md), [Source/Engine/session](../../Source/Engine/session.md), [prompt](../../Source/Menu/Pak/prompt.md)
- Related Blobs: none
