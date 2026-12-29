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

Runs one frame of the frontend, including the idle attract match and a requested shutdown.

Behavior:

- Does nothing unless the frontend is active. Swaps the frame heap, sends event 3592, draws the screen stack, evicts expired images and advances the frame counter. When no transition is active and the idle timer exceeds 4500 on screen 3 or 300 on screen 24, sets up random teams, starts a match and resets the timer. Advances the timer; in timer state 1 sets g_controllerPakFrontendState to 1 every 60 calls. Shuts down when requested.

### Tsmos_InitFrontendOnce

```c
void Tsmos_InitFrontendOnce(void);
```

Starts the frontend if it is not running.

Behavior:

- When g_frontendActiveState is 0, resets the join request entries and calls the frontend initialiser of the build. Otherwise does nothing.

---

## Related

- Uses: [archive_chunk_images](../../../Include/Common/archive_chunk_images.md), [record](../../../Include/Common/record.md), [Include/Frontend/frontend](../../../Include/Frontend/frontend.md), [N64_Eng](../Quag/N64_Eng.md), [TSMOS](TSMOS.md), [Source/menu](../../menu.md)
- Used By: none
- Related Blobs: none
