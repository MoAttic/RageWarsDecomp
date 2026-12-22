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

### Tsmos_DeactivateControllerState

```c
void Tsmos_DeactivateControllerState(void);
```

Marks the controller state inactive.

### Tsmos_IsControllerStateActive

```c
int Tsmos_IsControllerStateActive(void);
```

Returns the controller state word: nonzero while the controller state is active.

### Tsmos_IsFrontendActive

```c
s32 Tsmos_IsFrontendActive(void);
```

Reports the frontend as never active through this entry.

### Tsmos_SetMenuModelFlag

```c
void Tsmos_SetMenuModelFlag(s32 mode);
```

No docblock yet.

### Tsmos_GetMenuModelFlag

```c
int Tsmos_GetMenuModelFlag(void);
```

No docblock yet.

---

## Related

- Uses: [menu_screen_elements](../../../Include/Common/menu_screen_elements.md)
- Used By: none
- Related Blobs: none
