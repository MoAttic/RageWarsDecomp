<!-- cakeunbake:generated, do not edit by hand -->

[Prev](stagepreset.md) | [Up](../../Home.md) | [Next](stream.md)

# statepair

Source: `Include/Common/statepair.h`

## Data

### struct LinkedCommandEntry

```c
struct LinkedCommandEntry
```

No docblock yet.

Behavior:

- Command list entry with a next link, a kind code and a command byte, as established by command list consumers.

### struct CommandListMenu

```c
struct CommandListMenu
```

No docblock yet.

Behavior:

- Command list menu with a pointer to its first linked command entry and a state word at offset 0x54.

## Functions

None.

---

## Related

- Uses: [selectionscreenstate](selectionscreenstate.md), [types](../types.md)
- Used By: [resident](../../Source/Frontend/resident.md), [optiontransition](../../Source/Menu/optiontransition.md), [N64_Eng](../../Source/Ui/Quag/N64_Eng.md), [match_reason](../../Source/Ui/Tsmos/Screens/match_reason.md), [smp_list](../../Source/Ui/Tsmos/Smp/smp_list.md), [TSMOS](../../Source/Ui/Tsmos/TSMOS.md), [tsmos_settimerstate](../../Source/Ui/Tsmos/tsmos_settimerstate.md), [Source/menu](../../Source/menu.md)
- Related Blobs: none
