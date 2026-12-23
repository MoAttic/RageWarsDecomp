<!-- cakeunbake:generated, do not edit by hand -->

[Prev](match_options.md) | [Up](../../Home.md) | [Next](menu_choice.md)

# menu

Source: `Source/Frontend/menu.c`

## Data

None.

## Functions

### Menu_PositionSelectionMenuModel

```c
s32 Menu_PositionSelectionMenuModel(void);
```

Sets the scale, position, rotation and speed of the selection menu model preview and plays a sound.

Behavior:

- Places and spins the selection menu preview model at its fixed pose and plays the menu sound.

Returns: always zero.

### Menu_DrawMenuBlockModel

```c
s32 Menu_DrawMenuBlockModel(void *window, void *item, s32 event);
```

On draw event 1 in phase 3, draws the screen's model once in fill mode at alpha 210 with a full screen scissor, then restores the fill state.

Behavior:

- Draws the screen's model behind the menu on the draw event, semi transparent and clipped to the full screen. Other events draw nothing.

Parameters:

- `window`: unused window.
- `item`: unused item.
- `event`: draw event, only 1 acts.

Returns: always zero.

### Menu_HandleNextProfileEvent

```c
s32 Menu_HandleNextProfileEvent(void *first, void *second, u32 event, s32 value);
```

On event 3 with value 0, advances the active slot, shows its unlocked entries, refreshes the statistics and focus label and clears the focus.

Behavior:

- Switches the menu to the next profile slot when the next control is pressed, then refreshes the unlocked entries, statistics and label.

Parameters:

- `first`: unused.
- `second`: unused.
- `event`: event word whose high 16 bits give the event kind.
- `value`: event value, only 0 acts.

Returns: always zero.

### Menu_BeginSelectionMenuExit

```c
s32 Menu_BeginSelectionMenuExit(void);
```

Marks the event handled and puts the selection menu into its exit phase.

Behavior:

- Consumes the event and starts the selection menu's exit.

Returns: always zero.

### Menu_ConsumeSelectionMenuEvent

```c
s32 Menu_ConsumeSelectionMenuEvent(void);
```

Marks the menu event as handled.

Behavior:

- Swallows the event so no other handler sees it.

Returns: always zero.

### Menu_DispatchSelectionMenuEvent

```c
s32 Menu_DispatchSelectionMenuEvent(void *actor, s32 event, s32 eventValue, s32 eventData, s32 eventContext);
```

Calls the selection menu handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a selection menu event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `actor`: widget the event targets.
- `event`: event identifier to match.
- `eventValue`: first event argument passed to the handler.
- `eventData`: second event argument passed to the handler.
- `eventContext`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

---

## Related

- Uses: [menu_screen_setup](../../Include/Common/menu_screen_setup.md), [Include/Menu/menu](../../Include/Menu/menu.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
