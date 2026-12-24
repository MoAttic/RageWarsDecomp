<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu.md) | [Up](../../Home.md) | [Next](menu_image.md)

# menu_choice

Source: `Source/Frontend/menu_choice.c`

## Data

None.

## Functions

### Frontend_InitPlayModeMenu

```c
s32 Frontend_InitPlayModeMenu(void *menu);
```

Builds the play mode menu from a clean set of players, offering what the loaded profiles have unlocked.

Behavior:

- Clears cup and stage choices and all eight player records, resets local profiles whose slot flag is 1, allocates the menu state, sizes the title for the unlocked buttons, disables entries that cannot be used and creates the menu widgets and transitions.

Parameters:

- `menu`: root widget of the play mode menu.

Returns: always zero.

Note: Unlock group bit 2 of any profile shows both extra buttons and bit 1 only the first. Game flag 0x20000000 counts as both.
Note: One entry is disabled when no active slot can be advanced to, another unless controllers 0 and 1 are both connected.

### Frontend_ApplyModeChoice

```c
s32 Frontend_ApplyModeChoice(void);
```

Sets up the players and controller mode for the chosen play mode and starts leaving the menu.

Behavior:

- Marks the event handled. The focused button, numbered differently on eu-x, picks the next screen and for some modes the controller mode (0 to 4), the joining players and their profile slots, then transition mode 2 starts. An unknown element changes nothing more.

Returns: always zero.

Note: The controller mode 3 choice sets achievement flag 7 on 20 entries when it has to create the first profile slot.

### Frontend_DestroyPlayModeMenu

```c
s32 Frontend_DestroyPlayModeMenu(void);
```

Tears down the play mode menu.

Behavior:

- Frees the menu state and clears the pointer.

Returns: always zero.

### Frontend_UpdatePlayModeMenu

```c
s32 Frontend_UpdatePlayModeMenu(void);
```

Drives the play mode menu from its opening delay through to the chosen screen.

Behavior:

- Does nothing but deactivate the controller state once the selection message stage reaches 2. Otherwise it counts down the opening delay and then enables the menu transition. In transition mode 3 it scrolls the title up one pixel every third frame with wrap, and in mode 4 it switches to the chosen screen.

Returns: always zero.

### Frontend_HandlePlayModeShortcut

```c
s32 Frontend_HandlePlayModeShortcut(void *first, void *second, u32 event, s32 value);
```

Gives one control on the play mode menu its own route to screen 28.

Behavior:

- For event kind 3 with value 10 it marks the event handled, selects screen 28 and starts transition mode 2. Otherwise does nothing.

Parameters:

- `first`: unused.
- `second`: unused.
- `event`: event word whose high 16 bits are the event kind.
- `value`: event value.

Returns: always zero.

### Frontend_ConsumePlayModeEvent

```c
s32 Frontend_ConsumePlayModeEvent(void);
```

Swallows an event on the play mode menu.

Behavior:

- Marks the menu event handled and does nothing else.

Returns: always zero.

### Frontend_DispatchPlayModeEvent

```c
s32 Frontend_DispatchPlayModeEvent(void *eventTarget, s32 event, s32 itemId, s32 value, s32 context);
```

Routes a play mode menu event to the handler registered for it.

Behavior:

- Walks the handler table and calls the first row whose event id matches and whose widget kind is the widget's resource id or the 30000 wildcard.

Parameters:

- `eventTarget`: widget the event targets.
- `event`: event identifier to match.
- `itemId`: first event argument, passed through.
- `value`: second event argument, passed through.
- `context`: third event argument, passed through.

Returns: the handler's result, or zero when no row matches.

---

## Related

- Uses: [rg](../../Include/Common/rg.md), [stagepreset](../../Include/Common/stagepreset.md), [widget_tree](../../Include/Common/widget_tree.md), [archivedata](../../Include/Frontend/archivedata.md), [playmodemenu_state](../../Include/Frontend/playmodemenu_state.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [ovl1_j](../../Include/Pakinterfacescreen/ovl1_j.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
