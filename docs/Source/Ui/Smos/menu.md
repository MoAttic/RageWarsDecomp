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

No docblock yet.

### Menu_PopScreen

```c
void Menu_PopScreen(void);
```

No docblock yet.

### Menu_DrawScreenStack

```c
void Menu_DrawScreenStack(void);
```

No docblock yet.

### Menu_SetFocusedElement

```c
void Menu_SetFocusedElement(s32 id);
```

No docblock yet.

### Menu_DestroyScreenManager

```c
void Menu_DestroyScreenManager(void);
```

No docblock yet.

### Menu_SetEventCallback

```c
void Menu_SetEventCallback(MenuEventCallback callback);
```

No docblock yet.

### Menu_SetPagingEnabled

```c
void Menu_SetPagingEnabled(s32 enabled);
```

No docblock yet.

### Menu_SetScreenOwnerOverride

```c
void Menu_SetScreenOwnerOverride(int screenOwner);
```

No docblock yet.

### Menu_RouteElementEvent

```c
s32 Menu_RouteElementEvent(s32 value, s32 event, s32 source, s32 control, s32 extra);
```

No docblock yet.

### MarkMenuEventHandled

```c
void MarkMenuEventHandled(void);
```

No docblock yet.

### Menu_SetElementUserData

```c
void Menu_SetElementUserData(s32 elementId, s32 userData);
```

No docblock yet.

### Menu_SetKindEventHandler

```c
void Menu_SetKindEventHandler(s32 id, s32 mode, MenuElementHandler handler);
```

No docblock yet.

### FindKindHandler

```c
MenuElementHandler FindKindHandler(s32 id);
```

No docblock yet.

### Menu_GetElementHandlerFlags

```c
s32 Menu_GetElementHandlerFlags(s32 kind);
```

No docblock yet.

### Menu_SetKindHandlerFlags

```c
void Menu_SetKindHandlerFlags(s32 kind, s32 flags);
```

No docblock yet.

### Menu_ReturnToPreviousScreen

```c
void Menu_ReturnToPreviousScreen(void);
```

No docblock yet.

### Menu_InvokeKindEventHandler

```c
s32 Menu_InvokeKindEventHandler(void *elementStorage, s32 event, s32 source, s32 parameter, s32 value);
```

No docblock yet.

### GetMenuScreenOwner

```c
s32 GetMenuScreenOwner(void);
```

No docblock yet.

### Menu_GetPreviousScreenOwner

```c
s32 Menu_GetPreviousScreenOwner(s32 screenOwner);
```

No docblock yet.

### Menu_GetScreenStackDepth

```c
unsigned int Menu_GetScreenStackDepth(void);
```

Return the number of screens on the screen stack (the current index plus one).

### Menu_GetBlockedScreenOwner

```c
unsigned int Menu_GetBlockedScreenOwner(void);
```

Return the screen that currently holds the input focus.

### Menu_GetFocusedElementId

```c
s32 Menu_GetFocusedElementId(void);
```

No docblock yet.

### Menu_SetScreenDrawOrigin

```c
void Menu_SetScreenDrawOrigin(int x, int y);
```

No docblock yet.

### Menu_GetScreenDrawOrigin

```c
void Menu_GetScreenDrawOrigin(s32 *xOut, s32 *yOut);
```

No docblock yet.

---

## Related

- Uses: [player_join_requests](../../../Include/Common/player_join_requests.md), [widget_texture_retention](../../../Include/Common/widget_texture_retention.md), [Include/Frontend/frontend](../../../Include/Frontend/frontend.md), [Include/Menu/menu](../../../Include/Menu/menu.md), [N64_Eng](../Quag/N64_Eng.md), [SM_SMngr](SM_SMngr.md)
- Used By: none
- Related Blobs: none
