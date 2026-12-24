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

Menu setup handler of the EU-X build that makes widgets 990 and 991 selectable buttons.

Behavior:

- Wraps both widgets of the current screen in button wrappers.

Returns: always 0.

### Frontend_UpdateTimedTransition

```c
s32 Frontend_UpdateTimedTransition(void);
```

Select handler of a two button prompt, where one button moves to another screen and the other cancels.

Behavior:

- Marks the menu event handled. The first button switches to screen 20, 15, 10 or 3, chosen by the controller mode setting (0; 2; 3 or 4; any other). The second reports menu choice -1 and returns to the previous screen. The button ids differ by build.

Returns: always 0.

### Frontend_CancelNodePairMenu

```c
s32 Frontend_CancelNodePairMenu(void);
```

Back handler of the two button prompt.

Behavior:

- Marks the menu event handled, reports menu choice -1 and returns to the previous screen.

Returns: always 0.

### Frontend_DispatchNodePairMenuEvent

```c
s32 Frontend_DispatchNodePairMenuEvent(struct Tree *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

Forwards an event of the two button prompt to its handler.

Behavior:

- Scans the handler table for the first row with this event whose kind is the target's id or the 30000 wildcard, and calls it with all five arguments.

Parameters:

- `eventTarget`: widget the event targets.
- `eventId`: event code to match.
- `eventCode`: first event argument.
- `eventValue`: second event argument.
- `repeatCount`: third event argument.

Returns: the handler's result, or 0 when no row matches.

---

## Related

- Uses: [menulistscreen](../../Include/Common/menulistscreen.md)
- Used By: none
- Related Blobs: none
