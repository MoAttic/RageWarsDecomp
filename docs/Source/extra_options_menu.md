<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai.md) | [Up](../Home.md) | [Next](frontend.md)

# extra_options_menu

Source: `Source/extra_options_menu.c`

## Data

None.

## Functions

### Menu_ConfirmGermanExtraOptions

```c
s32 Menu_ConfirmGermanExtraOptions(void);
```

Calls MarkMenuEventHandled, then Menu_ShowExtraOptionsPanel when a field of the object g_extraOptionsScreen points to is clear, or SmpSlider_SetTransitionMode on its first word with 2 and Menu_ApplyExtraOptionFlags otherwise. Returns zero.

Behavior:

- Confirming the extra options either opens the options panel or starts the leave transition and applies the chosen flags, once the screen is ready.

Returns: Always 0.

### Menu_DispatchExtraOptionsEvent

```c
s32 Menu_DispatchExtraOptionsEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

Dispatches event event through this file's 12-byte handler table, whose rows hold an event at g_extraOptionsEventCodes, an actor kind at g_extraOptionsActorKinds and a handler at g_extraOptionsEventCallbacks: the first row whose event equals event and whose kind equals the actor's input kind, or is the wildcard 0x7530, receives all five arguments and its result is returned; with no such row, or an empty table, the result is zero.

Behavior:

- An event reaches the first handler whose event code and actor kind match, or whose kind is the wildcard.

Parameters:

- `object`: Widget that received the event.
- `event`: Event code.
- `eventData`: First event argument.
- `eventValue`: Second event argument.
- `eventContext`: Third event argument.

Returns: The handler's result, or 0 when no row matches.

---

## Related

- Uses: [state](../Include/Menu/state.md), [teammenu](../Include/Menu/teammenu.md)
- Used By: none
- Related Blobs: none
