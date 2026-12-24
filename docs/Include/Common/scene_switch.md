<!-- cakeunbake:generated, do not edit by hand -->

[Prev](runtime_declarations.md) | [Up](../../Home.md) | [Next](selectionscreenstate.md)

# scene_switch

Source: `Include/Common/scene_switch.h`

## Data

### struct Bounds2D37

```c
struct Bounds2D37
```

No docblock yet.

Behavior:

- Axis aligned 2D rectangle that stores minimum and maximum X and Z bounds.

### struct SceneModelIdTable

```c
struct SceneModelIdTable
```

Table of 16-bit model ids of a level.

Behavior:

- A scene switch picks a model from it by index.

### struct SceneSwitchDescriptor

```c
struct SceneSwitchDescriptor
```

Descriptor of a scene change object.

Behavior:

- Scene_FindTrackedActors reads it to enable or disable the switch objects of a stage.

### struct SceneStreamPair

```c
struct SceneStreamPair
```

No docblock yet.

Behavior:

- Pair of float values that holds a first and a second streamed scene coordinate, such as the camera volume maximum Y and Z.

## Functions

None.

---

## Related

- Uses: [model_instance](model_instance.md), [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [world](world.md), [scene_updateanddrawworld](../Scene/scene_updateanddrawworld.md), [Source/Engine/scene](../../Source/Engine/scene.md)
- Related Blobs: none
