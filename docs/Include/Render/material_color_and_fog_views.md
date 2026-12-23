<!-- cakeunbake:generated, do not edit by hand -->

[Prev](animation_frame_and_ribbon_views.md) | [Up](../../Home.md) | [Next](material_records.md)

# material_color_and_fog_views

Source: `Include/Render/material_color_and_fog_views.h`

## Data

### struct Material

```c
struct Material
```

Material flags.

Behavior:

- Render code reads the material flag byte through this layout.

### struct Owner104

```c
struct Owner104
```

Owner flags.

Behavior:

- Render code reads the owner's flags halfword through this layout.

### struct SharedModelTintMaterial

```c
struct SharedModelTintMaterial
```

Tint material of a shared model.

Behavior:

- Render code reads the flags, color and fog of the tint through this layout.

### struct QueuedModelInstance

```c
struct QueuedModelInstance
```

Model instance waiting to be drawn.

Behavior:

- The renderer reads the matrix, lights, vertices and segmented flag of a queued instance from this record.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [runtime_declarations](../Common/runtime_declarations.md), [Include/Engine/Instance/Statinst/statinst](../Engine/Instance/Statinst/statinst.md), [Source/Achieve/results](../../Source/Achieve/results.md), [actionai](../../Source/Ai/Devices/actionai.md), [playerai](../../Source/Ai/playerai.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [geometry](../../Source/Engine/geometry.md), [Source/Engine/session](../../Source/Engine/session.md), [Source/Frontend/menu](../../Source/Frontend/menu.md), [Source/Frontend/player](../../Source/Frontend/player.md), [Source/Frontend/results](../../Source/Frontend/results.md), [Source/Menu/Items/player](../../Source/Menu/Items/player.md), [character_unlocks](../../Source/Menu/character_unlocks.md), [items](../../Source/Menu/items.md), [match_reason](../../Source/Ui/Tsmos/Screens/match_reason.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md), [ai](../../Source/ai.md), [Source/frontend](../../Source/frontend.md)
- Related Blobs: none
