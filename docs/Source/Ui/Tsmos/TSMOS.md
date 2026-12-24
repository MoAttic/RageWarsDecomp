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

Requests that the frontend shut down at the end of its next update.

Behavior:

- Sets g_frontendShutdownState.x to 1; Tsmos_UpdateFrontend acts on it.

### Tsmos_ScaleCurrentScreen

```c
void Tsmos_ScaleCurrentScreen(void);
```

Applies the frontend widget scale to the current screen in video mode 1.

Behavior:

- When g_frontendCurrentVideoModeIndex is 1, calls Tsmos_ScaleWidgetTree on the current screen's widget tree; otherwise does nothing.

---

## Related

- Uses: [record](../../../Include/Common/record.md), [statepair](../../../Include/Common/statepair.md), [types](../../../Include/types.md)
- Used By: [timed](../../Frontend/timed.md), [initfrontendmenus](initfrontendmenus.md), [tsmos_initializeeuropeanfrontend](tsmos_initializeeuropeanfrontend.md), [tsmos_setidletimer](tsmos_setidletimer.md), [tsmos_settimerstate](tsmos_settimerstate.md), [tsmos_updatefrontend](tsmos_updatefrontend.md), [Source/frontend](../../frontend.md), [Source/menu](../../menu.md)
- Related Blobs: none
