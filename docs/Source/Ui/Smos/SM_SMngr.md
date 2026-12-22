<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Quag/N64_Eng.md) | [Up](../../../Home.md) | [Next](SM_Xlate.md)

# SM_SMngr

Source: `Include/Ui/Smos/SM_SMngr.h`, `Source/Ui/Smos/SM_SMngr.c`

## Data

### struct MenuDrawClockTail

```c
struct MenuDrawClockTail
```

No docblock yet.

## Functions

### MoveMenuFocus

```c
void MoveMenuFocus(s32 direction);
```

No docblock yet.

### eventCategory

```c
static inline s32 eventCategory(u32 event);
```

No docblock yet.

### defaultElementEvent

```c
static inline s32 defaultElementEvent(Element *element, s32 event, s32 argument);
```

No docblock yet.

### DispatchElementEvent

```c
s32 DispatchElementEvent(s32 id, s32 event, s32 value, s32 argument, s32 context);
```

No docblock yet.

### Menu_GetDispatchCategory

```c
static inline s32 Menu_GetDispatchCategory(u32 code);
```

No docblock yet.

### Menu_DispatchDefaultEvent

```c
static inline s32 Menu_DispatchDefaultEvent(Element *element, s32 event, s32 argument);
```

No docblock yet.

### Menu_DispatchChildEvents

```c
static inline void Menu_DispatchChildEvents(Element *element, s32 event, s32 value, s32 argument, s32 context);
```

No docblock yet.

### DispatchCurrentScreenEvent

```c
s32 DispatchCurrentScreenEvent(s32 recurse, s32 event, s32 value, s32 argument, s32 context);
```

No docblock yet.

### DispatchScreenRangeEvent

```c
s32 DispatchScreenRangeEvent(s32 recurse, s32 event, s32 value, void *argument, s32 context);
```

No docblock yet.

### menuCategory

```c
static inline s32 menuCategory(s32 event);
```

No docblock yet.

### SmSmngr_DispatchPrimaryScreenEvent

```c
s32 SmSmngr_DispatchPrimaryScreenEvent(s32 event,s32 value,s32 amount,s32 context);
```

No docblock yet.

### SmSmngr_InitializeCurrentScreen

```c
void SmSmngr_InitializeCurrentScreen(void);
```

No docblock yet.

### SmSmngr_DeactivateCurrentScreen

```c
int SmSmngr_DeactivateCurrentScreen(int screenOwner);
```

No docblock yet.

### SmSmngr_InitializeScreenManager

```c
void SmSmngr_InitializeScreenManager(s32 screenCount, s32 value);
```

No docblock yet.

### FindMenuElement

```c
Element *FindMenuElement(s32 id);
```

No docblock yet.

### SmSmngr_RegisterElementHandlers

```c
void SmSmngr_RegisterElementHandlers(s32 id, MenuElementHandler eventHandler, MenuDrawHandler draw_handler, s32 flags);
```

No docblock yet.

---

## Related

- Uses: [menu_screen_elements](../../../Include/Common/menu_screen_elements.md), [widget_texture_retention](../../../Include/Common/widget_texture_retention.md), [shared_widgetide](../../../Include/Math/shared_widgetide.md), [Include/Menu/menu](../../../Include/Menu/menu.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md), [N64_Eng](../Quag/N64_Eng.md)
- Used By: [control](../../Engine/control.md), [SM_Xlate](SM_Xlate.md), [Source/Ui/Smos/menu](menu.md)
- Related Blobs: none
