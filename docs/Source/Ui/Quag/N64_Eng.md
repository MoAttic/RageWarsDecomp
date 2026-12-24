<!-- cakeunbake:generated, do not edit by hand -->

[Prev](E_SMem.md) | [Up](../../../Home.md) | [Next](../Smos/SM_SMngr.md)

# N64_Eng

Source: `Include/Ui/Quag/N64_Eng.h`, `Source/Ui/Quag/N64_Eng.c`

## Data

### struct CommandListController

```c
struct CommandListController
```

Controller state of a command list menu.

Behavior:

- Holds the hold repeat state and progress counter that the linked command handlers reset and step while a list entry is held.

## Functions

### N64Eng_SetClipBounds

```c
void N64Eng_SetClipBounds(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
```

Sets the clip rectangle of numeric widgets.

Behavior:

- Limits where numeric widgets draw to the given rectangle until it is changed again.

Parameters:

- `left`: left edge.
- `top`: top edge.
- `right`: right edge.
- `bottom`: bottom edge.

### N64Eng_GetClipBounds

```c
void N64Eng_GetClipBounds(s32 *leftOut, s32 *topOut, s32 *rightOut, s32 *bottomOut);
```

Reads the clip rectangle of numeric widgets.

Behavior:

- Reports the rectangle that numeric widgets are currently clipped to.

Parameters:

- `leftOut`: receives the left edge.
- `topOut`: receives the top edge.
- `rightOut`: receives the right edge.
- `bottomOut`: receives the bottom edge.

### N64Eng_GetTimeSeconds

```c
f64 N64Eng_GetTimeSeconds(void);
```

Reads the engine clock in seconds.

Behavior:

- Reports the time since the engine clock started, in seconds.

Returns: the normalized counter value.

### N64Eng_RenderNoop

```c
void N64Eng_RenderNoop(void);
```

Performs no operation.

Behavior:

- Does nothing, so callers that expect a render hook can invoke it freely.

### N64Eng_ResetRenderState

```c
void N64Eng_ResetRenderState(void);
```

Resets the rectangle renderer state.

Behavior:

- Returns the rectangle renderer to its initial state so the next draw starts clean.

### N64Eng_GetScreenSize

```c
void N64Eng_GetScreenSize(int *widthOut, int *heightOut);
```

Copies the reference viewport width and height to the outputs.

Behavior:

- Reports the width and height of the reference viewport that interface layouts are authored against.

Parameters:

- `widthOut`: receives the width.
- `heightOut`: receives the height.

### N64Eng_GetFrameCounter

```c
int N64Eng_GetFrameCounter(void);
```

Reads the interface frame counter.

Behavior:

- Reports how many interface frames have been counted so far.

Returns: the frame count.

### N64Eng_AdvanceFrameCounter

```c
void N64Eng_AdvanceFrameCounter(void);
```

Increments the global interface frame counter.

Behavior:

- Moves the frame count read by the counter getter forward by one.

### N64Eng_RegisterNumericWidgetClass

```c
void N64Eng_RegisterNumericWidgetClass(void);
```

Registers the event and draw handlers of the numeric widget class, 2917, with the screen manager.

Behavior:

- Makes the screen manager route events and draws for kind 2917 widgets to the numeric widget handlers.

### N64Eng_DispatchNumericWidgetEvent

