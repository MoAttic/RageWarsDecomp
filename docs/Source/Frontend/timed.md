<!-- cakeunbake:generated, do not edit by hand -->

[Prev](stats.md) | [Up](../../Home.md) | [Next](timed_transition.md)

# timed

Source: `Source/Frontend/timed.c`

## Data

None.

## Functions

### Frontend_ResumeMatchOnInput

```c
s32 Frontend_ResumeMatchOnInput(void *first, void *second, u32 event, s32 value);
```

No docblock yet.

### Frontend_ConsumePauseMenuEvent

```c
s32 Frontend_ConsumePauseMenuEvent(void);
```

No docblock yet.

### Frontend_ActivatePauseMenuAction

```c
s32 Frontend_ActivatePauseMenuAction(void);
```

No docblock yet.

### Frontend_DispatchPauseMenuEvent

```c
s32 Frontend_DispatchPauseMenuEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

No docblock yet.

### Frontend_CreatePauseConfirmation

```c
s32 Frontend_CreatePauseConfirmation(struct Pair14 *window);
```

No docblock yet.

### Timed_DestroyPauseConfirmation

```c
s32 Timed_DestroyPauseConfirmation(void);
```

No docblock yet.

### Timed_SetConfirmationInputMode

```c
s32 Timed_SetConfirmationInputMode(void);
```

No docblock yet.

### Timed_FinishPauseConfirmationTransition

```c
s32 Timed_FinishPauseConfirmationTransition(s32 element, s32 eventId, s32 event);
```

No docblock yet.

### Frontend_ReturnConfirmationEventZero

```c
s32 Frontend_ReturnConfirmationEventZero(void);
```

No docblock yet.

### Frontend_ConsumeConfirmationEvent

```c
s32 Frontend_ConsumeConfirmationEvent(void);
```

No docblock yet.

### Timed_UpdateTimedScreen

```c
s32 Timed_UpdateTimedScreen(void);
```

No docblock yet.

### Frontend_DispatchConfirmationEvent

```c
s32 Frontend_DispatchConfirmationEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

No docblock yet.

### Frontend_CreateTimedMenu

```c
s32 Frontend_CreateTimedMenu(struct Pair14 *window);
```

No docblock yet.

---

## Related

- Uses: [game_session](../../Include/Common/game_session.md), [Include/Menu/menu](../../Include/Menu/menu.md), [menuimage](menuimage.md), [TSMOS](../Ui/Tsmos/TSMOS.md)
- Used By: none
- Related Blobs: none
