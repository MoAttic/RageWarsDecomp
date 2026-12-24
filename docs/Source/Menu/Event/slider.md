<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../unlocklist.md) | [Up](../../../Home.md) | [Next](widget.md)

# slider

Source: `Source/Menu/Event/slider.c`

## Data

None.

## Functions

### Slider_NotifyChanged_slider

```c
static inline void Slider_NotifyChanged_slider(Slider *slider);
```

Tells the slider geometry and the parent screen that the slider changed.

Parameters:

- `slider`: Slider that changed.

### Event_HandleSliderMessage

```c
s32 Event_HandleSliderMessage(Slider *slider, s32 msg, s32 value, s32 inputState);
```

Handles one message for a slider widget, clamping its value into range first.

Behavior:

- Steps the slider up or down by its step while the input is held, always keeps the value inside the minimum and maximum, and answers read messages with the requested field.

Parameters:

- `slider`: slider widget.
- `msg`: message code.
- `value`: value carried by a write message.
- `inputState`: nonzero while the input is pressed.

Returns: the answer to a read message, otherwise zero.

---

## Related

- Uses: [Source/menu](../../menu.md)
- Used By: none
- Related Blobs: none
