<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gobjinst_layouts.md) | [Up](../../../Home.md) | [Next](../Unicol/instcol_layouts.md)

# insthdr_layouts

Source: `Include/Engine/Instance/insthdr_layouts.h`

## Data

### struct MeasureResource

```c
struct MeasureResource
```

Model resource read for the reach of a kind 2 actor.

Behavior:

- Consumers MUST expand packedValue as the high half of a float.

### struct MeasureModel

```c
struct MeasureModel
```

Model record of a kind 2 actor.

Behavior:

- The resource pointer MUST be loaded before the reach is read.

### struct MeasureObject

```c
struct MeasureObject
```

Actor whose reach is measured.

Behavior:

- The definition MUST NOT be null.

## Functions

None.

---

## Related

- Uses: [level_actor](../../Common/level_actor.md), [types](../../types.md)
- Used By: [insthdr](../../../Source/Engine/Instance/insthdr.md)
- Related Blobs: none
