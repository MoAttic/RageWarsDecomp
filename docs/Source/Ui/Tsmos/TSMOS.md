<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Smos/Controller/math_controller_events.md) | [Up](../../../Home.md) | [Next](initfrontendmenus.md)

# TSMOS

Source: `Include/Ui/Tsmos/TSMOS.h`, `Source/Ui/Tsmos/TSMOS.c`

## Data

### struct StatePair

```c
struct StatePair
```

A pair of frontend state words.

Behavior:

- Groups two related frontend state values so they are stored and passed together.

## Functions

### Tsmos_RequestFrontendShutdown

```c
void Tsmos_RequestFrontendShutdown(void);
```

Requests the frontend to shut down at the next update.

Behavior:

- Asks the frontend to close down on its next update instead of stopping it immediately.

### Tsmos_ScaleCurrentScreen

```c
void Tsmos_ScaleCurrentScreen(void);
```

Scales the widget tree of the current screen when the frontend video mode is 1.

Behavior:

- Resizes the widgets of the current screen to the active frontend video mode.

---

## Related

- Uses: [record](../../../Include/Common/record.md), [statepair](../../../Include/Common/statepair.md), [types](../../../Include/types.md)
- Used By: [timed](../../Frontend/timed.md), [initfrontendmenus](initfrontendmenus.md), [tsmos_initializeeuropeanfrontend](tsmos_initializeeuropeanfrontend.md), [tsmos_setidletimer](tsmos_setidletimer.md), [tsmos_settimerstate](tsmos_settimerstate.md), [tsmos_updatefrontend](tsmos_updatefrontend.md), [Source/frontend](../../frontend.md), [Source/menu](../../menu.md)
- Related Blobs: none
