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

Moves focus from the focused widget along one directional link chain to the first widget that is not disabled.

Behavior:

- Does nothing unless a widget is focused and has flag 0x10. Follows the chain of links in the direction, skipping widgets with flag 0x100, and focuses the first other one with Menu_SetFocusedElement. Focus stays put when the chain ends first.

Parameters:

- `direction`: event code 5, 6, 7 or 8, following links[0] (up), links[1] (down), links[2] (left) or links[3] (right); other values do nothing.

### eventCategory

```c
static inline s32 eventCategory(u32 event);
```

Classifies an event code by numeric range.

Behavior:

- Pure function.

Parameters:

- `event`: event code.

Returns: 1 for 4096..8191, 2 for 3584..4095, 3 for 16384..32767, otherwise 0 (input and element events).

### defaultElementEvent

```c
static inline s32 defaultElementEvent(Element *element, s32 event, s32 argument);
```

Performs the default action of an element event that no handler consumed.

Behavior:

- Only category 0 events act. 5 to 8 move focus when argument is 1. 1 on an element with flag 0x10 and a linked screen marks the event handled and switches to it. 2 returns to the previous screen. 15 sets and 16 clears widget flag 0x40.

Parameters:

- `element`: element receiving the event.
- `event`: event code.
- `argument`: second event payload word; for direction events 1 requests a focus move.

Returns: always 0.

### DispatchElementEvent

```c
s32 DispatchElementEvent(s32 id, s32 event, s32 value, s32 argument, s32 context);
```

Delivers an event to one element of the current screen through the screen, element and kind handlers.

Behavior:

- Counts every event except 3593 in g_menuEventCount. For an element whose kind has no handler only the default action runs. Otherwise, stopping as soon as one marks the event handled: the screen handler with the element, the screen handler with the screen element (not for events 3584..4095), the element's own handler, the kind handler, then the default action. With id -1 only the screen handler and the default action run, on the screen element. The handled flag is restored.

Parameters:

- `id`: element resource id, or -1 to target the screen element.
- `event`: event code.
- `value`: first event payload word.
- `argument`: second event payload word.
- `context`: third event payload word.

Returns: the result of the handler that marked the event handled; 0 otherwise, or when the element is not found.

Note: The screen handler is called twice for most events that it does not consume.

### Menu_GetDispatchCategory

```c
static inline s32 Menu_GetDispatchCategory(u32 code);
```

Classifies an event code by numeric range.

Behavior:

- Pure function.

Parameters:

- `code`: event code.

Returns: 1 for 4096..8191, 2 for 3584..4095, 3 for 16384..32767, otherwise 0.

### Menu_DispatchDefaultEvent

```c
static inline s32 Menu_DispatchDefaultEvent(Element *element, s32 event, s32 argument);
```

Performs the default action of a screen event that no handler consumed.

Behavior:

- Only category 0 events act. 5 to 8 move focus when argument is 1. 1 on an element with flag 0x10 and a linked screen marks the event handled and switches to it. 2 returns to the previous screen. 15 sets and 16 clears widget flag 0x40.

Parameters:

- `element`: primary element of the screen.
- `event`: event code.
- `argument`: second event payload word; for direction events 1 requests a focus move.

Returns: always 0.

### Menu_DispatchChildEvents

```c
static inline void Menu_DispatchChildEvents(Element *element, s32 event, s32 value, s32 argument, s32 context);
```

Sends an event to the left and then the right child tree of a screen element.

Behavior:

- Clears the handled flag, walks the left tree and, if the flag is still clear, the right tree with Smos_DispatchDescendantScreenEvent, then restores the flag. Does nothing for a null element.

Parameters:

- `element`: element whose child trees receive the event, or 0.
- `event`: event code.
- `value`: first event payload word.
- `argument`: second event payload word.
- `context`: third event payload word.

### DispatchCurrentScreenEvent

```c
s32 DispatchCurrentScreenEvent(s32 recurse, s32 event, s32 value, s32 argument, s32 context);
```

Sends an event to the current screen: menu callback, screen handler, optional child trees, then the default action.

Behavior:

- Stops after the callback or screen handler when it marks the event handled. The handled flag is restored around each stage. A screen MUST be stacked.

Parameters:

- `recurse`: nonzero also sends the event to the child trees.
- `event`: event code.
- `value`: first event payload word.
- `argument`: second event payload word.
- `context`: third event payload word.

Returns: the result of the callback or screen handler that marked the event handled; 0 otherwise.

Note: The child dispatch restores the handled flag before returning, so the test that follows it never succeeds and the default action runs even when a child consumed the event.

### DispatchScreenRangeEvent

```c
s32 DispatchScreenRangeEvent(s32 recurse, s32 event, s32 value, void *argument, s32 context);
```

Sends an event to every screen from lowIndex up to the current one.

Behavior:

- The menu callback runs first. Then for each screen: its handler, its child trees when recurse is set (with g_dispatchingScreenOwner naming that screen, reset to -1 after), and the default action. A callback or screen handler that marks the event handled ends the whole dispatch. For events 3585 and 3586 each screen receives the address of its own stream buffer as value. The stack bounds are read once, before the loop.

