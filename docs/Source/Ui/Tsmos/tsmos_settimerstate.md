<!-- cakeunbake:generated, do not edit by hand -->

[Prev](tsmos_setidletimer.md) | [Up](../../../Home.md) | [Next](tsmos_updatefrontend.md)

# tsmos_settimerstate

Source: `Source/Ui/Tsmos/tsmos_settimerstate.c`

## Data

None.

## Functions

### Tsmos_SetTimerState

```c
void Tsmos_SetTimerState(int timerState);
```

Selects the frontend timer state and restarts the transition countdown.

Behavior:

- Writes g_frontendTimerState.state and sets g_frontendTransitionCountdown to 60.

Parameters:

- `timerState`: New state; 1 makes Tsmos_UpdateFrontend run the countdown.

---

## Related

- Uses: [menu_screen_elements](../../../Include/Common/menu_screen_elements.md), [statepair](../../../Include/Common/statepair.md), [types](../../../Include/types.md), [TSMOS](TSMOS.md)
- Used By: none
- Related Blobs: none
