<!-- cakeunbake:generated, do not edit by hand -->

[Prev](animation_frame_and_ribbon_views.md) | [Up](../../Home.md) | [Next](movingai.md)

# material_color_and_fog_views

Source: `Include/Render/material_color_and_fog_views.h`

## Data

### struct Material

```c
struct Material
```

Material flags as render code reads them.

Behavior:

- Lets drawing test the node type byte of a material.

### struct Owner104

```c
struct Owner104
```

Actor whose flag word drawing reads.

Behavior:

- Lets the owner filtered passes test the low half of the actor flag word.

### struct SharedModelTintMaterial

```c
struct SharedModelTintMaterial
```

Tint material of a shared model, laid out as a mesh material.

Behavior:

- Menu and effect drawing override the flags, color and fog of the tint.

### struct QueuedModelInstance

```c
struct QueuedModelInstance
```

Model instance waiting to be drawn.

Behavior:

- The renderer reads the matrix, lights, vertices and segmented flag of a queued instance.

## Functions

None.

---

## Related

- Uses: [model_instance](../Common/model_instance.md), [sharedplayer](../Common/sharedplayer.md), [types](../types.md)
- Used By: [runtime_declarations](../Common/runtime_declarations.md), [Source/Achieve/results](../../Source/Achieve/results.md), [actionai](../../Source/Ai/Devices/actionai.md), [playerai](../../Source/Ai/playerai.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [geometry](../../Source/Engine/geometry.md), [Source/Engine/session](../../Source/Engine/session.md), [Source/Frontend/menu](../../Source/Frontend/menu.md), [Source/Frontend/player](../../Source/Frontend/player.md), [Source/Frontend/results](../../Source/Frontend/results.md), [Source/Menu/Items/player](../../Source/Menu/Items/player.md), [character_unlocks](../../Source/Menu/character_unlocks.md), [items](../../Source/Menu/items.md), [match_reason](../../Source/Ui/Tsmos/Screens/match_reason.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md), [ai](../../Source/ai.md), [Source/frontend](../../Source/frontend.md)
- Related Blobs: none
