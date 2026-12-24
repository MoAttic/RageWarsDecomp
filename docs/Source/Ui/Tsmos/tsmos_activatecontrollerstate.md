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

Turns frontend controller handling on.

Behavior:

- When g_frontendControllerState is not 1, sets it to 1 and clears the held button flags of all devices. Otherwise does nothing.

### Tsmos_DeactivateControllerState

```c
void Tsmos_DeactivateControllerState(void);
```

Turns frontend controller handling off.

Behavior:

- Sets g_frontendControllerState to 0.

### Tsmos_IsControllerStateActive

```c
int Tsmos_IsControllerStateActive(void);
```

Reports whether frontend controller handling is on.

Behavior:

- Reads g_frontendControllerState.

Returns: The word: 1 when on, 0 when off.

### Tsmos_IsFrontendActive

```c
s32 Tsmos_IsFrontendActive(void);
```

Reports whether the frontend is running.

Behavior:

- Reads g_frontendActiveState.

Returns: The word: 1 while the frontend is running, 0 after shutdown or before start.

### Tsmos_SetMenuModelFlag

```c
void Tsmos_SetMenuModelFlag(s32 mode);
```

Turns the menu model flag on or off.

Behavior:

- Writes g_frontendMenuModelFlag: 1 for mode 1, otherwise 0.

Parameters:

- `mode`: Only 1 sets the flag; any other value clears it.

### Tsmos_GetMenuModelFlag

```c
int Tsmos_GetMenuModelFlag(void);
```

Reads the menu model flag.

Behavior:

- Reads g_frontendMenuModelFlag.

Returns: The flag word.

---

## Related

- Uses: [menu_screen_elements](../../../Include/Common/menu_screen_elements.md)
- Used By: none
- Related Blobs: none
