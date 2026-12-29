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

Delivers an event to an element of the current screen; the inline counterpart of Menu_RouteElementEvent.

Behavior:

- Delivers nothing when value is a valid screen number other than the current owner, equals ScreenManager.focus, or no screen is stacked. Otherwise the menu callback runs first with the handled flag cleared; unless it marks the event handled, the screen's primary id goes to SmSmngr_DispatchPrimaryScreenEvent and any other id to DispatchElementEvent. The handled flag is restored.

Parameters:

- `value`: id of the target element or screen.
- `event`: menu event code.
- `source`: first event payload word.
- `amount`: second event payload word.
- `context`: third event payload word.

Returns: the result of the callback or dispatcher that ran; 0 when the event is not delivered.

### Menu_PopScreen

```c
void Menu_PopScreen(void);
```

Pointer hazard: When the last screen (current == 0) is popped with a loaded primary, the owner passed on is read from screens[-1], outside the stack.
Pointer hazard: A slot whose screen was already released (primary == 0) keeps its stream buffer: the storage is not freed here, and a later save into the slot appends after the old bytes.

Removes the top screen from the screen stack and releases what it loaded.

Behavior:

- When the slot holds a loaded screen, calls SmSmngr_DeactivateCurrentScreen with the owner of the slot below, frees the slot's stream buffer and releases the archive entry named by the primary element id. Clears the slot's primary, owner and focus, decrements current and lowers lowIndex to it when needed.

Invariants:

- A screen MUST be stacked (current >= 0) when this is called.

### Menu_DrawScreenStack

```c
void Menu_DrawScreenStack(void);
```

Draws the stacked screens from lowIndex up to the current one, with a draw event before and after.

Behavior:

- Builds the draw arguments from the stored origin and screen size with alpha 255, resets g_menuEventCount, and updates s_menuLastDrawTick. Sends event 3594 with value 0 and the arguments, draws each screen's primary widget tree, resets the text clip and render state, then sends event 3594 with value 1. Both events carry the elapsed ticks as context (0 on the first call). Resets g_menuElementLoadCount.

### Menu_SetFocusedElement

```c
void Menu_SetFocusedElement(s32 id);
```

Pointer hazard: The result of FindMenuElement is dereferenced without a null check.

Moves the current screen's focus to an element and notifies the old and new elements.

Behavior:

- Does nothing when the element's widget kind has no registered handler. Otherwise sends event 16 (focus lost) to the previously focused element, stores the new element as the screen's focus and sends it event 15 (focus gained).

Parameters:

- `id`: resource id of the element to focus; it MUST exist on the current screen.

### Menu_DestroyScreenManager

```c
void Menu_DestroyScreenManager(void);
```

Pointer hazard: Slots below lowIndex are not popped, so any stream buffer still held by them is lost when the screen stack is freed.

Pops the drawn screens, then frees the screen manager and the controller event state.

Behavior:

- Pops every screen from current down to the lowIndex held on entry, with a deactivate pending for each. Sends event 3589 to the menu callback, frees the element cache, screen stack and manager, clears g_screenManager, frees the controller event state and clears the resource initialization flag.

### Menu_SetEventCallback

```c
void Menu_SetEventCallback(MenuEventCallback callback);
```

Installs the callback that sees menu events before the screens do.

Behavior:

- Stores the callback in the screen manager and, when it is not null, calls it at once with event 3588.

Parameters:

- `callback`: callback to install, or 0 to remove it. It MUST call MarkMenuEventHandled to keep an event from the screens.

### Menu_SetPagingEnabled

```c
void Menu_SetPagingEnabled(s32 enabled);
```

Sets or clears bit 0 of the screen manager's paging word.

Behavior:

- Writes ScreenManager.paging; the other bits are kept.

Parameters:

- `enabled`: nonzero sets the bit, 0 clears it.

### Menu_SetScreenOwnerOverride

```c
void Menu_SetScreenOwnerOverride(int screenOwner);
```

Stores a screen owner override value.

Behavior:

- Writes g_menuScreenOwnerOverride. GetMenuScreenOwner does not read it.

Parameters:

- `screenOwner`: value to store.

### Menu_RouteElementEvent

```c
s32 Menu_RouteElementEvent(s32 value, s32 event, s32 source, s32 control, s32 extra);
```

Delivers an event to one element of the current screen, giving the menu callback first refusal.

Behavior:

- Delivers nothing when value is a valid screen number other than the current owner, equals ScreenManager.focus (the owner that was current before the last screen switch), or no screen is stacked. Otherwise the menu callback runs first; unless it marks the event handled, the screen's primary id goes to SmSmngr_DispatchPrimaryScreenEvent and any other id to DispatchElementEvent. The handled flag is restored.

Parameters:

- `value`: id of the target element or screen.
- `event`: menu event code.
- `source`: first event payload word.
- `control`: second event payload word.
- `extra`: third event payload word.

Returns: the result of the callback or dispatcher that ran; 0 when the event is not delivered.

### MarkMenuEventHandled

```c
void MarkMenuEventHandled(void);
```

Marks the event being dispatched as consumed.

Behavior:

- Sets ScreenManager.handled to 1, so the dispatcher that called the current handler runs no later handler for the event.

### Menu_SetElementUserData

```c
void Menu_SetElementUserData(s32 elementId, s32 userData);
```

Pointer hazard: The result of FindMenuElement is not checked for null.

Writes a value into the element's own event handler field.

Behavior:

- Overwrites Element.handler of the element found by id.

Parameters:

