<!-- cakeunbake:generated, do not edit by hand -->

[Prev](tsmos_settimerstate.md) | [Up](../../../Home.md) | [Next](Screens/match_reason.md)

# tsmos_updatefrontend

Source: `Source/Ui/Tsmos/tsmos_updatefrontend.c`

## Data

None.

## Functions

### Tsmos_UpdateFrontend

```c
void Tsmos_UpdateFrontend(void);
```

Runs one frontend frame: swaps the frame heap, sends the tick event, draws the screen stack, advances timers, starts an attract match after idling on the title screens and shuts down on request.

Behavior:

- Runs one frame of the frontend, drawing the screens and handling the idle attract match and shutdown requests.

### Tsmos_InitFrontendOnce

```c
void Tsmos_InitFrontendOnce(void);
```

Resets the join requests and starts the frontend when it is not yet active.

Behavior:

- Starts the frontend if it is not running yet and clears pending join requests. Calling it again while active changes nothing.

---

## Related

- Uses: [Include/Frontend/frontend](../../../Include/Frontend/frontend.md), [Include/Menu/menu](../../../Include/Menu/menu.md), [N64_Eng](../Quag/N64_Eng.md), [TSMOS](TSMOS.md)
- Used By: none
- Related Blobs: none
