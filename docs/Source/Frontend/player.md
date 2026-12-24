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

Builds the four-player equipment and results screen, creating each player's panel and badge preview and sliding the side arrows into view.

Behavior:

- Builds the four player results screen with one panel and badge preview per player. The side arrows slide in.

Parameters:

- `window`: root widget of the screen.

Returns: always zero.

### Player_StartFourPlayerResults

```c
s32 Player_StartFourPlayerResults(void);
```

Initializes the four rotating result badges and reveals the panels of the enabled players.

Behavior:

- Starts the four player results screen. The badges begin rotating and only the panels of enabled players appear.

Returns: always zero.

### Player_UpdateFourPlayerResults

```c
s32 Player_UpdateFourPlayerResults(void);
```

Advances the four-player results screen one frame: slides the arrows, counts the timer down and steps the screen state.

Behavior:

- Steps the four player results screen once per frame, sliding the arrows and advancing the screen when its timer runs out.

Returns: always zero.

### Player_DrawFourPlayerResults

```c
s32 Player_DrawFourPlayerResults(void *window, void *item, s32 event);
```

On draw event 1 in state 3, draws each active panel's preview inside its scissor rectangle, then draws the badge of every panel in state 1.

Behavior:

- Draws each active player's preview and badge inside its own panel on the draw event. Other events draw nothing.

Parameters:

- `window`: unused window.
- `item`: unused item.
- `event`: draw event, only 1 acts.

Returns: always zero.

---

## Related

- Uses: [player_join_requests](../../Include/Common/player_join_requests.md), [self](../../Include/Common/self.md), [widget_tree](../../Include/Common/widget_tree.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [frontend_drawmodelpreview](../../Include/Frontend/frontend_drawmodelpreview.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [Source/menu](../menu.md)
- Used By: none
- Related Blobs: none
