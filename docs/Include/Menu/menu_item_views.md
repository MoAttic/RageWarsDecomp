<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_createmenufromparameters.md) | [Up](../../Home.md) | [Next](option_and_text_layer_views.md)

# menu_item_views

Source: `Include/Menu/menu_item_views.h`

## Data

### struct WidgetDescriptor

```c
struct WidgetDescriptor
```

Descriptor of a widget's type, flags, position, colour and value.

Behavior:

- Describes how a menu item widget should look when the menu creates it, which each created item keeps a pointer to.

### struct MenuItemVisibilityFlagView

```c
struct MenuItemVisibilityFlagView
```

Partial view of a menu item whose visibility flag sits at offset 0x478.

Behavior:

- Lets menu code test or change whether an item is shown.

### struct CMenuItem_t

```c
struct CMenuItem_t
```

One menu item with its id, type, flags, position, colour, value, widget descriptor, index, extra data and owning menu.

Behavior:

- Represents a single entry of a menu that the menu code creates, updates on input and draws.

### struct ListPakClearMenuItemList

```c
struct ListPakClearMenuItemList
```

Head of the list of menu items the pak clear screen shows.

Behavior:

- Gives the pak clear screen the first item of its list.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](../Common/runtime_declarations.md), [types](../types.md)
- Used By: [game_and_player_options](Items/game_and_player_options.md), [encoded](../../Source/Menu/encoded.md), [track](../../Source/Menu/track.md), [track_angles](../../Source/Menu/track_angles.md), [setup](../../Source/Multi/setup.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md)
- Related Blobs: none
