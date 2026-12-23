<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Items/Batch/batch_symbols.md) | [Up](../../../Home.md) | [Next](../Pak/pak_menu_entries.md)

# cmenuprofile_opentimedplayerdialog

Source: `Include/Menu/Misc/cmenuprofile_opentimedplayerdialog.h`

## Data

### struct ControllerPortOwnerView

```c
struct ControllerPortOwnerView
```

Partial view of a menu owner whose controller pointer sits at offset 0x20.

Behavior:

- Lets the profile menu reach the controller port of the owner when it enables the controller pak.

### struct Arg1Struct

```c
struct Arg1Struct
```

Partial view of the menu context of the timed player dialog, with its player at offset 0x1C and controller at 0x20.

Behavior:

- Tells the timed dialog which player and controller opened it.

## Functions

None.

---

## Related

- Uses: [playersettings](../playersettings.md)
- Used By: [playerstate](../../../Source/Menu/Misc/playerstate.md), [initial](../../../Source/Multi/initial.md)
- Related Blobs: none
