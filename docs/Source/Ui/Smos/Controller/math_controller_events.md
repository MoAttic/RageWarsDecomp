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

Tests the held flag bit of a control on a device.

Parameters:

- `device`: device index.
- `control`: control index.

Returns: nonzero when the control's held bit is set.

### ControllerButtonSetHeld

```c
static inline void ControllerButtonSetHeld(s16 device, s16 control, s16 pressed);
```

Sets the held flag bit of a control on a device on a press and clears it otherwise.

Parameters:

- `device`: device index.
- `control`: control index.
- `pressed`: 1 for a press.

### DispatchControllerButtonEvent

```c
void DispatchControllerButtonEvent(input_event *event);
```

Turns one control event into screen manager events: directional controls send their own event, then every control sends 10 on a first press and 9 on a press, or 11 on a release, and its held flag is updated.

Behavior:

- Translates a button press or release into the screen events menus react to, including direction events for the pad, and tracks whether the button is held.

Parameters:

- `event`: control event to turn into menu events.

### Controller_FindAxisState

```c
static inline ControllerAxisState *Controller_FindAxisState(s32 device, s16 control);
```

Finds the stored axis state of a control on a device.

Parameters:

- `device`: device index.
- `control`: axis control index.

Returns: the axis state.

### DispatchControllerAxisEvents

```c
void DispatchControllerAxisEvents(input_event *event);
```

Updates a device's stored axis position from the event and sends direction events for each axis that moved, flagging crossings of the repeat threshold.

Behavior:

- Turns stick movement into direction events, sending one when an axis crosses the repeat threshold.

Parameters:

- `event`: axis event.

### Controller_DispatchControllerEvent

```c
void Controller_DispatchControllerEvent(input_event *event);
```

Runs the controller filter, then routes a control event by kind to the button or axis dispatcher, or as a plain menu event.

Behavior:

- Passes a controller event through the installed filter, then sends whatever remains to the button, axis or menu path.

Parameters:

- `event`: control event to dispatch.

### Controller_DispatchControllerProfileChanges

```c
void Controller_DispatchControllerProfileChanges(char *controllerProfile);
```

Dispatch the first controller-button edge since the previous sample.

Behavior:

- Compares the controller profile with the previous sample and dispatches the first button that changed.

Parameters:

- `controllerProfile`: Per-controller input context: its port identifier is carried by emitted events, it holds the current and previous button bitfields and the current analog-stick X and Y samples. The analog-stick sample is posted first through Controller_SendControllerStickEvent. If the digital button bitfields differ, the masks are then tested in priority order. The first 0-to-1 transition calls Controller_SendControllerButtonEvent(port, event, 1) for a press, while the first 1-to-0 transition calls it with 0 for a release; the function returns after dispatching that one digital edge. Button event map: Start 0x1000 -> 13; A 0x8000 -> 11; B 0x4000 -> 12; L 0x0020 -> 9; R 0x0010 -> 8; Z 0x2000 -> 10; D-Up 0x0800 -> 4; D-Left 0x0200 -> 6; D-Right 0x0100 -> 7; D-Down 0x0400 -> 5; C-Up 0x0008 -> 0; C-Left 0x0002 -> 2; C-Right 0x0001 -> 3; C-Down 0x0004 -> 1. Game role: Converts raw controller state into the press/release events used by firing, jumping, weapon switching, menu navigation, and pausing.

### Controller_SetControllerEventFilter

```c
void Controller_SetControllerEventFilter(s32 (*filter)(void));
```

Sets the callback that may consume controller events before dispatch.

Behavior:

- Installs a callback that may swallow controller events before they reach the menus.

Parameters:

- `filter`: callback returning 1 to consume an event.

### Controller_ClearControllerFlags

```c
void Controller_ClearControllerFlags(void);
```

Clears the held flags of all 16 devices.

Behavior:

- Forgets every held button on all sixteen devices, so no input appears stuck down.

### Controller_AllocateControllerContext

```c
void Controller_AllocateControllerContext(void);
```

Allocates and clears the controller event state.

Behavior:

- Creates the cleared event state that controller dispatch keeps between frames.

### Controller_FreeControllerContext

```c
void Controller_FreeControllerContext(void);
```

Frees the controller event state and clears its pointer.

Behavior:

- Discards the controller event state, after which dispatch must not run until it is allocated again.

### Controller_SendControllerButtonEvent

```c
void Controller_SendControllerButtonEvent(s16 device, s16 control, s32 pressed);
```

Builds a button event for a device and control and dispatches it.

Behavior:

- Injects a button press or release for a device as if the player had pressed it.

Parameters:

- `device`: device index.
- `control`: control index.
- `pressed`: nonzero for a press.

### Controller_SendControllerStickEvent

```c
void Controller_SendControllerStickEvent(s16 device, s32 stickX, s32 stickY);
```

Builds a stick event from scaled stick values and dispatches it.

Behavior:

- Injects a stick position for a device as if the player had moved it.

Parameters:

- `device`: device index.
- `stickX`: stick x value, scaled by 100.
- `stickY`: stick y value, scaled by 100.

---

## Related

- Uses: [menu_screen_elements](../../../../Include/Common/menu_screen_elements.md), [Include/Menu/menu](../../../../Include/Menu/menu.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
