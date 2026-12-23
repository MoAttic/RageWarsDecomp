<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player.md) | [Up](../../Home.md) | [Next](preview.md)

# playercount

Source: `Source/Frontend/playercount.c`

## Data

None.

## Functions

### Frontend_CreatePlayerCountScreenDe

```c
s32 Frontend_CreatePlayerCountScreenDe(s32 root);
```

Builds the German player count screen: fade widget, wrapped button, flicker widget and a count readout showing 1.

Behavior:

- Builds the German player count screen with a count readout that starts at 1.

Parameters:

- `root`: root widget of the screen.

Returns: always zero.

### Frontend_CreatePlayerCountScreenEu

```c
s32 Frontend_CreatePlayerCountScreenEu(void *window);
```

Builds the European player count screen: fade widget, wrapped button, flicker widget and a count readout showing 1.

Behavior:

- Builds the European player count screen with a count readout that starts at 1.

Parameters:

- `window`: root widget of the screen.

Returns: always zero.

### Frontend_CreatePlayerCountScreenEux

```c
s32 Frontend_CreatePlayerCountScreenEux(void *window);
```

Builds the EU-X player count screen: fade widget, wrapped button, flicker widget and a count readout showing 1.

Behavior:

- Builds the EU-X player count screen with a count readout that starts at 1.

Parameters:

- `window`: root widget of the screen.

Returns: always zero.

### Frontend_CreatePlayerCountScreen

```c
s32 Frontend_CreatePlayerCountScreen(s32 screenData);
```

Builds the player count screen: fade widget, wrapped button, flicker widget and a count readout showing 1.

Behavior:

- Builds the player count screen with a count readout that starts at 1.

Parameters:

- `screenData`: root widget of the screen.

Returns: always zero.

### Frontend_DestroyPlayerCountScreen

```c
s32 Frontend_DestroyPlayerCountScreen(void);
```

Frees the player count screen state and clears the pointer to it.

Behavior:

- Closes the player count screen and releases its memory.

Returns: always zero.

### Frontend_UpdatePlayerCountScreen

```c
s32 Frontend_UpdatePlayerCountScreen(void);
```

Runs the player count screen each frame: scrolls its list while shown and, when the exit transition ends, switches to the stored screen or returns to the previous one.

Behavior:

- Steps the player count screen once per frame. When the exit transition ends the game goes to the stored screen or back to the previous one.

Returns: always zero.

### Frontend_ConfirmPlayerCount

```c
int Frontend_ConfirmPlayerCount(void);
```

Confirms the chosen player count: targets screen 7, starts the exit transition and enables the requested player slots, creating missing profiles.

Behavior:

- Accepts the shown player count. It enables that many player slots, creating profiles for any that lack one, and starts leaving the screen.

Returns: always zero.

### Frontend_CancelPlayerCount

```c
s32 Frontend_CancelPlayerCount(void);
```

Marks the event handled, flags the screen as cancelled and starts its exit transition.

Behavior:

- Cancels the player count choice, consumes the event and starts leaving the screen.

Returns: always zero.

### Frontend_IncreasePlayerCount

```c
s32 Frontend_IncreasePlayerCount(void *menuObject, void *unusedEvent, void *unusedContext, s32 press);
```

On a press, raises the player count while the next controller is connected and below the connected total, then updates the readout and plays a sound.

Behavior:

- Raises the shown player count by one when a controller is connected for the next player. The readout updates and a sound plays.

Parameters:

- `menuObject`: unused menu object.
- `unusedEvent`: unused event identifier.
- `unusedContext`: unused event data.
- `press`: press state, only 1 acts.

Returns: always zero.

### Frontend_DecreasePlayerCount

```c
s32 Frontend_DecreasePlayerCount(void *first, void *second, void *third, s32 fourth);
```

On a press, lowers the player count by one while it is at least 2, then updates the readout and plays a sound.

Behavior:

- Lowers the shown player count by one, never below two. The readout updates and a sound plays.

Parameters:

- `first`: unused.
- `second`: unused.
- `third`: unused.
- `fourth`: press state, only 1 acts.

Returns: always zero.

### Frontend_DispatchPlayerCountEvent

```c
s32 Frontend_DispatchPlayerCountEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Calls the player count handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a player count event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event identifier to match.
- `eventData0`: first event argument passed to the handler.
- `eventData1`: second event argument passed to the handler.
- `eventData2`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

---

## Related

- Uses: [pakqueuestate](../../Include/Common/pakqueuestate.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [frontend_dispatchplayercountevent](../../Include/Frontend/frontend_dispatchplayercountevent.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
