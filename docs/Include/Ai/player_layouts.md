<!-- cakeunbake:generated, do not edit by hand -->

[Prev](nav_behavior_callback_rows.md) | [Up](../../Home.md) | [Next](player_updatefragtagselection.md)

# player_layouts

Source: `Include/Ai/player_layouts.h`

## Data

### struct RegionColor

```c
struct RegionColor
```

A color of a level region.

Behavior:

- Each channel runs from 0 to 255.

### struct RegionSet

```c
struct RegionSet
```

The attributes of a level region, as the level data stores them.

Behavior:

- A jump pad travel moves the player toward jumpPadEnd along an arc of jumpPadHeight over jumpPadTime.

## Functions

None.

---

## Related

- Uses: [vector](../Common/vector.md), [types](../types.md)
- Used By: [Source/Ai/player](../../Source/Ai/player.md), [player_updateplayercamera](../../Source/Ai/player_updateplayercamera.md), [gsky](../../Source/Camera/gsky.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [insthdr](../../Source/Engine/Instance/insthdr.md), [collide](../../Source/Engine/Unicol/collide.md), [polycol](../../Source/Engine/Unicol/polycol.md), [gregion](../../Source/Engine/gregion.md), [ai](../../Source/ai.md)
- Related Blobs: none
