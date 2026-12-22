<!-- cakeunbake:generated, do not edit by hand -->

[Prev](E_SMem.md) | [Up](../../../Home.md) | [Next](../Smos/SM_SMngr.md)

# N64_Eng

Source: `Include/Ui/Quag/N64_Eng.h`, `Source/Ui/Quag/N64_Eng.c`

## Data

### struct CommandListController

```c
struct CommandListController
```

No docblock yet.

## Functions

### N64Eng_SetClipBounds

```c
void N64Eng_SetClipBounds(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
```

Sets the clip rectangle of numeric widgets: left, top, right and bottom edges.

### N64Eng_GetClipBounds

```c
void N64Eng_GetClipBounds(s32 *leftOut, s32 *topOut, s32 *rightOut, s32 *bottomOut);
```

No docblock yet.

### N64Eng_GetTimeSeconds

```c
f64 N64Eng_GetTimeSeconds(void);
```

No docblock yet.

### N64Eng_RenderNoop

```c
void N64Eng_RenderNoop(void);
```

Perform no operation.

### N64Eng_ResetRenderState

```c
void N64Eng_ResetRenderState(void);
```

No docblock yet.

### N64Eng_GetScreenSize

```c
void N64Eng_GetScreenSize(int *widthOut, int *heightOut);
```

Copy the global two-word record into the two output pointers.

### N64Eng_GetFrameCounter

```c
int N64Eng_GetFrameCounter(void);
```

No docblock yet.

### N64Eng_AdvanceFrameCounter

```c
void N64Eng_AdvanceFrameCounter(void);
```

Increment the global counter g_uiFrameCounter.

### N64Eng_RegisterNumericWidgetClass

```c
void N64Eng_RegisterNumericWidgetClass(void);
```

No docblock yet.

### N64Eng_DispatchNumericWidgetEvent

```c
s32 N64Eng_DispatchNumericWidgetEvent(struct Tree *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount);
```

No docblock yet.

### N64Eng_DrawNumericWidgetChildren

```c
void N64Eng_DrawNumericWidgetChildren(void *widget, Args args);
```

No docblock yet.

### N64Eng_DecrementNumericWidget

```c
void N64Eng_DecrementNumericWidget(void *widgetStorage);
```

No docblock yet.

### N64Eng_IncrementNumericWidget

```c
void N64Eng_IncrementNumericWidget(void *widgetStorage);
```

No docblock yet.

### N64Eng_SetLinkedCommand100

```c
int N64Eng_SetLinkedCommand100(struct CommandListController *object);
```

Reset the object state and mark non-type-eight linked records.

### N64Eng_SetLinkedCommand200

```c
int N64Eng_SetLinkedCommand200(struct CommandListController *object);
```

No docblock yet.

### N64Eng_SetLinkedCommand100WithSound

```c
s32 N64Eng_SetLinkedCommand100WithSound(struct CommandListController *commandListController);
```

No docblock yet.

### N64Eng_HandleNumericIncrement

```c
s32 N64Eng_HandleNumericIncrement(void *widgetStorage, s32 eventId, s32 eventPayload, s32 eventValue, s32 fifth);
```

No docblock yet.

### N64Eng_HandleNumericDecrement

```c
s32 N64Eng_HandleNumericDecrement(void *widgetStorage, s32 eventId, s32 eventPayload, s32 eventValue, s32 fifth);
```

No docblock yet.

### N64Eng_CancelSelectionRepeat

```c
int N64Eng_CancelSelectionRepeat(void *object, int eventKind, unsigned int event, int subcode);
```

Apply state two for event class three when the subcode is six or seven.

### TickSelectionRepeat

```c
s32 TickSelectionRepeat(void *widget);
```

No docblock yet.

### N64Eng_FreeNumericWidget

```c
s32 N64Eng_FreeNumericWidget(void *allocation);
```

No docblock yet.

---

## Related

- Uses: [record](../../../Include/Common/record.md), [statepair](../../../Include/Common/statepair.md), [numeric_widget_event_table](../../../Include/Data/Ui/numeric_widget_event_table.md), [ribbon_blend_resource_data](../../../Include/Data/Ui/ribbon_blend_resource_data.md), [Include/Menu/menu](../../../Include/Menu/menu.md), [rangenode](../../../Include/Render/rangenode.md), [engine_data_source](../../../Include/System/engine_data_source.md), [types](../../../Include/types.md)
- Used By: [rectangle_draw](../../../Include/Common/rectangle_draw.md), [node](../../Frontend/node.md), [Source/Menu/Event/widget](../../Menu/Event/widget.md), [SM_SMngr](../Smos/SM_SMngr.md), [SM_Xlate](../Smos/SM_Xlate.md), [Source/Ui/Smos/menu](../Smos/menu.md), [smp_button](../Tsmos/Smp/smp_button.md), [smp_overlay](../Tsmos/Smp/smp_overlay.md), [smp_slider](../Tsmos/Smp/smp_slider.md), [initfrontendmenus](../Tsmos/initfrontendmenus.md), [tsmos_initializeeuropeanfrontend](../Tsmos/tsmos_initializeeuropeanfrontend.md), [tsmos_updatefrontend](../Tsmos/tsmos_updatefrontend.md), [Source/menu](../../menu.md)
- Related Blobs: none
