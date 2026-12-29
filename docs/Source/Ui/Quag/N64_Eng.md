<!-- cakeunbake:generated, do not edit by hand -->

[Prev](E_SMem.md) | [Up](../../../Home.md) | [Next](../Smos/SM_SMngr.md)

# N64_Eng

Source: `Include/Ui/Quag/N64_Eng.h`, `Source/Ui/Quag/N64_Eng.c`

## Data

### struct CommandListController

```c
struct CommandListController
```

A numeric menu widget seen by its hold repeat handlers.

Behavior:

- Holds the children that the command handlers dim or highlight, the value range and the repeat state that a held control steps.

## Functions

### N64Eng_SetClipBounds

```c
void N64Eng_SetClipBounds(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
```

Sets the clip rectangle used by interface drawing.

Behavior:

- Writes the four g_numericWidgetClip globals.

Parameters:

- `left`: left edge in screen pixels.
- `top`: top edge in screen pixels.
- `right`: right edge in screen pixels.
- `bottom`: bottom edge in screen pixels.

### N64Eng_GetClipBounds

```c
void N64Eng_GetClipBounds(s32 *leftOut, s32 *topOut, s32 *rightOut, s32 *bottomOut);
```

Reads the current interface clip rectangle.

Behavior:

- Copies the four clip globals to the outputs.

Parameters:

- `leftOut`: receives the left edge.
- `topOut`: receives the top edge.
- `rightOut`: receives the right edge.
- `bottomOut`: receives the bottom edge.

### N64Eng_GetTimeSeconds

```c
f64 N64Eng_GetTimeSeconds(void);
```

Reads the system timer in seconds.

Behavior:

- Divides osGetTime by g_systemClockFrequency; no side effects.

Returns: elapsed seconds.

### N64Eng_RenderNoop

```c
void N64Eng_RenderNoop(void);
```

Empty render hook.

Behavior:

- Does nothing.

### N64Eng_ResetRenderState

```c
void N64Eng_ResetRenderState(void);
```

Invalidates the cached rectangle render state.

Behavior:

- Calls Rect_ResetRenderState, which clears the cached combine, texture and color state if it is marked active.

### N64Eng_GetScreenSize

```c
void N64Eng_GetScreenSize(int *widthOut, int *heightOut);
```

Reads the size of the HUD reference viewport.

Behavior:

- No side effects.

Parameters:

- `widthOut`: receives the width in pixels.
- `heightOut`: receives the height in pixels.

### N64Eng_GetFrameCounter

```c
int N64Eng_GetFrameCounter(void);
```

Reads the interface frame counter.

Behavior:

- No side effects.

Returns: g_uiFrameCounter.

### N64Eng_AdvanceFrameCounter

```c
void N64Eng_AdvanceFrameCounter(void);
```

Counts one interface frame.

Behavior:

- Increments g_uiFrameCounter.

### N64Eng_RegisterNumericWidgetClass

```c
void N64Eng_RegisterNumericWidgetClass(void);
```

Registers the handlers of the numeric widget class, id 2917.

Behavior:

- Installs the numeric widget event dispatcher and child drawer in the screen manager's handler table with flags 3.

### N64Eng_DispatchNumericWidgetEvent

