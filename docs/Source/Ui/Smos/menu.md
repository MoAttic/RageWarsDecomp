<!-- cakeunbake:generated, do not edit by hand -->

[Prev](SM_Xlate.md) | [Up](../../../Home.md) | [Next](stream.md)

# menu

Source: `Source/Ui/Smos/menu.c`

## Data

None.

## Functions

### send_event

```c
static inline s32 send_event(s32 value, s32 event, s32 source, s32 amount, s32 context);
```

Sends an event to an element of the current screen through the menu callback, then the primary screen handler or the element dispatcher, unless the screen is blocked or invalid.

Parameters:

- `value`: element or screen identifier.
- `event`: event code.
- `source`: first event argument.
- `amount`: second event argument.
- `context`: third event argument.

Returns: the handler's result, or zero when the event is not delivered.

### Menu_PopScreen

```c
void Menu_PopScreen(void);
```

Pops the current screen off the stack: deactivates it, frees its stream buffer and archive entry and clears its slot.

Behavior:

- Removes the top screen from the stack and releases what it loaded, so the screen below becomes current.

### Menu_DrawScreenStack

```c
void Menu_DrawScreenStack(void);
```

Draws every screen from the lowest to the current one with the stored origin, sending the draw events before and after and tracking the frame tick.

Behavior:

- Draws all stacked screens bottom to top each frame, so upper screens cover lower ones.

### Menu_SetFocusedElement

```c
void Menu_SetFocusedElement(s32 id);
```

Moves the current screen's focus to an element, sending the lose focus event to the old one and the gain focus event to the new one.

Behavior:

- Makes the given element the focused one on the current screen, telling the previous element it lost focus and the new one it gained it.

Parameters:

- `id`: identifier of the element to focus.

### Menu_DestroyScreenManager

```c
void Menu_DestroyScreenManager(void);
```

Pops every screen, sends the destroy event, frees the screen manager and its buffers and frees the controller context.

Behavior:

- Tears down every screen and the screen manager itself, leaving no menu state allocated.

### Menu_SetEventCallback

```c
void Menu_SetEventCallback(MenuEventCallback callback);
```

Sets the menu event callback and sends it the install event.

Behavior:

- Installs the callback that sees every menu event first, and notifies it of the installation.

Parameters:

- `callback`: callback to install, or 0 to remove it.

### Menu_SetPagingEnabled

```c
void Menu_SetPagingEnabled(s32 enabled);
```

Turns the paging bit of the screen manager on or off.

Behavior:

- Allows or forbids paging between screens of the manager.

Parameters:

- `enabled`: nonzero turns paging on.

### Menu_SetScreenOwnerOverride

```c
void Menu_SetScreenOwnerOverride(int screenOwner);
```

Stores an override for the screen owner.

Behavior:

- Makes later owner lookups answer with the given screen owner while the override stands.

Parameters:

- `screenOwner`: owner id to use.

### Menu_RouteElementEvent

```c
s32 Menu_RouteElementEvent(s32 value, s32 event, s32 source, s32 control, s32 extra);
```

Routes an event to an element of the current screen through the menu callback, then the primary screen handler or the element dispatcher, unless the screen is blocked or invalid.

Behavior:

- Sends an event to one element of the current screen, giving the menu callback first refusal. A blocked or invalid screen receives nothing.

Parameters:

- `value`: element or screen identifier.
- `event`: event code.
- `source`: first event argument.
- `control`: second event argument.
- `extra`: third event argument.

Returns: the handler's result, or zero when the event is not delivered.

### MarkMenuEventHandled

```c
void MarkMenuEventHandled(void);
```

Sets the screen manager's handled flag, stopping further handlers for the current event.

Behavior:

- Tells the dispatcher the event was consumed, so no further handler sees it.

### Menu_SetElementUserData

```c
void Menu_SetElementUserData(s32 elementId, s32 userData);
```

Stores a user value on an element.

Behavior:

- Attaches a caller chosen value to an element so handlers can read it later.

Parameters:

- `elementId`: element identifier.
- `userData`: value to store.

### Menu_SetKindEventHandler

```c
void Menu_SetKindEventHandler(s32 id, s32 mode, MenuElementHandler handler);
```

Sets the default or override event handler of a widget kind.

Behavior:

- Registers the event handler used for every widget of a kind, either as its default or as an override that takes priority.

Parameters:

- `id`: widget kind identifier.
- `mode`: 1 sets the default handler and clears the override, any other value sets the override.
- `handler`: handler to store.

