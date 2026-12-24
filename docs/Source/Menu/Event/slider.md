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

Updates the slider's layout and tells the owning screen that its value changed.

Behavior:

- Calls Frontend_UpdateSliderGeometry, routes SLIDER_MSG_VALUE_CHANGED with the slider's parentId and value to the current screen owner and marks the menu event handled.

Parameters:

- `slider`: Slider that changed; MUST NOT be null.

### Event_HandleSliderMessage

```c
s32 Event_HandleSliderMessage(Slider *slider, s32 msg, s32 value, s32 inputState);
```

Message handler for slider widgets: clamps the value into range, then answers a query or applies a change.

Behavior:

- Every message first clamps the slider value to min and max. Step and set messages, even when they change nothing, then update the geometry, send message 4106 with parentId and value to the screen owner and mark the event handled.

Parameters:

- `slider`: Slider widget; MUST NOT be null.
- `msg`: 5 or 8 step up, 6 or 7 step down, 4096, 4098, 4099, 4102, 4104 read value, min, max, step, flags; 4101 set value, 4100 set range, 4103 set step, 4105 set flags.
- `value`: New value, maximum (4100), step or flags, according to msg.
- `inputState`: For step messages, nonzero to apply the step; for 4100, the new minimum.

Returns: The requested field for read messages; 0 for every other message.

Note: 4101 ignores out of range values. 4100 sets max only if value exceeds min, then min only if inputState is below max. 4103 sets the step only if value is below max minus min. The range setters do not re-clamp the current value.

---

## Related

- Uses: [Source/menu](../../menu.md)
- Used By: none
- Related Blobs: none
