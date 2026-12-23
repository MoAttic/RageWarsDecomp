<!-- cakeunbake:generated, do not edit by hand -->

[Prev](optionscene.md) | [Up](../../Home.md) | [Next](pak.md)

# optiontransition

Source: `Source/Menu/optiontransition.c`

## Data

None.

## Functions

### Menu_CreateOptionsImageTransition

```c
s32 Menu_CreateOptionsImageTransition(void);
```

Creates the image transition of the options menu.

Behavior:

- Allocates the transition record and loads the menu image in its starting state.

Returns: zero.

### Menu_DestroyOptionsImageTransition

```c
s32 Menu_DestroyOptionsImageTransition(void);
```

Destroys the image transition of the options menu.

Behavior:

- Frees the transition record so no record remains.

Returns: zero.

### Menu_DrawOptionsImageTransition

```c
s32 Menu_DrawOptionsImageTransition(s32 element, s32 eventId, s32 event);
```

Draws the image transition of the options menu.

Behavior:

- Draws and advances the image only on event 1 while the transition runs.

Parameters:

- `element`: menu element, not used.
- `eventId`: event id, not used.
- `event`: draw event code.

Returns: zero.

### Menu_StartOptionsImageTransition

```c
s32 Menu_StartOptionsImageTransition(void);
```

Starts the image transition of the options menu.

Behavior:

- Does nothing while the transition already runs. Otherwise it activates the controller state and starts the transition.

Returns: zero.

### Menu_HandleOptionsTransitionRequest

```c
s32 Menu_HandleOptionsTransitionRequest(void *first, void *second, u32 event, s32 value);
```

Handles a request to start the options transition.

Behavior:

- Marks the event handled and requests the transition for event type 3 with value 11.

Parameters:

- `first`: not used.
- `second`: not used.
- `event`: event word.
- `value`: event value.

Returns: zero.

### Menu_RequestOptionsImageTransition

```c
s32 Menu_RequestOptionsImageTransition(void);
```

Requests the options image transition.

Behavior:

- Sets the request flag that the next update acts on.

Returns: zero.

### Menu_ConsumeOptionsTransitionEvent

```c
s32 Menu_ConsumeOptionsTransitionEvent(void);
```

Swallows an event on the options transition.

Behavior:

- Marks the event as handled so nothing else reacts to it.

Returns: zero.

### Menu_DispatchOptionsTransitionEvent

```c
s32 Menu_DispatchOptionsTransitionEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Routes an event to the options transition handlers.

Behavior:

- Looks for a handler that matches the actor and event kind and passes the event to the first match.

Parameters:

- `object`: actor that received the event.
- `event`: event kind.
- `eventData`: first event value.
- `eventValue`: second event value.
- `eventContext`: third event value.

Returns: the result of the handler that took the event, or zero.

---

## Related

- Uses: [aiprofile](../../Include/Common/aiprofile.md), [statepair](../../Include/Common/statepair.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [Include/Menu/menu](../../Include/Menu/menu.md), [types](../../Include/types.md), [menuimage](../Frontend/menuimage.md)
- Used By: none
- Related Blobs: none
