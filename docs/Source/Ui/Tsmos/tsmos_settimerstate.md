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

Stores the timer state and resets the transition countdown to 60.

Behavior:

- Selects the frontend timer state and restarts the transition countdown at 60.

Parameters:

- `timerState`: state to store.

---

## Related

- Uses: [menu_screen_elements](../../../Include/Common/menu_screen_elements.md), [statepair](../../../Include/Common/statepair.md), [TSMOS](TSMOS.md)
- Used By: none
- Related Blobs: none
