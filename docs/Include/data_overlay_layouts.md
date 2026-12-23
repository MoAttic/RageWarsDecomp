<!-- cakeunbake:generated, do not edit by hand -->

Prev | [Up](../Home.md) | [Next](data_overlay_sn_records.md)

# data_overlay_layouts

Source: `Include/data_overlay_layouts.h`

## Data

### struct OverlayScissorRect

```c
struct OverlayScissorRect
```

Scissor rectangle of an overlay screen.

Behavior:

- Overlay code reads the left, top, right and bottom edges of the clip area from this record.

### struct OverlayTrialWidgetGroup

```c
struct OverlayTrialWidgetGroup
```

Resources of one trial widget group.

Behavior:

- The trial menu reads the first, second and optional resource of a widget group from this record.

### struct OverlayTrialStage

```c
struct OverlayTrialStage
```

One stage of a trial and its neighbors.

Behavior:

- The trial menu reads the stage's resource, kind and the four neighboring stages from this record.

## Functions

None.

---

## Related

- Uses: [types](types.md)
- Used By: [Include/Menu/menu](Menu/menu.md), [fx](../Source/fx.md)
- Related Blobs: none
