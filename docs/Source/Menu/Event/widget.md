<!-- cakeunbake:generated, do not edit by hand -->

[Prev](slider.md) | [Up](../../../Home.md) | [Next](../Gfx/combine.md)

# widget

Source: `Source/Menu/Event/widget.c`

## Data

None.

## Functions

### Event_IgnoreWidgetValueUs

```c
s32 Event_IgnoreWidgetValueUs(s32 unusedValue);
```

Widget value hook that discards its argument.

Behavior:

- Reads and writes no state.

Parameters:

- `unusedValue`: Not used.

Returns: Always 0.

### Event_DrawClippedWidgetChildren

```c
void Event_DrawClippedWidgetChildren(void *widget, sm_dldc args);
```

Draws a widget's visible children, narrowing the clip rectangle to its bounds when the widget asks for it.

Behavior:

- Draws nothing when Widget_ComputeWidgetBounds reports the widget not visible. With widget flag 0x200 set, intersects the current clip rectangle with the hit box for the children and restores it afterwards.

Parameters:

- `widget`: Parent widget; MUST NOT be null.
- `args`: Draw context, passed by value; bounds computation updates this copy before the children receive it.

---

## Related

- Uses: [widget_tree](../../../Include/Common/widget_tree.md), [text_render](../../../Include/Frontend/text_render.md), [N64_Eng](../../Ui/Quag/N64_Eng.md), [Source/menu](../../menu.md)
- Used By: none
- Related Blobs: none
