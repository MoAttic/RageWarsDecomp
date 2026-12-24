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

Turns the German match menu's two choice widgets into buttons.

Behavior:

- Wraps widgets 469 and 470 of the current menu screen in button widgets, allocating one for each.

Returns: always 0.

### Match_HandleMatchMessage

```c
s32 Match_HandleMatchMessage(void);
```

Applies the focused German match menu choice and leaves the menu.

Behavior:

- Marks the event handled. The first element, when the screen below is owner 22, resets the actor and player pools, reloads level resources, activates the resource cache if idle, sets stage 8 and replies 20, 10, 15, 10 or 3 for controller modes 0, 1, 2, 3-4 or other; under any other owner it replies 3. The second replies 11 under owner 11, else -1. Both then return to the previous screen.

Returns: always 0.

Note: Any other focused element does nothing further.

### Frontend_HandleMatchMenuMessage

```c
s32 Frontend_HandleMatchMenuMessage(void);
```

Applies the focused match menu choice and leaves the menu.

Behavior:

- Marks the event handled. The first element, when the screen below is owner 22, resets the actor and player pools, reloads level resources, activates the resource cache if idle, sets stage 8 and replies 20, 10, 15, 10 or 3 for controller modes 0, 1, 2, 3-4 or other; under any other owner it replies 3. The second replies 11 under owner 11, else -1. Both then return to the previous screen.

Returns: always 0.

Note: Any other focused element does nothing further.

### Frontend_CloseMatchMenu

```c
s32 Frontend_CloseMatchMenu(void);
```

Cancels the match menu and returns to the screen below.

Behavior:

- Marks the event handled, replies 11 when the previous screen owner is 11 and -1 otherwise, then returns to the previous screen.

Returns: always 0.

### Match_DispatchEuxMatchMenuEvent

```c
s32 Match_DispatchEuxMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a match menu event to its handler from the match menu table.

Behavior:

- Calls the first row whose event matches and whose actor kind is the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.

Parameters:

- `eventObject`: widget the event targets; MUST NOT be null when a row matches the event.
- `eventId`: event identifier to match.
- `eventPayload`: first event argument, passed through.
- `eventValue`: second event argument, passed through.
- `eventExtra`: third event argument, passed through.

Returns: the handler's result, or 0 when no row matches.

### Frontend_DispatchMatchMenuEvent

```c
s32 Frontend_DispatchMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a match menu event to its handler from the match menu table.

Behavior:

- Calls the first row whose event matches and whose actor kind is the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.

Parameters:

- `eventObject`: widget the event targets; MUST NOT be null when a row matches the event.
- `eventId`: event identifier to match.
- `eventPayload`: first event argument, passed through.
- `eventValue`: second event argument, passed through.
- `eventExtra`: third event argument, passed through.

Returns: the handler's result, or 0 when no row matches.

### Menu_DispatchGermanMatchMenuEvent

```c
s32 Menu_DispatchGermanMatchMenuEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a match menu event to its handler from the German match menu table.

Behavior:

- Calls the first row whose event matches and whose actor kind is the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.

Parameters:

- `eventObject`: widget the event targets; MUST NOT be null when a row matches the event.
- `eventId`: event identifier to match.
- `eventPayload`: first event argument, passed through.
- `eventValue`: second event argument, passed through.
- `eventExtra`: third event argument, passed through.

Returns: the handler's result, or 0 when no row matches.

### Match_DispatchEuMatchMenuEvent

```c
s32 Match_DispatchEuMatchMenuEvent(MenuWidget *pThis, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

Routes a match menu event to its handler from the match menu table.

Behavior:

- Calls the first row whose event matches and whose actor kind is the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.

Parameters:

- `pThis`: widget the event targets; MUST NOT be null when a row matches the event.
- `event`: event identifier to match.
- `eventPayload`: first event argument, passed through.
- `eventValue`: second event argument, passed through.
- `eventExtra`: third event argument, passed through.

Returns: the handler's result, or 0 when no row matches.

---

## Related

- Uses: [menulistscreen](../../Include/Common/menulistscreen.md), [player_join_requests](../../Include/Common/player_join_requests.md), [pak_load](../../Include/Menu/pak_load.md)
- Used By: none
- Related Blobs: none
