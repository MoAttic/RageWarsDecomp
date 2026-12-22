<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../stream.md) | [Up](../../../../Home.md) | [Next](../../Tsmos/TSMOS.md)

# math_controller_events

Source: `Source/Ui/Smos/Controller/math_controller_events.c`

## Data

None.

## Functions

### ControllerButtonIsHeld

```c
static inline s32 ControllerButtonIsHeld(s16 device, s16 control);
```

No docblock yet.

### ControllerButtonSetHeld

```c
static inline void ControllerButtonSetHeld(s16 device, s16 control, s16 pressed);
```

No docblock yet.

### DispatchControllerButtonEvent

```c
void DispatchControllerButtonEvent(input_event *event);
```

No docblock yet.

### Controller_FindAxisState

```c
static inline ControllerAxisState *Controller_FindAxisState(s32 device, s16 control);
```

No docblock yet.

### DispatchControllerAxisEvents

```c
void DispatchControllerAxisEvents(input_event *event);
```

No docblock yet.

### Controller_DispatchControllerEvent

```c
void Controller_DispatchControllerEvent(input_event *event);
```

No docblock yet.

### Controller_DispatchControllerProfileChanges

```c
void Controller_DispatchControllerProfileChanges(char *controllerProfile);
```

Dispatch the first controller-button edge since the previous sample.

Parameters:

- `controllerProfile`: Per-controller input context: its port identifier is carried by emitted events, it holds the current and previous button bitfields and the current analog-stick X and Y samples. The analog-stick sample is posted first through Controller_SendControllerStickEvent. If the digital button bitfields differ, the masks are then tested in priority order. The first 0-to-1 transition calls Controller_SendControllerButtonEvent(port, event, 1) for a press, while the first 1-to-0 transition calls it with 0 for a release; the function returns after dispatching that one digital edge. Button event map: Start 0x1000 -> 13; A 0x8000 -> 11; B 0x4000 -> 12; L 0x0020 -> 9; R 0x0010 -> 8; Z 0x2000 -> 10; D-Up 0x0800 -> 4; D-Left 0x0200 -> 6; D-Right 0x0100 -> 7; D-Down 0x0400 -> 5; C-Up 0x0008 -> 0; C-Left 0x0002 -> 2; C-Right 0x0001 -> 3; C-Down 0x0004 -> 1. Game role: Converts raw controller state into the press/release events used by firing, jumping, weapon switching, menu navigation, and pausing.

### Controller_SetControllerEventFilter

```c
void Controller_SetControllerEventFilter(s32 (*filter)(void));
```

No docblock yet.

### Controller_ClearControllerFlags

```c
void Controller_ClearControllerFlags(void);
```

No docblock yet.

### Controller_AllocateControllerContext

```c
void Controller_AllocateControllerContext(void);
```

No docblock yet.

### Controller_FreeControllerContext

```c
void Controller_FreeControllerContext(void);
```

No docblock yet.

### Controller_SendControllerButtonEvent

```c
void Controller_SendControllerButtonEvent(s16 device, s16 control, s32 pressed);
```

No docblock yet.

### Controller_SendControllerStickEvent

```c
void Controller_SendControllerStickEvent(s16 device, s32 stickX, s32 stickY);
```

No docblock yet.

---

## Related

- Uses: [menu_screen_elements](../../../../Include/Common/menu_screen_elements.md), [Include/Menu/menu](../../../../Include/Menu/menu.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
