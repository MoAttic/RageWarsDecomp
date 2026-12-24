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

Dispatches an event through this file's handler table. The first row with the event code and the actor's kind, or the wildcard kind 0x7530, receives all five arguments.

Behavior:

- An event reaches the first handler whose event code and actor kind match, or whose kind is the wildcard.

Parameters:

- `object`: Widget that received the event.
- `event`: Event code.
- `eventData`: First event argument.
- `eventValue`: Second event argument.
- `eventContext`: Third event argument.

Returns: The handler's result, or 0 when no row matches.

Note: The rows are 12 bytes long. They hold the event at g_extraOptionsEventCodes, the kind at g_extraOptionsActorKinds and the handler at g_extraOptionsEventCallbacks.

---

## Related

- Uses: [numberpadscreen](../Include/Common/numberpadscreen.md), [teammenu](../Include/Menu/teammenu.md)
- Used By: none
- Related Blobs: none