Parameters:

- `recurse`: nonzero also sends the event to the child trees.
- `event`: event code.
- `value`: first event payload word; replaced per screen for events 3585 and 3586.
- `argument`: second event payload word.
- `context`: third event payload word.

Returns: the result of the handler that marked the event handled; otherwise 0, or the callback's result when the range is empty.

Note: A handled mark made inside the child trees is restored before it is tested and does not end the dispatch.

### menuCategory

```c
static inline s32 menuCategory(s32 event);
```

Classifies an event code by numeric range.

Behavior:

- Pure function.

Parameters:

- `event`: event code, compared as unsigned.

Returns: 1 for 4096..8191, 2 for 3584..4095, 3 for 16384..32767, otherwise 0.

### SmSmngr_DispatchPrimaryScreenEvent

```c
s32 SmSmngr_DispatchPrimaryScreenEvent(s32 event,s32 value,s32 amount,s32 context);
```

Routes an event addressed to the current screen according to its category.

Behavior:

- Category 0 goes to the focused element (or the screen element) through DispatchElementEvent. Category 2 goes to every screen from lowIndex to current with their child trees; event 3592 first replaces value with the ticks elapsed since the last one, amount with the current tick, and stores that tick in ScreenManager.frames. Categories 1 and 3 go only to the current screen's handler, with no default action. The handled flag is restored.

Parameters:

- `event`: event code.
- `value`: first event payload word.
- `amount`: second event payload word.
- `context`: third event payload word.

Returns: the element dispatch result for category 0; 0 for category 2; for categories 1 and 3 the screen handler's result when it marked the event handled, otherwise 0.

### SmSmngr_InitializeCurrentScreen

```c
void SmSmngr_InitializeCurrentScreen(void);
```

Attaches the current screen's handler and sends its load, ready and restore events.

Behavior:

- Asks callback2 (when set) for the screen's handler and stores it in the primary element. Sends events 3590 and 3591, rewinds the slot's stream buffer, sends event 3586 with the buffer as value, then frees the buffer. All events include the child trees.

### SmSmngr_DeactivateCurrentScreen

```c
int SmSmngr_DeactivateCurrentScreen(int screenOwner);
```

Tells the current screen it is being left, when a deactivate is pending.

Behavior:

- When a screen is stacked and screenChangePending is set: sends event 16 to the focused element, waits for resource loads, sends event 3587 to the menu callback and, unless it marks it handled, to the current screen and its child trees, then clears screenChangePending.

Parameters:

- `screenOwner`: screen number passed as the value of event 3587.

Returns: always 1.

### SmSmngr_InitializeScreenManager

```c
void SmSmngr_InitializeScreenManager(s32 screenCount, s32 value);
```

Pointer hazard: No allocation is checked for failure.

Creates an empty screen manager and registers the built in widget kinds.

Behavior:

- Resets the resource state and clip bounds, allocates the controller event state, then allocates and clears the manager (1348 bytes), its element cache (900 bytes) and a screen stack of screenCount entries. Sets the control repeat limit to 4000, current and focus to -1, paging to 1, records the current tick and registers widget kinds 9 and 11.

Parameters:

- `screenCount`: number of screen stack entries.
- `value`: address of the function that returns the handler of a screen number, stored as callback2.

### FindMenuElement

```c
Element *FindMenuElement(s32 id);
```

Finds an element of the current screen by resource id, through a cache of earlier lookups.

Behavior:

- Returns a cached object when its screen tree and id match and it still carries the id. Otherwise searches the tree, updates the lookup counters g_menuElementLoadCount and g_menuElementLoadPeak, and appends the result (even a null one) while the cache holds fewer than 75 entries.

Parameters:

- `id`: element resource id; only the low 16 bits are used for the tree search.

Returns: the element; 0 when the screen has none with the id.

### SmSmngr_RegisterElementHandlers

```c
void SmSmngr_RegisterElementHandlers(s32 id, MenuElementHandler eventHandler, MenuDrawHandler draw_handler, s32 flags);
```

Pointer hazard: When all 64 entries hold other kinds the index stays -1 and the write lands before the handler table.

Registers or removes the event and draw handlers of a widget kind.

Behavior:

- Uses the entry that already holds the kind, else the first free one. With an event handler it stores the kind, both handlers and the flags and clears the override. With none it frees the entry and leaves its flags.

Parameters:

- `id`: widget kind.
- `eventHandler`: default event handler, or 0 to remove the kind.
- `draw_handler`: draw handler.
- `flags`: handler flags, read back by Menu_GetElementHandlerFlags.

---

## Related

- Uses: [menu_screen_elements](../../../Include/Common/menu_screen_elements.md), [widget_texture_retention](../../../Include/Common/widget_texture_retention.md), [shared_widgetide](../../../Include/Math/shared_widgetide.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md), [N64_Eng](../Quag/N64_Eng.md), [Source/menu](../../menu.md)
- Used By: [control](../../Engine/control.md), [SM_Xlate](SM_Xlate.md), [Source/Ui/Smos/menu](menu.md)
- Related Blobs: none
