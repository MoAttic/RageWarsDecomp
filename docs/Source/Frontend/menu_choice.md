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

Builds the play mode menu: clears the player settings, resets profiles, allocates the menu state and picks the button layout from the unlock groups of the active profiles.

Behavior:

- Opens the play mode menu with fresh player settings. The buttons offered depend on what the active profiles have unlocked.

Parameters:

- `menu`: root widget of the play mode menu.

Returns: always zero.

### Frontend_ApplyModeChoice

```c
s32 Frontend_ApplyModeChoice(void);
```

Applies the play mode picked on the menu: sets the next screen, the controller mode and which players join, then starts the exit transition.

Behavior:

- Commits the picked play mode: it chooses the next screen, the controller mode and the joining players, then starts the exit transition.

Returns: always zero.

### Frontend_DestroyPlayModeMenu

```c
s32 Frontend_DestroyPlayModeMenu(void);
```

Frees the play mode menu state and clears the pointer to it.

Behavior:

- Closes the play mode menu and releases its state memory.

Returns: always zero.

### Frontend_UpdatePlayModeMenu

```c
s32 Frontend_UpdatePlayModeMenu(void);
```

Runs the play mode menu each frame: counts down the opening delay, scrolls the title while the menu is shown and switches to the chosen screen when the exit transition ends.

Behavior:

- Steps the play mode menu once per frame. It animates the title and moves on to the chosen screen when the exit transition is over.

Returns: always zero.

### Frontend_HandlePlayModeShortcut

```c
s32 Frontend_HandlePlayModeShortcut(void *first, void *second, u32 event, s32 value);
```

On event 3 with value 10, marks the event handled, selects screen 28 and starts the exit transition.

Behavior:

- Jumps straight to the shortcut screen when its control is pressed and consumes the event.

Parameters:

- `first`: unused.
- `second`: unused.
- `event`: event word whose high 16 bits give the event kind.
- `value`: event value, only 10 acts.

Returns: always zero.

### Frontend_ConsumePlayModeEvent

```c
s32 Frontend_ConsumePlayModeEvent(void);
```

Marks the menu event as handled.

Behavior:

- Swallows the event so no other handler sees it.

Returns: always zero.

### Frontend_DispatchPlayModeEvent

```c
s32 Frontend_DispatchPlayModeEvent(void *eventTarget, s32 event, s32 itemId, s32 value, s32 context);
```

Calls the play mode handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a play mode menu event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `eventTarget`: widget the event targets.
- `event`: event identifier to match.
- `itemId`: first event argument passed to the handler.
- `value`: second event argument passed to the handler.
- `context`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

---

## Related

- Uses: [rg](../../Include/Common/rg.md), [stagepreset](../../Include/Common/stagepreset.md), [widget_tree](../../Include/Common/widget_tree.md), [archivedata](../../Include/Frontend/archivedata.md), [playmodemenu_state](../../Include/Frontend/playmodemenu_state.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [ovl1_j](../../Include/Pakinterfacescreen/ovl1_j.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
