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

Accepts a widget value and discards it.

Behavior:

- Always reports zero, whatever value it is given.

Parameters:

- `unusedValue`: value that is ignored.

Returns: zero.

### Event_DrawClippedWidgetChildren

```c
void Event_DrawClippedWidgetChildren(void *widget, sm_dldc args);
```

Draws the visible children of a widget, narrowing the clip rectangle to the widget bounds when the widget asks for clipping.

Behavior:

- Draws nothing when the widget bounds are off screen, and restores the previous clip rectangle after the children are drawn.

Parameters:

- `widget`: parent widget.
- `args`: draw context of the parent.

---

## Related

- Uses: [menu_overlay](../../../Include/Common/menu_overlay.md), [Include/Menu/menu](../../../Include/Menu/menu.md), [N64_Eng](../../Ui/Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
