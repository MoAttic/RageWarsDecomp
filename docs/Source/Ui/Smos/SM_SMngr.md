<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Quag/N64_Eng.md) | [Up](../../../Home.md) | [Next](SM_Xlate.md)

# SM_SMngr

Source: `Include/Ui/Smos/SM_SMngr.h`, `Source/Ui/Smos/SM_SMngr.c`

## Data

### struct MenuDrawClockTail

```c
struct MenuDrawClockTail
```

Trailing words of the screen manager data.

Behavior:

- Reserves the bytes that follow the draw clock in the screen manager so its data keeps its original layout. No code reads them.

## Functions

### MoveMenuFocus

```c
void MoveMenuFocus(s32 direction);
```

Moves the focus of the current screen to the nearest enabled linked widget in the given direction.

Behavior:

- Shifts focus on the current screen to the nearest enabled widget that lies in the requested direction.

Parameters:

- `direction`: event code 5 to 8 selecting which link to follow.

### eventCategory

```c
static inline s32 eventCategory(u32 event);
```

Classifies an event code into category 0 to 3 by its numeric range.

Parameters:

- `event`: event code.

Returns: the category.

### defaultElementEvent

```c
static inline s32 defaultElementEvent(Element *element, s32 event, s32 argument);
```

Runs the default action for an unhandled element event: focus moves, link following, going back, or setting the highlight flag.

Parameters:

- `element`: element receiving the event.
- `event`: event code.
- `argument`: event argument.

Returns: always zero.

### DispatchElementEvent

```c
s32 DispatchElementEvent(s32 id, s32 event, s32 value, s32 argument, s32 context);
```

Sends an event to a menu element through its kind handler and the owner screen, restoring the handled flag, and runs the default action when nothing handles it.

Behavior:

- Delivers an event to one element through its kind handler and its owning screen, falling back to the default action when nothing consumes it.

Parameters:

- `id`: element identifier, or -1 to target the screen owner.
- `event`: event code.
- `value`: first event argument.
- `argument`: second event argument.
- `context`: third event argument.

Returns: the handler's result.

### Menu_GetDispatchCategory

```c
static inline s32 Menu_GetDispatchCategory(u32 code);
```

Classifies an event code into category 0 to 3 by its numeric range.

Parameters:

- `code`: event code.

Returns: the category.

### Menu_DispatchDefaultEvent

```c
static inline s32 Menu_DispatchDefaultEvent(Element *element, s32 event, s32 argument);
```

Runs the default action for an unhandled screen event: focus moves, link following, going back, or setting the highlight flag.

Parameters:

- `element`: primary element of the screen.
- `event`: event code.
- `argument`: event argument.

Returns: always zero.

### Menu_DispatchChildEvents

```c
static inline void Menu_DispatchChildEvents(Element *element, s32 event, s32 value, s32 argument, s32 context);
```

Sends an event to the left and then the right child trees of an element, restoring the handled flag.

Parameters:

- `element`: element whose children receive the event.
- `event`: event code.
- `value`: first event argument.
- `argument`: second event argument.
- `context`: third event argument.

### DispatchCurrentScreenEvent

```c
s32 DispatchCurrentScreenEvent(s32 recurse, s32 event, s32 value, s32 argument, s32 context);
```

Sends an event through the menu callback, the current screen's primary element and optionally its child trees, then the default actions when nothing handles it.

Behavior:

- Delivers an event to the current screen through the menu callback, its primary element and optionally its child trees, then the default actions if unhandled.

Parameters:

- `recurse`: nonzero also sends it to the child trees.
- `event`: event code.
- `value`: first event argument.
- `argument`: second event argument.
- `context`: third event argument.

Returns: the last handler's result.

### DispatchScreenRangeEvent

```c
s32 DispatchScreenRangeEvent(s32 recurse, s32 event, s32 value, void *argument, s32 context);
```

Sends an event to every screen from the lowest to the current one: the menu callback first, then each screen's primary handler, child trees and default actions.

Behavior:

- Delivers an event to every stacked screen from the bottom up to the current one, so each layer gets a chance to react.

Parameters:

- `recurse`: nonzero also sends it to the child trees.
- `event`: event code.
- `value`: first event argument.
- `argument`: second event argument.
- `context`: third event argument.

Returns: the last handler's result.

### menuCategory

```c
static inline s32 menuCategory(s32 event);
```

Classifies an event code into category 0 to 3 by its numeric range.

Parameters:

- `event`: event code.

Returns: the category.

### SmSmngr_DispatchPrimaryScreenEvent

```c
s32 SmSmngr_DispatchPrimaryScreenEvent(s32 event,s32 value,s32 amount,s32 context);
```

Routes an event by category: to the focused element, to every screen in range, or to the primary handler with default actions, restoring the handled flag.

Behavior:

- Sends a menu event to the right place for its category, which is the focused element, the whole screen stack or the primary screen handler.

Parameters:

- `event`: event code.
- `value`: first event argument.
- `amount`: second event argument.
- `context`: third event argument.

Returns: the handler's result.

### SmSmngr_InitializeCurrentScreen

```c
void SmSmngr_InitializeCurrentScreen(void);
```

Prepares the current screen: runs the screen callback, sends the setup events and frees its stream buffer after the load event.

Behavior:

- Brings the current screen to life by running its setup callback and events, and frees its load stream afterwards.

### SmSmngr_DeactivateCurrentScreen

```c
int SmSmngr_DeactivateCurrentScreen(int screenOwner);
```

When a screen change is pending, sends the deactivate event through the callback and the current screen, then clears the pending flag.

Behavior:

- Tells the current screen it is being left when a screen change is pending, and does nothing otherwise.

Parameters:

- `screenOwner`: owner id passed as the event value.

Returns: always 1.

### SmSmngr_InitializeScreenManager

```c
void SmSmngr_InitializeScreenManager(s32 screenCount, s32 value);
```

Allocates and clears the screen manager, its handler table, element cache and screen stack, and registers the handlers for kinds 9 and 11.

Behavior:

- Creates an empty screen manager with room for the requested screens and its built in widget kinds registered.

Parameters:

- `screenCount`: number of screen stack entries.
- `value`: callback stored as the second manager callback.

### FindMenuElement

```c
Element *FindMenuElement(s32 id);
```

Finds an element by id in the current screen, using the element cache and adding new lookups to it.

Behavior:

- Finds an element of the current screen by its identifier. Repeat lookups are served from a cache.

Parameters:

- `id`: element identifier.

Returns: the element, or 0 when it is not found.

### SmSmngr_RegisterElementHandlers

```c
void SmSmngr_RegisterElementHandlers(s32 id, MenuElementHandler eventHandler, MenuDrawHandler draw_handler, s32 flags);
```

Registers a widget handler pair under an identifier, reusing its slot or the first free one, or clears that slot when no handler is given.

Behavior:

- Binds an event handler and a draw handler to a widget kind. Passing no handler removes the binding.

Parameters:

- `id`: widget kind identifier.
- `eventHandler`: event handler, or 0 to clear the slot.
- `draw_handler`: draw handler.
- `flags`: handler flags.

---

## Related

- Uses: [menu_screen_elements](../../../Include/Common/menu_screen_elements.md), [widget_texture_retention](../../../Include/Common/widget_texture_retention.md), [shared_widgetide](../../../Include/Math/shared_widgetide.md), [Include/Menu/menu](../../../Include/Menu/menu.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md), [N64_Eng](../Quag/N64_Eng.md)
- Used By: [control](../../Engine/control.md), [SM_Xlate](SM_Xlate.md), [Source/Ui/Smos/menu](menu.md)
- Related Blobs: none
