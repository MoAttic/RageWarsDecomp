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

Calls the draw handler registered for a widget's kind.

Behavior:

- Runs the draw handler that belongs to the widget's kind with the given event and returns its result.

Parameters:

- `widget`: widget to draw.
- `event`: draw context passed to the handler.

Returns: 1 when a handler ran, otherwise 0.

### Smos_SetAxisThreshold

```c
void Smos_SetAxisThreshold(int threshold);
```

Sets the control repeat limit of the screen manager.

Behavior:

- Changes how many control repeats the screen manager accepts before it stops repeating an input.

Parameters:

- `threshold`: new limit.

### Smos_GetControlRepeatLimit

```c
s32 Smos_GetControlRepeatLimit(void);
```

Returns how many control repeats the screen manager allows.

Behavior:

- Reports the control repeat limit last set for the screen manager.

Returns: the repeat limit.

---

## Related

- Uses: [shared_widgetide](../../Include/Math/shared_widgetide.md)
- Used By: none
- Related Blobs: none
