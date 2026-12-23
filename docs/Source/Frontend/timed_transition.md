<!-- cakeunbake:generated, do not edit by hand -->

[Prev](timed.md) | [Up](../../Home.md) | [Next](widget.md)

# timed_transition

Source: `Source/Frontend/timed_transition.c`

## Data

None.

## Functions

### Frontend_WrapNodePairExtended

```c
int Frontend_WrapNodePairExtended(void);
```

Wraps the two button widgets 990 and 991.

Behavior:

- Wraps the two button widgets of the extended pair so they follow the menu layout.

Returns: always zero.

### Frontend_UpdateTimedTransition

```c
s32 Frontend_UpdateTimedTransition(void);
```

Handles the focused element: switches to a screen chosen by controller mode, or sends menu choice result -1 and returns to the previous screen.

Behavior:

- Acts on the focused element. It opens the screen that fits the controller mode, or cancels and returns to the previous screen.

Returns: always zero.

### Frontend_CancelNodePairMenu

```c
s32 Frontend_CancelNodePairMenu(void);
```

Sends menu choice result -1 and returns to the previous screen.

Behavior:

- Reports a cancel result and returns to the previous screen.

Returns: always zero.

### Frontend_DispatchNodePairMenuEvent

```c
s32 Frontend_DispatchNodePairMenuEvent(struct Tree *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

Calls the node pair menu handler whose event matches and whose actor kind equals the target's id or the 30000 wildcard.

Behavior:

- Routes a node pair menu event to the first handler that matches it for this target. Handlers that name the wildcard kind accept any target.

Parameters:

- `eventTarget`: tree node the event targets.
- `eventId`: event identifier to match.
- `eventCode`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `repeatCount`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

---

## Related

- Uses: [menulistscreen](../../Include/Common/menulistscreen.md)
- Used By: none
- Related Blobs: none