### FindKindHandler

```c
MenuElementHandler FindKindHandler(s32 id);
```

Finds the event handler of a widget kind, preferring the override over the default.

Behavior:

- Gives back the handler a widget kind answers with, or none when the kind has no handler.

Parameters:

- `id`: widget kind identifier.

Returns: the handler, or 0 when the kind is not registered.

### Menu_GetElementHandlerFlags

```c
s32 Menu_GetElementHandlerFlags(s32 kind);
```

Reads the flags registered for a widget kind.

Behavior:

- Reports the flag bits recorded for a widget kind, and zero for a kind that was never registered.

Parameters:

- `kind`: widget kind identifier.

Returns: the flags, or 0 when the kind is not registered.

### Menu_SetKindHandlerFlags

```c
void Menu_SetKindHandlerFlags(s32 kind, s32 flags);
```

Sets the flags registered for a widget kind.

Behavior:

- Records the flag bits that later lookups report for a widget kind.

Parameters:

- `kind`: widget kind identifier.
- `flags`: flags to store.

### Menu_ReturnToPreviousScreen

```c
void Menu_ReturnToPreviousScreen(void);
```

Switches back to the previous screen when the stack holds more than one.

Behavior:

- Goes back one screen. With only one screen on the stack nothing changes.

### Menu_InvokeKindEventHandler

```c
s32 Menu_InvokeKindEventHandler(void *elementStorage, s32 event, s32 source, s32 parameter, s32 value);
```

Calls the event handler of an element's kind, when one is registered.

Behavior:

- Runs the registered handler for the element's kind and returns its result, or zero when the kind has none.

Parameters:

- `elementStorage`: element receiving the event.
- `event`: event code.
- `source`: first event argument.
- `parameter`: second event argument.
- `value`: third event argument.

Returns: the handler's result, or zero when the kind has none.

### GetMenuScreenOwner

```c
s32 GetMenuScreenOwner(void);
```

Gives the owner id of the screen being dispatched, or of the current screen otherwise.

Behavior:

- Names the screen that owns the event being handled, which is the current screen outside of dispatch.

Returns: the owner id, or -1 when there is no screen.

### Menu_GetPreviousScreenOwner

```c
s32 Menu_GetPreviousScreenOwner(s32 screenOwner);
```

Gives the owner id of a screen below the current one.

Behavior:

- Names the owner of the screen directly beneath the given one on the stack.

Parameters:

- `screenOwner`: how many entries below the previous screen to look.

Returns: the owner id, or -1 when there is no such screen.

### Menu_GetScreenStackDepth

```c
unsigned int Menu_GetScreenStackDepth(void);
```

Returns the number of screens on the screen stack, the current index plus one.

Behavior:

- Counts the screens now stacked, so one means only the base screen is open.

Returns: the stack depth.

### Menu_GetBlockedScreenOwner

```c
unsigned int Menu_GetBlockedScreenOwner(void);
```

Returns the screen that currently holds the input focus.

Behavior:

- Names the screen that receives input exclusively, which stops the screens beneath from reacting.

Returns: the focused screen owner id.

### Menu_GetFocusedElementId

```c
s32 Menu_GetFocusedElementId(void);
```

Gives the identifier of the element focused on the current screen.

Behavior:

- Names the element of the current screen that has focus.

Returns: the element id, or -1 when none is focused.

### Menu_SetScreenDrawOrigin

```c
void Menu_SetScreenDrawOrigin(int x, int y);
```

Stores the origin used when drawing the screen stack.

Behavior:

- Shifts where the whole screen stack is drawn on later frames.

Parameters:

- `x`: origin x.
- `y`: origin y.

### Menu_GetScreenDrawOrigin

```c
void Menu_GetScreenDrawOrigin(s32 *xOut, s32 *yOut);
```

Reads the origin used when drawing the screen stack.

Behavior:

- Reports the offset currently applied when the screen stack is drawn.

Parameters:

- `xOut`: receives origin x.
- `yOut`: receives origin y.

---

## Related

- Uses: [player_join_requests](../../../Include/Common/player_join_requests.md), [widget_texture_retention](../../../Include/Common/widget_texture_retention.md), [Include/Frontend/frontend](../../../Include/Frontend/frontend.md), [Include/Menu/menu](../../../Include/Menu/menu.md), [N64_Eng](../Quag/N64_Eng.md), [SM_SMngr](SM_SMngr.md)
- Used By: none
- Related Blobs: none
