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

Poses the selection menu's preview model and plays its sound.

Behavior:

- Sets the menu model flag to 1; gives the preview scale 0.14, position (17, -10, -50), zero rotation and rotation speed (0, 5, 0); then plays flat sound 3704.

Returns: always 0.

### Menu_DrawMenuBlockModel

```c
s32 Menu_DrawMenuBlockModel(void *window, void *item, s32 event);
```

Draws the selection menu's preview model on the draw event once the menu reaches phase 3.

Behavior:

- On event 1 in menu phase 3, turns model fill off, sets the fill colour to opaque white and appends a full screen scissor to the display list. If the preview holds a model, draws it with fill on at alpha 210, then turns fill off and restores alpha 255.

Parameters:

- `window`: unused.
- `item`: unused.
- `event`: event number; only 1 draws.

Returns: always 0.

Note: The full screen scissor is set even when there is no model, and is not restored.

### Menu_HandleNextProfileEvent

```c
s32 Menu_HandleNextProfileEvent(void *first, void *second, u32 event, s32 value);
```

Switches the selection menu to the next profile slot and redraws the profile's data.

Behavior:

- When the event kind is 3 and the value is 0, marks the event handled, advances the active slot, shows its unlocked entries at alpha 110, refreshes the statistics and focus label and clears the focus. Otherwise does nothing.

Parameters:

- `first`: unused.
- `second`: unused.
- `event`: event word; the high 16 bits are the event kind.
- `value`: event value; only 0 acts.

Returns: always 0.

### Menu_BeginSelectionMenuExit

```c
s32 Menu_BeginSelectionMenuExit(void);
```

Starts the selection menu's exit.

Behavior:

- Marks the event handled, sets the menu phase to 5 and the transition timer to 4.

Returns: always 0.

### Menu_ConsumeSelectionMenuEvent

```c
s32 Menu_ConsumeSelectionMenuEvent(void);
```

Swallows a selection menu event.

Behavior:

- Marks the menu event handled and changes nothing else.

Returns: always 0.

### Menu_DispatchSelectionMenuEvent

```c
s32 Menu_DispatchSelectionMenuEvent(void *actor, s32 event, s32 eventValue, s32 eventData, s32 eventContext);
```

Routes a selection menu event to its handler from the selection menu handler table.

Behavior:

- Calls the first handler whose row matches the event and has the widget's resource id or the 30000 wildcard; the handler's side effects apply. A row with a null handler ends the table.

Parameters:

- `actor`: widget the event targets; its `resource` is compared. MUST NOT be null when a row matches the event.
- `event`: event identifier to match.
- `eventValue`: first event argument, passed through.
- `eventData`: second event argument, passed through.
- `eventContext`: third event argument, passed through.

Returns: the handler's result, or 0 when no row matches or the table is empty.

---

## Related

- Uses: [menu_screen_setup](../../Include/Common/menu_screen_setup.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [Source/menu](../menu.md)
- Used By: none
- Related Blobs: none
