<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pakprofile.md) | [Up](../../Home.md) | [Next](playercount.md)

# player

Source: `Source/Frontend/player.c`

## Data

None.

## Functions

### Player_CreateFourPlayerResults

```c
s32 Player_CreateFourPlayerResults(void *window);
```

Builds the four-player equipment and results screen with a panel per player and a model preview for each enabled one.

Behavior:

- Allocates g_equipmentAndResultsScreen, creates its overlay, panels, title and message flicker, offsets both side arrows off screen for a four-frame slide, resets equipment from each character, activates enabled panels and deactivates controller input.

Parameters:

- `window`: root widget of the screen.

Returns: always 0.

Note: Widget resource ids differ on the German and EU-X builds.

### Player_StartFourPlayerResults

```c
s32 Player_StartFourPlayerResults(void);
```

Sets up the four badge previews and reveals the widgets of every enabled player.

Behavior:

- Sets the menu model flag to 1, initialises four badges with no model and a random starting yaw spun about Y, shows each enabled player's widget, selects its equipment column (5 for mode 0, else 0) and plays sound 3704.

Returns: always 0.

### Player_UpdateFourPlayerResults

```c
s32 Player_UpdateFourPlayerResults(void);
```

Advances the four-player results screen state machine by one frame.

Behavior:

- State 1 slides the arrows in, then starts the message flicker; 4 waits for it to finish; 3 activates controller input; 5 hides the panels; 2 slides the arrows out, then switches to the screen stored in next. Plays sounds 3704 and 3705.

Returns: always 0.

### Player_DrawFourPlayerResults

```c
s32 Player_DrawFourPlayerResults(void *window, void *item, s32 event);
```

Draws every player's preview and badge inside that player's quarter of the screen.

Behavior:

- Acts only on event 1 in screen state 3. Appends scissor commands to the display list, draws the preview of each panel in state 1 or 2, restores the full scissor, then draws the badges of state 1 panels with the menu model fill at alpha 150.

Parameters:

- `window`: unused.
- `item`: unused.
- `event`: menu event; only 1 draws.

Returns: always 0.

---

## Related

- Uses: [player_join_requests](../../Include/Common/player_join_requests.md), [self](../../Include/Common/self.md), [widget_tree](../../Include/Common/widget_tree.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [results_player_panels](../../Include/Frontend/results_player_panels.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [Source/menu](../menu.md)
- Used By: none
- Related Blobs: none
