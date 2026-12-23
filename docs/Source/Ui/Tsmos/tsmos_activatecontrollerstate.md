<!-- cakeunbake:generated, do not edit by hand -->

[Prev](screens.md) | [Up](../../../Home.md) | [Next](tsmos_initializeeuropeanfrontend.md)

# tsmos_activatecontrollerstate

Source: `Source/Ui/Tsmos/tsmos_activatecontrollerstate.c`

## Data

None.

## Functions

### Tsmos_ActivateControllerState

```c
void Tsmos_ActivateControllerState(void);
```

Marks the controller state active and clears the controller flags when it was not active yet.

Behavior:

- Turns frontend controller handling on, starting from no held buttons. Calling it while active changes nothing.

### Tsmos_DeactivateControllerState

```c
void Tsmos_DeactivateControllerState(void);
```

Marks the controller state inactive.

Behavior:

- Turns frontend controller handling off.

### Tsmos_IsControllerStateActive

```c
int Tsmos_IsControllerStateActive(void);
```

Reads the controller state word.

Behavior:

- Tells whether frontend controller handling is on.

Returns: nonzero while the controller state is active.

### Tsmos_IsFrontendActive

```c
s32 Tsmos_IsFrontendActive(void);
```

Reads the frontend active state word.

Behavior:

- Tells whether the frontend is currently running.

Returns: the frontend active state.

### Tsmos_SetMenuModelFlag

```c
void Tsmos_SetMenuModelFlag(s32 mode);
```

Sets the menu model flag to 1 when the mode is 1, otherwise clears it.

Behavior:

- Records whether menu models are shown, which is on only for mode 1.

Parameters:

- `mode`: requested mode.

### Tsmos_GetMenuModelFlag

```c
int Tsmos_GetMenuModelFlag(void);
```

Reads the menu model flag.

Behavior:

- Reports whether menu models are shown.

Returns: the flag.

---

## Related

- Uses: [menu_screen_elements](../../../Include/Common/menu_screen_elements.md)
- Used By: none
- Related Blobs: none
