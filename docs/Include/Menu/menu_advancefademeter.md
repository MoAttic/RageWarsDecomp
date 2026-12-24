<!-- cakeunbake:generated, do not edit by hand -->

[Prev](levelselect_types.md) | [Up](../../Home.md) | [Next](menu_box.md)

# menu_advancefademeter

Source: `Include/Menu/menu_advancefademeter.h`

## Data

### struct ObjMenuUpdatePakActionMenu

```c
struct ObjMenuUpdatePakActionMenu
```

A screen element followed by the pointer to its transition cell.

Behavior:

- The fade meter MUST reach the transition cell through this widget.

### struct ChoiceMenuState

```c
struct ChoiceMenuState
```

The state of a choice menu with its slider, label flicker, transition cell and timer, and the next screen.

Behavior:

- Tracks a choice menu while its labels flicker and it fades toward the next screen.

## Functions

None.

---

## Related

- Uses: [menu_screen_elements](../Common/menu_screen_elements.md), [numberpadscreen](../Common/numberpadscreen.md), [struct_fade_meter_record](../Common/struct_fade_meter_record.md)
- Used By: [Source/Frontend/game](../../Source/Frontend/game.md), [menu_choice](../../Source/Frontend/menu_choice.md), [playercount](../../Source/Frontend/playercount.md), [choice](../../Source/Menu/choice.md), [extraoptions](../../Source/Menu/extraoptions.md), [Source/Menu/player](../../Source/Menu/player.md), [sound](../../Source/Menu/sound.md), [title](../../Source/Menu/title.md), [unlocklist](../../Source/Menu/unlocklist.md)
- Related Blobs: none
