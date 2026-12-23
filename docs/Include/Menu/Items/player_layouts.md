<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game_and_player_options.md) | [Up](../../../Home.md) | [Next](Batch/batch_symbols.md)

# player_layouts

Source: `Include/Menu/Items/player_layouts.h`

## Data

### struct PartnerStatusDescriptor

```c
struct PartnerStatusDescriptor
```

Partial view of a descriptor whose text list sits at offset 0x10.

Behavior:

- Gives the partner status item the strings it shows.

### struct PartnerStatusItem

```c
struct PartnerStatusItem
```

Partial view of a partner status item whose descriptor sits at offset 0x18.

Behavior:

- Lets the partner status menu reach the descriptor of an item.

### struct PartnerStatusMenuContext

```c
struct PartnerStatusMenuContext
```

Partial view of the partner status menu whose player pointer sits at offset 0x1C.

Behavior:

- Gives the partner status handlers the player whose partner is shown.

## Functions

None.

---

## Related

- Uses: [types](../../types.md)
- Used By: [Source/Menu/Items/player](../../../Source/Menu/Items/player.md)
- Related Blobs: none
