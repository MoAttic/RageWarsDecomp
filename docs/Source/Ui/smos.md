<!-- cakeunbake:generated, do not edit by hand -->

[Prev](n64eng.md) | [Up](../../Home.md) | [Next](smos_screen_events.md)

# smos

Source: `Source/Ui/smos.c`

## Data

None.

## Functions

### Smos_InvokeWidgetCallback

```c
s32 Smos_InvokeWidgetCallback(struct Shared_WidgetIdE *widget, sm_dldc event);
```

Runs the draw handler registered for a widget's kind.

Behavior:

- Looks the handler up by widget->id and calls it with the widget and the event; side effects are those of the handler.

Parameters:

- `widget`: Widget to draw, MUST NOT be null.
- `event`: Draw context passed to the handler.

Returns: 1 when a handler was called, 0 when the kind has none.

### Smos_SetAxisThreshold

```c
void Smos_SetAxisThreshold(int threshold);
```

Sets the stick deflection threshold that menu direction input uses.

Behavior:

- Writes the limit field of the screen manager.

Parameters:

- `threshold`: Axis magnitude; an axis passing it counts as a crossing.

### Smos_GetControlRepeatLimit

```c
s32 Smos_GetControlRepeatLimit(void);
```

Reads the stick deflection threshold that menu direction and repeat handling use.

Behavior:

- Reads the limit field of the screen manager.

Returns: Axis magnitude threshold; direction handlers restart hold repeat below it.

---

## Related

- Uses: [shared_widgetide](../../Include/Math/shared_widgetide.md)
- Used By: none
- Related Blobs: none
