<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_box.md) | [Up](../../Home.md) | [Next](menu_item_views.md)

# menu_createmenufromparameters

Source: `Include/Menu/menu_createmenufromparameters.h`

## Data

### struct Field

```c
struct Field
```

A live menu entry whose text is chosen from a text slot.

Behavior:

- Gives label callbacks the text slot and the selected choice of the entry.

Invariants:

- The layout is that of the head of MenuBuildEntry.

## Functions

None.

---

## Related

- Uses: [session_state](../Common/session_state.md)
- Used By: [volume](../../Source/Engine/volume.md), [Source/Menu/Items/character](../../Source/Menu/Items/character.md), [Source/Menu/Items/game](../../Source/Menu/Items/game.md), [Source/Menu/Items/player](../../Source/Menu/Items/player.md), [playerstate](../../Source/Menu/Misc/playerstate.md), [button](../../Source/Menu/Pak/button.md), [profile](../../Source/Menu/Pak/profile.md), [snapshot](../../Source/Menu/Pak/snapshot.md), [status](../../Source/Menu/Pak/status.md), [encoded](../../Source/Menu/encoded.md), [Source/Menu/pak](../../Source/Menu/pak.md), [paktext](../../Source/Menu/paktext.md), [setup](../../Source/Multi/setup.md)
- Related Blobs: none
