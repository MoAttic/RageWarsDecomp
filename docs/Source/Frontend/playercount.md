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

Builds the German player count screen with a count that starts at 1.

Behavior:

- Allocates g_playerCountScreen, activates controller input, creates the fade, button and flicker widgets, sets widget 916's alpha, points widget 919 at the count text and formats 1 into it.

Parameters:

- `root`: root widget of the screen.

Returns: always 0.

### Frontend_CreatePlayerCountScreenEu

```c
s32 Frontend_CreatePlayerCountScreenEu(void *window);
```

Builds the European player count screen with a count that starts at 1.

Behavior:

- Allocates g_playerCountScreen, activates controller input, creates the fade, button and flicker widgets, sets widget 922's alpha, points widget 925 at the count text and formats 1 into it.

Parameters:

- `window`: root widget of the screen.

Returns: always 0.

### Frontend_CreatePlayerCountScreenEux

```c
s32 Frontend_CreatePlayerCountScreenEux(void *window);
```

Builds the EU-X player count screen with a count that starts at 1.

Behavior:

- Allocates g_playerCountScreen, activates controller input, creates the fade, button and flicker widgets, sets widget 926's alpha, points widget 929 at the count text and formats 1 into it.

Parameters:

- `window`: root widget of the screen.

Returns: always 0.

### Frontend_CreatePlayerCountScreen

```c
s32 Frontend_CreatePlayerCountScreen(s32 screenData);
```

Builds the US player count screen with a count that starts at 1.

Behavior:

- Allocates g_playerCountScreen, activates controller input, creates the fade, button and flicker widgets, sets widget 922's alpha, points widget 925 at the count text and formats 1 into it.

Parameters:

- `screenData`: root widget of the screen, passed as an integer address.

Returns: always 0.

### Frontend_DestroyPlayerCountScreen

```c
s32 Frontend_DestroyPlayerCountScreen(void);
```

Releases the player count screen.

Behavior:

- Frees g_playerCountScreen and clears the pointer.

Returns: always 0.

### Frontend_UpdatePlayerCountScreen

```c
s32 Frontend_UpdatePlayerCountScreen(void);
```

Runs the player count screen for one frame and leaves it when its exit transition ends.

Behavior:

- While a screen mode change is pending it only deactivates controller input. Otherwise transition mode 3 scrolls the list up one pixel every third call, wrapping at the bottom, and mode 4 switches to the stored target screen, or returns to the previous screen for -1.

Returns: always 0.

### Frontend_ConfirmPlayerCount

```c
int Frontend_ConfirmPlayerCount(void);
```

Accepts the chosen player count, enables that many player slots and starts leaving for screen 7.

Behavior:

- Consumes the menu event, stores target screen 7, starts exit transition 2, and for each of the first count players sets enabled and slot, creating a profile with Player_InitializeProfileSlot where the player has none.

Returns: always 0.

### Frontend_CancelPlayerCount

```c
s32 Frontend_CancelPlayerCount(void);
```

Leaves the player count screen without accepting a count.

Behavior:

- Consumes the menu event, stores target -1 so the screen returns to the previous one, and starts exit transition 2.

Returns: always 0.

### Frontend_IncreasePlayerCount

```c
s32 Frontend_IncreasePlayerCount(void *menuObject, void *unusedEvent, void *unusedContext, s32 press);
```

Raises the player count by one when another connected controller can take the new seat.

Behavior:

- On a press, consumes the event and increments the count if the controller at index count is connected and count is below the connected total. It then reformats the count text and plays sound 3713, whether or not the count changed.

Parameters:

- `menuObject`: unused.
- `unusedEvent`: unused.
- `unusedContext`: unused.
- `press`: press state; only 1 acts.

Returns: always 0.

### Frontend_DecreasePlayerCount

```c
s32 Frontend_DecreasePlayerCount(void *first, void *second, void *third, s32 fourth);
```

Lowers the player count by one, stopping at 1.

Behavior:

- On a press, consumes the event, decrements a count of 2 or more, reformats the count text and plays sound 3713, whether or not the count changed.

Parameters:

- `first`: unused.
- `second`: unused.
- `third`: unused.
- `fourth`: press state; only 1 acts.

Returns: always 0.

### Frontend_DispatchPlayerCountEvent

```c
s32 Frontend_DispatchPlayerCountEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a player count screen event to the first table handler that matches it.

Behavior:

- Walks the parallel tables g_playerCountEventIds, g_playerCountEventActorKinds and g_playerCountEventHandlers until a null handler. A row matches on equal event id and on the widget's resource or the wildcard 30000; its handler is called, with that handler's side effects.

Parameters:

- `widget`: menu widget the event targets; MUST NOT be null.
- `eventId`: event identifier to match.
- `eventData0`: first argument forwarded to the handler.
- `eventData1`: second argument forwarded to the handler.
- `eventData2`: third argument forwarded to the handler.

Returns: the handler's result, or 0 when no row matches.

---

## Related

- Uses: [pakqueuestate](../../Include/Common/pakqueuestate.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [frontend_dispatchplayercountevent](../../Include/Frontend/frontend_dispatchplayercountevent.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
