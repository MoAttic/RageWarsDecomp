<!-- cakeunbake:generated, do not edit by hand -->

[Prev](join.md) | [Up](../../Home.md) | [Next](match_options.md)

# match

Source: `Source/Frontend/match.c`

## Data

None.

## Functions

### Match_ClearGermanLoadingHints

```c
s32 Match_ClearGermanLoadingHints(void);
```

Wraps the two German loading hint buttons.

Behavior:

- Wraps the two German loading hint buttons so they follow the menu layout.

Returns: always zero.

### Match_HandleMatchMessage

```c
s32 Match_HandleMatchMessage(void);
```

Handles the focused match menu element: to start a match it resets the actor pools, player pool and level resources and sends a menu choice result by controller mode, or it returns the previous owner code, then returns to the previous screen.

Behavior:

- Acts on the focused match menu element. Starting a match clears the previous game state and reports the choice for the controller mode. Any other element returns to the previous screen.

Returns: always zero.

### Frontend_HandleMatchMenuMessage

```c
s32 Frontend_HandleMatchMenuMessage(void);
```

Handles the focused match menu element: to start a match it resets the actor pools, player pool and level resources and sends a menu choice result by controller mode, or it returns the previous owner code, then returns to the previous screen.

Behavior:

- Acts on the focused match menu element. Starting a match clears the previous game state and reports the choice for the controller mode. Any other element returns to the previous screen.

Returns: always zero.

### Frontend_CloseMatchMenu

```c
s32 Frontend_CloseMatchMenu(void);
```

Sends menu choice result 11 when the previous screen owner is 11, otherwise -1, and returns to the previous screen.

Behavior:

- Closes the match menu and returns to the screen that opened it, reporting a cancel result to that screen.

Returns: always zero.

### Match_DispatchEuxMatchMenuEvent

```c
s32 Match_DispatchEuxMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Calls the handler of the first match menu row whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a match menu event to the first row that handles it for this widget. Rows that name the wildcard kind accept any widget.

Parameters:

- `eventObject`: widget the event targets.
- `eventId`: event identifier to match.
- `eventPayload`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `eventExtra`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### Frontend_DispatchMatchMenuEvent

```c
s32 Frontend_DispatchMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Calls the handler of the first match menu row whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a match menu event to the first row that handles it for this widget. Rows that name the wildcard kind accept any widget.

Parameters:

- `eventObject`: widget the event targets.
- `eventId`: event identifier to match.
- `eventPayload`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `eventExtra`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### Menu_DispatchGermanMatchMenuEvent

```c
s32 Menu_DispatchGermanMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Calls the handler of the first German match menu row whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a match menu event to the first row of the German table that handles it for this widget. Rows that name the wildcard kind accept any widget.

Parameters:

- `eventObject`: widget the event targets.
- `eventId`: event identifier to match.
- `eventPayload`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `eventExtra`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### Match_DispatchEuMatchMenuEvent

```c
s32 Match_DispatchEuMatchMenuEvent(MenuWidget *pThis, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Calls the handler of the first match menu row whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.

Behavior:

- Routes a match menu event to the first row that handles it for this widget. Rows that name the wildcard kind accept any widget.

Parameters:

- `pThis`: widget the event targets.
- `event`: event identifier to match.
- `eventPayload`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `eventExtra`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

---

## Related

- Uses: [menulistscreen](../../Include/Common/menulistscreen.md), [player_join_requests](../../Include/Common/player_join_requests.md), [pak_load](../../Include/Menu/pak_load.md)
- Used By: none
- Related Blobs: none
