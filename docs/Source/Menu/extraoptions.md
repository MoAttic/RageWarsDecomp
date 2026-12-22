<!-- cakeunbake:generated, do not edit by hand -->

[Prev](encoded.md) | [Up](../../Home.md) | [Next](floatconvert.md)

# extraoptions

Source: `Source/Menu/extraoptions.c`

## Data

None.

## Functions

### Menu_ApplyExtraOptionFlags

```c
void Menu_ApplyExtraOptionFlags(void);
```

Copies the four extra option button selections into the game flag bits.

### Menu_RefreshExtraOptionLocks

```c
void Menu_RefreshExtraOptionLocks(void);
```

Locks every extra option tier, then unlocks the tiers the player's earned achievement total reaches.

### Menu_OpenOptionsKeypad

```c
void Menu_OpenOptionsKeypad(void);
```

No docblock yet.

### Menu_AdvanceTextRows

```c
void Menu_AdvanceTextRows(void);
```

No docblock yet.

### Menu_OpenRuleToggleScreen

```c
s32 Menu_OpenRuleToggleScreen(void *window);
```

No docblock yet.

### Menu_ShowExtraOptionsPanel

```c
void Menu_ShowExtraOptionsPanel(void);
```

No docblock yet.

### Menu_ScrollOptionsKeypad

```c
void Menu_ScrollOptionsKeypad(void);
```

No docblock yet.

### Menu_DestroyExtraOptionsMenu

```c
s32 Menu_DestroyExtraOptionsMenu(void);
```

No docblock yet.

### Menu_UpdateExtraOptionsMenu

```c
s32 Menu_UpdateExtraOptionsMenu(void);
```

No docblock yet.

### Menu_HandleEuxExtraOptionsChoice

```c
s32 Menu_HandleEuxExtraOptionsChoice(void);
```

No docblock yet.

### Menu_HandleGermanExtraOptionsChoice

```c
s32 Menu_HandleGermanExtraOptionsChoice(void);
```

No docblock yet.

### Menu_HandleExtraOptionsChoice

```c
s32 Menu_HandleExtraOptionsChoice(void);
```

Handles a choice on the extra options screen: opens the panel when closed, otherwise confirms the option flags or opens the cheat code keypad.

Returns: Always 0.

### Menu_ConfirmExtraOptions

```c
s32 Menu_ConfirmExtraOptions(void);
```

No docblock yet.

### Menu_DispatchExtraOptionsEvent

```c
s32 Menu_DispatchExtraOptionsEvent(void *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

No docblock yet.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [pakqueuestate](../../Include/Common/pakqueuestate.md), [Include/Menu/menu](../../Include/Menu/menu.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [state](../../Include/Menu/state.md), [teammenu](../../Include/Menu/teammenu.md)
- Used By: none
- Related Blobs: none
