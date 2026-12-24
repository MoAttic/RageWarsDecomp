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

Tests the held bit of a button on a device.

Behavior:

- Reads one bit of the four flag bytes of the device.

Parameters:

- `device`: device index, 0 to 15.
- `control`: button index, 0 to 31.

Returns: nonzero when the button is recorded as held.

### ControllerButtonSetHeld

```c
static inline void ControllerButtonSetHeld(s16 device, s16 control, s16 pressed);
```

Records whether a button on a device is held.

Behavior:

- Sets the button's held bit when pressed is 1 and clears it otherwise.

Parameters:

- `device`: device index, 0 to 15.
- `control`: button index, 0 to 31.
- `pressed`: 1 for a press, any other value for a release.

### DispatchControllerButtonEvent

```c
void DispatchControllerButtonEvent(input_event *event);
```

Turns a button press or release into the menu events of the current screen.

Behavior:

- On a first press, button 11 (A) sends event 1 and button 12 (B) sends event 2. Buttons 4 to 7 (D-pad up, down, left, right) send events 5 to 8 with amount 0 on each press event, preceded by one with amount 1 on a first press. Every button then sends 10 on a first press and 9 on each press, or 11 on release, and its held bit is updated. The payload is source and device packed into one word.

Parameters:

- `event`: button event; control -1 is ignored.

### Controller_FindAxisState

```c
static inline ControllerAxisState *Controller_FindAxisState(s32 device, s16 control);
```

Returns the stored axis state of an axis group on a device.

Behavior:

- Computes the address only.

Parameters:

- `device`: device index, 0 to 15.
- `control`: axis group index, 0 to 15.

Returns: pointer into the controller event state.

### DispatchControllerAxisEvents

```c
void DispatchControllerAxisEvents(input_event *event);
```

Records an axis event and sends direction events for the axes that changed.

Behavior:

- Stores the new position of axis group control - 352. A rising or falling y sends event 5 or 6, x sends 8 or 7, to the current screen. The event's amount is 1 only when this change crossed the repeat threshold (positive or negative) and its context is the new axis value. The old x and y are then brought up to date.

Parameters:

- `event`: axis event; kind 2 updates x only, 3 x and y, 4 x, y and z. control MUST be 352 to 367.

Note: Events are sent on every change of value; only those with amount 1 move menu focus.

### Controller_DispatchControllerEvent

```c
void Controller_DispatchControllerEvent(input_event *event);
```

Routes a raw controller event by kind, unless the installed filter consumes it.

Behavior:

- Returns at once when the filter returns 1. Kind 0 sends menu event 17. Kind 1 (button) and kinds 2 to 4 (axis) are handled only for source 4, which is rewritten to 3 before the button or axis dispatcher runs. Other events are ignored.

Parameters:

- `event`: event to dispatch; its source field is modified for button and axis events.

### Controller_DispatchControllerProfileChanges

```c
void Controller_DispatchControllerProfileChanges(char *controllerProfile);
```

Posts a controller's stick position and the first button change since the previous frame.

Behavior:

- Always sends a stick event. Then tests the buttons in the order Start, A, B, L, R, Z, D-pad up, left, right, down, C up, left, right, down, mapped to button ids 13, 11, 12, 9, 8, 10, 4, 6, 7, 5, 0, 2, 3 and 1, and sends a press or release for the first one that differs.

Parameters:

- `controllerProfile`: controller profile (struct ControllerProfile) giving port, current and previous button masks and stick values.

Note: Only one button edge is posted per call, so further changes made in the same frame are not reported.

### Controller_SetControllerEventFilter

```c
void Controller_SetControllerEventFilter(s32 (*filter)(void));
```

Installs the callback that may consume controller events before dispatch.

Behavior:

- Stores the callback in the controller event state, which MUST be allocated.

Parameters:

- `filter`: callback returning 1 to consume the event, or 0 to remove the filter.

### Controller_ClearControllerFlags

```c
void Controller_ClearControllerFlags(void);
```

Marks every button of all 16 devices as released.

Behavior:

- Clears the 64 held flag bytes; the axis states and the filter are kept.

### Controller_AllocateControllerContext

```c
void Controller_AllocateControllerContext(void);
```

Pointer hazard: The allocation is not checked for failure.

Creates the controller event state.

Behavior:

- Allocates 3140 bytes from the resource heap, stores them in g_controllerEventState and clears them.

### Controller_FreeControllerContext

```c
void Controller_FreeControllerContext(void);
```

Releases the controller event state.

Behavior:

- Frees it and clears g_controllerEventState. No controller event MUST be dispatched until it is allocated again.

### Controller_SendControllerButtonEvent

```c
void Controller_SendControllerButtonEvent(s16 device, s16 control, s32 pressed);
```

Posts a button press or release for a device.

Behavior:

- Builds a kind 1 event with source 4 and passes it to Controller_DispatchControllerEvent.

Parameters:

- `device`: device index, 0 to 15.
- `control`: button index, 0 to 31.
- `pressed`: nonzero for a press, 0 for a release.

### Controller_SendControllerStickEvent

```c
void Controller_SendControllerStickEvent(s16 device, s32 stickX, s32 stickY);
```

Posts a stick position for a device.

Behavior:

- Builds a kind 3 event for axis control 354 with both values multiplied by 100 and dispatches it.

Parameters:

- `device`: device index, 0 to 15.
- `stickX`: raw stick x value.
- `stickY`: raw stick y value.

---

## Related

- Uses: [menu_screen_elements](../../../../Include/Common/menu_screen_elements.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md), [Source/menu](../../../menu.md)
- Used By: none
- Related Blobs: none
