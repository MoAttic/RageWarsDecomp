<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_action_and_pose_views.md) | [Up](../../Home.md) | [Next](player_join_requests.md)

# player_item_inventory

Source: `Include/Common/player_item_inventory.h`

## Data

### struct PlayerItemInventoryView

```c
struct PlayerItemInventoryView
```

No docblock yet.

Behavior:

- Overlays a player record to expose the item availability flags and the two item counters stored at offset 0x644.

### struct Flagged

```c
struct Flagged
```

No docblock yet.

Behavior:

- Overlays an object record to expose the 32 bit flag word at offset 0x58.

### struct ItemDef

```c
struct ItemDef
```

No docblock yet.

Behavior:

- Overlays an item definition to expose its type and index halfwords at offset 0x20.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [player_menu_records](../Frontend/player_menu_records.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [initial](../../Source/Multi/initial.md)
- Related Blobs: none
