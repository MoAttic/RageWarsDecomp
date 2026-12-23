<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_createmenufromparameters.md) | [Up](../../Home.md) | [Next](option_and_text_layer_views.md)

# menu_item_views

Source: `Include/Menu/menu_item_views.h`

## Data

### struct MenuItemTrailingPairView

```c
struct MenuItemTrailingPairView
```

Partial view of a menu item whose two trailing words sit at offsets 0x1C8 and 0x1CC.

Behavior:

- Lets item code read and write the last pair of values stored in a menu item.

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

### struct MenuItemFlagsView

```c
struct MenuItemFlagsView
```

Partial view of a menu item whose flag word sits at offset 8.

Behavior:

- Lets menu code read and update the flag bits of an item.

### struct CMenuItem_t

```c
struct CMenuItem_t
```

One menu item with its id, type, flags, position, colour, value, widget descriptor, index, extra data and owning menu.

Behavior:

- Represents a single entry of a menu that the menu code creates, updates on input and draws.

### struct MenuItemInputStateView

```c
struct MenuItemInputStateView
```

Partial view of an input state with three values at offsets 0xB0, 0xB4 and 0xBC.

Behavior:

- Lets menu items read the input values a handler needs when it runs.

### struct HandlersItemsInvokeHandlerAndClearItemState

```c
struct HandlersItemsInvokeHandlerAndClearItemState
```

Partial view of a handler table whose callback sits at offset 0xC.

Behavior:

- Lets the item code call the handler and then clear the item state.

### struct MenuItemCallbackAndStateView

```c
struct MenuItemCallbackAndStateView
```

Partial view of a menu item whose handler table sits at offset 0x14 and input state at 0x20.

Behavior:

- Gives the item code the handlers it calls and the input state it passes them.

### struct MenuItemCountView

```c
struct MenuItemCountView
```

Partial view of a menu item whose count sits at offset 0x1C8.

Behavior:

- Lets menu code read how many entries an item holds.

### struct MenuSpriteElement

```c
struct MenuSpriteElement
```

Partial view of a menu sprite element with its owner hud, animation frame and active flag.

Behavior:

- Lets the menu animate a sprite by reading its frame and active flag and finding the hud that owns it.

### struct Handlers

```c
struct Handlers
```

Partial view of a handler table whose two argument callback sits at offset 0xC.

Behavior:

- Lets resource items call the handler registered for them.

### struct MenuResourceItemView

```c
struct MenuResourceItemView
```

Partial view of a menu item that carries a resource id, a handler table and an input state.

Behavior:

- Lets menu code find the resource an item shows and call its handler with the input state.

### struct MenuItemControllerView

```c
struct MenuItemControllerView
```

Partial view of a menu item whose controller value sits at offset 0x698.

Behavior:

- Lets menu code read which controller value an item belongs to.

### struct MenuItemOwnerLinkView

```c
struct MenuItemOwnerLinkView
```

Partial view of a menu item whose owner pointer sits at offset 0x1C.

Behavior:

- Lets menu code reach the controller view that owns an item.

### struct ListPakClearMenuItemList

```c
struct ListPakClearMenuItemList
```

Head of the list of menu items the pak clear screen shows.

Behavior:

- Gives the pak clear screen the first item of its list.

### struct MenuItemTargetView

```c
struct MenuItemTargetView
```

Partial view of a menu item with a kind halfword at offset 4 and a target pointer at 0x14.

Behavior:

- Lets menu code find the value an item edits through its target pointer.

### struct MenuLocalizedTextItemView

```c
struct MenuLocalizedTextItemView
```

Partial view of a localized text item whose x and y positions sit at offsets 0x14 and 0x20.

Behavior:

- Lets menu code place a localized text item on screen.

### struct TextEntryBufferView

```c
struct TextEntryBufferView
```

Partial view of a text entry item whose text buffer pointer sits at offset 0x14.

Behavior:

- Lets name entry code read and edit the characters typed so far.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](../Common/runtime_declarations.md), [types](../types.md)
- Used By: [game_and_player_options](Items/game_and_player_options.md), [encoded](../../Source/Menu/encoded.md), [track](../../Source/Menu/track.md), [track_angles](../../Source/Menu/track_angles.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md)
- Related Blobs: none
