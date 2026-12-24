<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sound.md) | [Up](../../Home.md) | [Next](track.md)

# title

Source: `Source/Menu/title.c`

## Data

None.

## Functions

### Menu_UpdateTitleButtonScreen

```c
s32 Menu_UpdateTitleButtonScreen(void);
```

Per-frame handler of the title button screen: scrolls its text and leaves after the fade.

Behavior:

- In transition mode 3, every third call moves the text widget up one unit and, when it has fully left the top, sets its y to the height of the fade widget's frame. In mode 4, marks the event handled and switches to the chosen screen, or returns to the previous screen when none (-1) was chosen.

Returns: Always 0.

### Menu_CancelTitleButtonScreen

```c
s32 Menu_CancelTitleButtonScreen(void);
```

Back-button handler of the title button screen.

Behavior:

- Marks the event handled, sets the next screen to -1 (previous screen) and starts the fade out (transition mode 2).

Returns: Always 0.

### Menu_HandleTitleButtonChoice

```c
s32 Menu_HandleTitleButtonChoice(void);
```

Confirm-button handler of the title button screen.

Behavior:

- Marks the event handled. Element 976 (DE 970, EU-X 980) targets screen 7 and zeroes the first 5 bytes of g_profileModePlayedLevels[0]; element 977 (DE 971, EU-X 981) sets -1. Any other element leaves the target unchanged. In every case starts the fade out (transition mode 2).

Returns: Always 0.

### Menu_DispatchTitleButtonTableEvent

```c
s32 Menu_DispatchTitleButtonTableEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the title button handler table on EU.

Behavior:

- Walks the table up to the null handler and calls the first row whose event equals event and whose actor kind matches or is the wildcard 30000.

Parameters:

- `actor`: Widget that received the event; its character field is the actor kind.
- `event`: Event code.
- `eventData0`: First handler argument, passed through.
- `eventData1`: Second handler argument, passed through.
- `eventData2`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when no row matches.

### Menu_DispatchTitleButtonOffsetEvent

```c
s32 Menu_DispatchTitleButtonOffsetEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the title button handler table on EU-X.

Behavior:

- Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource id or the wildcard 30000, passing all five arguments.

Parameters:

- `widget`: Widget that received the event; its resource id is the actor kind.
- `eventId`: Event code.
- `eventData0`: First handler argument, passed through.
- `eventData1`: Second handler argument, passed through.
- `eventData2`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when none matches or the table is empty.

### Menu_DispatchTitleButtonColumnEvent

```c
s32 Menu_DispatchTitleButtonColumnEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the title button handler table on DE.

Behavior:

- Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource id or the wildcard 30000, passing all five arguments.

Parameters:

- `widget`: Widget that received the event; its resource id is the actor kind.
- `eventId`: Event code.
- `eventData0`: First handler argument, passed through.
- `eventData1`: Second handler argument, passed through.
- `eventData2`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when none matches or the table is empty.

### Menu_DispatchTitleButtonEvent

```c
s32 Menu_DispatchTitleButtonEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes a widget event to the title button handler table on the US builds.

Behavior:

- Calls the first table row whose event equals eventId and whose actor kind equals the widget's resource id or the wildcard 30000, passing all five arguments.

Parameters:

- `widget`: Widget that received the event; its resource id is the actor kind.
- `eventId`: Event code.
- `eventData0`: First handler argument, passed through.
- `eventData1`: Second handler argument, passed through.
- `eventData2`: Third handler argument, passed through.

Returns: The first matching handler's result, or 0 when none matches or the table is empty.

---

## Related

- Uses: [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md)
- Used By: none
- Related Blobs: none
