<!-- cakeunbake:generated, do not edit by hand -->

[Prev](playerai_updatedelayeddamage__player.md) | [Up](../../Home.md) | [Next](weapon_fire_state_table_row.md)

# shared_pickupgoalnode

Source: `Include/Ai/shared_pickupgoalnode.h`

## Data

### struct Shared_PickupGoalNode

```c
struct Shared_PickupGoalNode
```

A pickup goal node of the navigation graph.

Behavior:

- Computer players treat the node as a place to run to for a pickup, within its radius.

## Functions

None.

---

## Related

- Uses: [navigation_graph](../Common/navigation_graph.md), [runtime_declarations](../Common/runtime_declarations.md), [types](../types.md)
- Used By: [attacktarget](../../Source/Ai/Nav/attacktarget.md), [Source/Ai/Nav/patrol](../../Source/Ai/Nav/patrol.md), [nav](../../Source/Ai/nav.md), [player_updateplayercamera](../../Source/Ai/player_updateplayercamera.md)
- Related Blobs: none
