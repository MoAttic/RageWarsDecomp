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

No docblock yet.

Behavior:

- Variable length table of 16-bit model ids that a scene switch picks from, with an entry count.

### struct SceneSwitchDescriptor

```c
struct SceneSwitchDescriptor
```

No docblock yet.

Behavior:

- Descriptor of a scene change object that holds its type, flags, model id and kind.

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
