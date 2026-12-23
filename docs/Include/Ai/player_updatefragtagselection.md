<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_layouts.md) | [Up](../../Home.md) | [Next](player_updateplayercamera_layouts.md)

# player_updatefragtagselection

Source: `Include/Ai/player_updatefragtagselection.h`

## Data

### struct Block

```c
struct Block
```

A world block with its flags and value.

Behavior:

- The frag tag selection reads a block's flags and value through this layout.

### struct PlayerSettingsOwnerView

```c
struct PlayerSettingsOwnerView
```

A player's owner record with its settings pointer.

Behavior:

- The frag tag selection reaches a player's settings through this layout.

### struct CachedPlayerModelView

```c
struct CachedPlayerModelView
```

A cached player model with its position and resource flags.

Behavior:

- The frag tag selection reads a model's position, resource key and render flags through this layout.

## Functions

None.

---

## Related

- Uses: [small_records](../Common/small_records.md), [types](../types.md)
- Used By: [frag_tag_scores](../Common/frag_tag_scores.md)
- Related Blobs: none