- `elementId`: resource id of an element on the current screen.
- `userData`: value to store; DispatchElementEvent calls a nonzero value as a MenuElementHandler, so it MUST be 0 or a handler address.

### Menu_SetKindEventHandler

```c
void Menu_SetKindEventHandler(s32 id, s32 mode, MenuElementHandler handler);
```

Pointer hazard: For an unregistered kind the index stays -1 and the write lands before the handler table, on other screen manager fields (the screens pointer or callback2).

Sets the default or override event handler of a registered widget kind.

Behavior:

- With mode 1 stores the handler as the kind's default and clears its override; with any other mode stores it as the override.

Parameters:

- `id`: widget kind; it MUST already be registered.
- `mode`: 1 for the default handler, any other value for the override.
- `handler`: handler to store.

### FindKindHandler

```c
MenuElementHandler FindKindHandler(s32 id);
```

Finds the event handler of a widget kind, preferring the override over the default.

Behavior:

- Searches the 64 handler entries of the screen manager for the first one with the kind.

Parameters:

- `id`: widget kind.

Returns: the override handler if set, otherwise the default handler; 0 when the kind is not registered.

### Menu_GetElementHandlerFlags

```c
s32 Menu_GetElementHandlerFlags(s32 kind);
```

Reads the flags registered for a widget kind.

Behavior:

- Searches the 64 handler entries for the first one with the kind.

Parameters:

- `kind`: widget kind.

Returns: the entry's flags; 0 when the kind is not registered.

### Menu_SetKindHandlerFlags

```c
void Menu_SetKindHandlerFlags(s32 kind, s32 flags);
```

Sets the flags of a registered widget kind.

Behavior:

- Writes the flags into every one of the 64 handler entries with the kind; an unregistered kind changes nothing.

Parameters:

- `kind`: widget kind.
- `flags`: flag word to store.

### Menu_ReturnToPreviousScreen

```c
void Menu_ReturnToPreviousScreen(void);
```

Switches back to the screen below the current one.

Behavior:

- When more than one screen is stacked, calls SmXlate_SwitchScreen with the owner of the screen below. Otherwise does nothing.

### Menu_InvokeKindEventHandler

```c
s32 Menu_InvokeKindEventHandler(void *elementStorage, s32 event, s32 source, s32 parameter, s32 value);
```

Runs the handler registered for an element's widget kind.

Behavior:

- Looks the handler up with FindKindHandler and calls it. The handled flag is not touched here.

Parameters:

- `elementStorage`: element receiving the event.
- `event`: menu event code.
- `source`: first event payload word.
- `parameter`: second event payload word.
- `value`: third event payload word.

Returns: the handler's result; 0 when the kind has no handler.

### GetMenuScreenOwner

```c
s32 GetMenuScreenOwner(void);
```

Returns the owner of the screen being dispatched to, or of the current screen.

Behavior:

- Returns g_dispatchingScreenOwner while it is not negative, otherwise the owner of the current stack entry.

Returns: the screen number; -1 when no screen is stacked and none is being dispatched to.

### Menu_GetPreviousScreenOwner

```c
s32 Menu_GetPreviousScreenOwner(s32 screenOwner);
```

Returns the owner of a screen below the current one.

Behavior:

- Reads the stack entry at current - 1 - screenOwner.

Parameters:

- `screenOwner`: depth below the current screen: 0 is the screen directly beneath it. MUST NOT be negative.

Returns: that entry's screen number; -1 when the index falls below the bottom of the stack.

### Menu_GetScreenStackDepth

```c
unsigned int Menu_GetScreenStackDepth(void);
```

Returns the number of screens on the screen stack.

Behavior:

- Reads ScreenManager.current.

Returns: current + 1; 0 when no screen is stacked.

### Menu_GetBlockedScreenOwner

```c
unsigned int Menu_GetBlockedScreenOwner(void);
```

Returns the screen number whose events are currently dropped.

Behavior:

- Reads ScreenManager.focus, which SmXlate_SwitchScreen sets to the owner that was current before the switch.

Returns: that screen number; -1 when no switch has set it.

### Menu_GetFocusedElementId

```c
s32 Menu_GetFocusedElementId(void);
```

Returns the id of the element focused on the current screen.

Behavior:

- Reads the focus of the current stack entry. A screen MUST be stacked.

Returns: the element id; -1 when nothing is focused.

### Menu_SetScreenDrawOrigin

```c
void Menu_SetScreenDrawOrigin(int x, int y);
```

Stores the origin at which the screen stack is drawn.

Behavior:

- Writes ScreenManager.eventArgument0 and eventArgument1, used by Menu_DrawScreenStack.

Parameters:

- `x`: origin x.
- `y`: origin y.

### Menu_GetScreenDrawOrigin

```c
void Menu_GetScreenDrawOrigin(s32 *xOut, s32 *yOut);
```

Reads the origin at which the screen stack is drawn.

Behavior:

- Copies ScreenManager.eventArgument0 and eventArgument1 to the outputs.

Parameters:

- `xOut`: receives the origin x.
- `yOut`: receives the origin y.

---

## Related

- Uses: [player_join_requests](../../../Include/Common/player_join_requests.md), [widget_tree](../../../Include/Common/widget_tree.md), [Include/Frontend/frontend](../../../Include/Frontend/frontend.md), [text_render](../../../Include/Frontend/text_render.md), [N64_Eng](../Quag/N64_Eng.md), [SM_SMngr](SM_SMngr.md), [Source/menu](../../menu.md)
- Used By: none
- Related Blobs: none