```c
s32 N64Eng_DispatchNumericWidgetEvent(struct Tree *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

Calls the numeric widget handler whose event matches and whose actor kind equals the target's id or the 30000 wildcard.

Behavior:

- Finds the numeric widget handler that accepts the event for the target and runs it, returning its result or zero when none matches.

Parameters:

- `eventTarget`: tree node the event targets.
- `eventId`: event identifier to match.
- `eventCode`: first event argument passed to the handler.
- `eventValue`: second event argument passed to the handler.
- `repeatCount`: third event argument passed to the handler.

Returns: the handler's result, or zero when none matches.

### N64Eng_DrawNumericWidgetChildren

```c
void N64Eng_DrawNumericWidgetChildren(void *widget, Args args);
```

Draws the visible children of a numeric widget inside its clip rectangle and restores the previous clip.

Behavior:

- Draws the visible children of a numeric widget only inside its clip rectangle, then restores the clip that was set before.

Parameters:

- `widget`: numeric widget.
- `args`: draw context holding the origin, scale, flags and alpha.

### N64Eng_DecrementNumericWidget

```c
void N64Eng_DecrementNumericWidget(void *widgetStorage);
```

Steps a numeric widget's value down by one, wrapping to the maximum when wrapping is on, or stopping at the minimum.

Behavior:

- Lowers the widget value by one. At the minimum it wraps to the maximum when wrapping is on and otherwise stays put.

Parameters:

- `widgetStorage`: numeric widget record.

### N64Eng_IncrementNumericWidget

```c
void N64Eng_IncrementNumericWidget(void *widgetStorage);
```

Steps a numeric widget's value up by one, wrapping to the minimum when wrapping is on, or stopping at the maximum.

Behavior:

- Raises the widget value by one. At the maximum it wraps to the minimum when wrapping is on and otherwise stays put.

Parameters:

- `widgetStorage`: numeric widget record.

### N64Eng_SetLinkedCommand100

```c
int N64Eng_SetLinkedCommand100(struct CommandListController *object);
```

Resets the controller state and progress and gives every linked entry not of kind 8 the command 100.

Behavior:

- Restarts the controller and tells each linked entry except those of kind 8 to run command 100.

Parameters:

- `object`: command list controller.

Returns: always zero.

### N64Eng_SetLinkedCommand200

```c
int N64Eng_SetLinkedCommand200(struct CommandListController *object);
```

Resets the controller state and progress and gives every linked entry not of kind 8 the command 200.

Behavior:

- Restarts the controller and tells each linked entry except those of kind 8 to run command 200.

Parameters:

- `object`: command list controller.

Returns: always zero.

### N64Eng_SetLinkedCommand100WithSound

```c
s32 N64Eng_SetLinkedCommand100WithSound(struct CommandListController *commandListController);
```

Resets the controller state and progress, plays a sound and gives every linked entry not of kind 8 the command 100.

Behavior:

- Behaves like the plain command 100 reset and also plays the interface sound so the change is audible.

Parameters:

- `commandListController`: command list controller.

Returns: always zero.

### N64Eng_HandleNumericIncrement

```c
s32 N64Eng_HandleNumericIncrement(void *widgetStorage, s32 eventId, s32 eventPayload, s32 eventValue, s32 fifth);
```

Handles an increment event: resets the repeat state on a small repeat value and, on a press, steps the value up and plays a sound.

Behavior:

- Raises a numeric widget with a sound on each press, and restarts the hold repeat when the repeat count is small.

Parameters:

- `widgetStorage`: numeric widget record.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `eventValue`: event value, only 1 acts.
- `fifth`: repeat amount compared with the control repeat limit.

Returns: always zero.

### N64Eng_HandleNumericDecrement

```c
s32 N64Eng_HandleNumericDecrement(void *widgetStorage, s32 eventId, s32 eventPayload, s32 eventValue, s32 fifth);
```

Handles a decrement event: resets the repeat state on a small repeat value and, on a press, steps the value down and plays a sound.

Behavior:

- Lowers a numeric widget with a sound on each press, and restarts the hold repeat when the repeat count is small.

Parameters:

- `widgetStorage`: numeric widget record.
- `eventId`: unused event identifier.
- `eventPayload`: unused event data.
- `eventValue`: event value, only 1 acts.
- `fifth`: repeat amount compared with the control repeat limit.

Returns: always zero.

### N64Eng_CancelSelectionRepeat

```c
int N64Eng_CancelSelectionRepeat(void *object, int eventKind, unsigned int event, int subcode);
```

For an event of kind 3 with a subcode of 6 or 7, sets the controller state to 2 and clears its progress.

Behavior:

- Stops the hold repeat of a selection control when its release or cancel event arrives.

Parameters:

- `object`: command list controller.
- `eventKind`: unused event identifier.
- `event`: event word whose high 16 bits give the event kind.
- `subcode`: event subcode.

Returns: always zero.

### TickSelectionRepeat

```c
s32 TickSelectionRepeat(void *widget);
```

Counts ticks while the controller state is 0 or 1 and, after ten, steps the value down in state 0 or up in state 1.

Behavior:

- Waits ten ticks of a held selection control, then steps the widget one value in the held direction.

Parameters:

- `widget`: command list controller.

Returns: always zero.

### N64Eng_FreeNumericWidget

```c
s32 N64Eng_FreeNumericWidget(void *allocation);
```

Frees a numeric widget allocation.

Behavior:

- Returns the numeric widget's memory to the allocator, after which the widget must not be used.

Parameters:

- `allocation`: memory to free.

Returns: always zero.

---

## Related

- Uses: [record](../../../Include/Common/record.md), [resident_event_handler](../../../Include/Common/resident_event_handler.md), [statepair](../../../Include/Common/statepair.md), [texture](../../../Include/Common/texture.md), [numeric_widget_event_table](../../../Include/Data/Ui/numeric_widget_event_table.md), [ribbon_blend_resource_data](../../../Include/Data/Ui/ribbon_blend_resource_data.md), [rangenode](../../../Include/Render/rangenode.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md)
- Used By: [rectangle_draw](../../../Include/Common/rectangle_draw.md), [node](../../Frontend/node.md), [Source/Menu/Event/widget](../../Menu/Event/widget.md), [SM_SMngr](../Smos/SM_SMngr.md), [SM_Xlate](../Smos/SM_Xlate.md), [Source/Ui/Smos/menu](../Smos/menu.md), [smp_button](../Tsmos/Smp/smp_button.md), [smp_overlay](../Tsmos/Smp/smp_overlay.md), [smp_slider](../Tsmos/Smp/smp_slider.md), [initfrontendmenus](../Tsmos/initfrontendmenus.md), [tsmos_initializeeuropeanfrontend](../Tsmos/tsmos_initializeeuropeanfrontend.md), [tsmos_updatefrontend](../Tsmos/tsmos_updatefrontend.md), [Source/menu](../../menu.md)
- Related Blobs: none
