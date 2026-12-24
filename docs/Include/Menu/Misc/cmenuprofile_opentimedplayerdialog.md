<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Items/Batch/batch_symbols.md) | [Up](../../../Home.md) | [Next](../Pak/pak_menu_entries.md)

# cmenuprofile_opentimedplayerdialog

Source: `Include/Menu/Misc/cmenuprofile_opentimedplayerdialog.h`

## Data

### struct Arg1Struct

```c
struct Arg1Struct
```

A live menu as the timed player dialog reads it.

Behavior:

- Tells the timed dialog which player and controller opened it.

### struct Obj1C

```c
struct Obj1C
```

A player record as the player dialog menus read it.

Behavior:

- Gives the player dialog menus the fields they read to open a dialog for a player.

## Functions

None.

---

## Related

- Uses: [aiprofile](../../Common/aiprofile.md), [built_menu](../built_menu.md), [playersettings](../playersettings.md)
- Used By: [playerstate](../../../Source/Menu/Misc/playerstate.md), [initial](../../../Source/Multi/initial.md)
- Related Blobs: none
