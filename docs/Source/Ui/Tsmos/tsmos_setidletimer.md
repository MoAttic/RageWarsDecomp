<!-- cakeunbake:generated, do not edit by hand -->

[Prev](tsmos_scalewidgettree.md) | [Up](../../../Home.md) | [Next](tsmos_settimerstate.md)

# tsmos_setidletimer

Source: `Source/Ui/Tsmos/tsmos_setidletimer.c`

## Data

None.

## Functions

### Tsmos_SetIdleTimer

```c
void Tsmos_SetIdleTimer(f32 value);
```

Sets the frontend idle timer that starts the attract match.

Behavior:

- Writes g_frontendTimerState.value and clears g_gameSession.transitionTime.

Parameters:

- `value`: New timer value, in the units of g_frameElapsedTime.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md), [TSMOS](TSMOS.md)
- Used By: none
- Related Blobs: none