```c
s32 N64Eng_DispatchNumericWidgetEvent(struct Tree *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

Runs the first numeric widget handler registered for an event.

Behavior:

- Walks the handler table up to its null handler and calls the first entry whose event matches and whose actor kind is the target's id or the wildcard 30000, passing all five arguments.

Parameters:

- `eventTarget`: widget receiving the event.
- `eventId`: event identifier.
- `eventCode`: first event argument; for controller events the source word.
- `eventValue`: second event argument; its meaning depends on the event.
- `repeatCount`: third event argument; for direction events the axis deflection.

Returns: the handler's result, or 0 when no entry matches.

### N64Eng_DrawNumericWidgetChildren

```c
void N64Eng_DrawNumericWidgetChildren(void *widget, Args args);
```

Draws the children of a numeric widget, clipped to it when widget flag 0x200 is set.

Behavior:

- Does nothing when the widget bounds computation rejects the widget. Otherwise, for flag 0x200, narrows the global clip to the widget, draws the child list and restores the previous clip.

Parameters:

- `widget`: numeric widget.
- `args`: draw context passed by value and updated by the bounds computation before the children receive it.

Note: The result of Node_ClampRectToClip is ignored, so a widget outside the clip still draws through a clip rectangle 1 pixel wide or high.

### N64Eng_DecrementNumericWidget

```c
void N64Eng_DecrementNumericWidget(void *widgetStorage);
```

Lowers a numeric widget's value by one, wrapping or stopping at the minimum.

Behavior:

- With wrapping off, does nothing unless the value exceeds the minimum. With wrapping on, the minimum becomes the maximum. A change also reformats the widget's text.

Parameters:

- `widgetStorage`: numeric widget record.

### N64Eng_IncrementNumericWidget

```c
void N64Eng_IncrementNumericWidget(void *widgetStorage);
```

Raises a numeric widget's value by one, wrapping or stopping at the maximum.

Behavior:

- With wrapping off, does nothing unless the value is below the maximum. With wrapping on, the maximum becomes the minimum. A change also reformats the widget's text.

Parameters:

- `widgetStorage`: numeric widget record.

### N64Eng_SetLinkedCommand100

```c
int N64Eng_SetLinkedCommand100(struct CommandListController *object);
```

Stops any held stepping and sets the widget's children to alpha 100.

Behavior:

- Sets the step state to idle (2), clears the hold counter and writes 100 to the alpha byte of every child whose kind is not 8. Bound to event 0xE07.

Parameters:

- `object`: numeric widget.

Returns: always 0.

### N64Eng_SetLinkedCommand200

```c
int N64Eng_SetLinkedCommand200(struct CommandListController *object);
```

Stops any held stepping and sets the widget's children to alpha 200.

Behavior:

- Sets the step state to idle (2), clears the hold counter and writes 200 to the alpha byte of every child whose kind is not 8. Bound to event 15.

Parameters:

- `object`: numeric widget.

Returns: always 0.

### N64Eng_SetLinkedCommand100WithSound

```c
s32 N64Eng_SetLinkedCommand100WithSound(struct CommandListController *commandListController);
```

Stops any held stepping, plays a sound and sets the widget's children to alpha 100.

Behavior:

- Sets the step state to idle (2), clears the hold counter, plays flat sound 3700 and writes 100 to the alpha byte of every child whose kind is not 8. Bound to event 16.

Parameters:

- `commandListController`: numeric widget.

Returns: always 0.

### N64Eng_HandleNumericIncrement

```c
s32 N64Eng_HandleNumericIncrement(void *widgetStorage, s32 eventId, s32 eventPayload, s32 eventValue, s32 fifth);
```

Handles the increment direction event of a numeric widget.

Behavior:

- If the deflection is below the axis threshold, idles the stepping and clears the hold counter. If eventValue is 1, selects upward stepping, raises the value once and plays flat sound 3713.

Parameters:

- `widgetStorage`: numeric widget record.
- `eventId`: not read.
- `eventPayload`: not read.
- `eventValue`: 1 for a new press or threshold crossing; other values change no value.
- `fifth`: signed axis deflection; buttons send 10000.

Returns: always 0.

### N64Eng_HandleNumericDecrement

```c
s32 N64Eng_HandleNumericDecrement(void *widgetStorage, s32 eventId, s32 eventPayload, s32 eventValue, s32 fifth);
```

Handles the decrement direction event of a numeric widget.

Behavior:

- If the deflection is below the axis threshold, idles the stepping and clears the hold counter. If eventValue is 1, selects downward stepping, lowers the value once and plays flat sound 3713.

Parameters:

- `widgetStorage`: numeric widget record.
- `eventId`: not read.
- `eventPayload`: not read.
- `eventValue`: 1 for a new press or threshold crossing; other values change no value.
- `fifth`: signed axis deflection; buttons send 10000.

Returns: always 0.

### N64Eng_CancelSelectionRepeat

```c
int N64Eng_CancelSelectionRepeat(void *object, int eventKind, unsigned int event, int subcode);
```

Stops held stepping when D-pad left or right is released.

Behavior:

- When the source word's high half is 3 and the control is 6 or 7, sets the step state to idle and clears the hold counter.

Parameters:

- `object`: numeric widget.
- `eventKind`: not read.
- `event`: controller source word of the release event.
- `subcode`: released control number.

Returns: always 0.

### TickSelectionRepeat

```c
s32 TickSelectionRepeat(void *widget);
```

Auto-repeats a held numeric widget step.

Behavior:

- In step state 0 (down) or 1 (up), increments the hold counter and, once it exceeds 10, steps the value on every call without a sound. State 2 does nothing. Bound to event 0xE08.

Parameters:

- `widget`: numeric widget.

Returns: always 0.

### N64Eng_FreeNumericWidget

```c
s32 N64Eng_FreeNumericWidget(void *allocation);
```

Frees a numeric widget when it is destroyed.

Behavior:

- Calls Cache_FreeMemory. Bound to event 0xE03.

Parameters:

- `allocation`: numeric widget, which MUST NOT be used afterwards.

Returns: always 0.

---

## Related

- Uses: [menu_screen_elements](../../../Include/Common/menu_screen_elements.md), [record](../../../Include/Common/record.md), [resident_event_handler](../../../Include/Common/resident_event_handler.md), [statepair](../../../Include/Common/statepair.md), [texture](../../../Include/Common/texture.md), [widget_tree](../../../Include/Common/widget_tree.md), [numeric_widget_event_table](../../../Include/Data/Ui/numeric_widget_event_table.md), [ribbon_blend_resource_data](../../../Include/Data/Ui/ribbon_blend_resource_data.md), [text_render](../../../Include/Frontend/text_render.md), [rangenode](../../../Include/Render/rangenode.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md), [Source/menu](../../menu.md)
- Used By: [rectangle_draw](../../../Include/Common/rectangle_draw.md), [node](../../Frontend/node.md), [Source/Menu/Event/widget](../../Menu/Event/widget.md), [SM_SMngr](../Smos/SM_SMngr.md), [SM_Xlate](../Smos/SM_Xlate.md), [Source/Ui/Smos/menu](../Smos/menu.md), [smp_button](../Tsmos/Smp/smp_button.md), [smp_overlay](../Tsmos/Smp/smp_overlay.md), [smp_slider](../Tsmos/Smp/smp_slider.md), [initfrontendmenus](../Tsmos/initfrontendmenus.md), [tsmos_initializeeuropeanfrontend](../Tsmos/tsmos_initializeeuropeanfrontend.md), [tsmos_updatefrontend](../Tsmos/tsmos_updatefrontend.md), [Source/menu](../../menu.md)
- Related Blobs: none
