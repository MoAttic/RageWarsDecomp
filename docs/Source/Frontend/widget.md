<!-- cakeunbake:generated, do not edit by hand -->

[Prev](timed_transition.md) | [Up](../../Home.md) | [Next](Node/node_resource_and_collision_link_data.md)

# widget

Source: `Source/Frontend/widget.c`

## Data

### struct DraftWidget

```c
struct DraftWidget
```

No docblock yet.

## Functions

### Widget_RestoreClipBounds

```c
static inline void Widget_RestoreClipBounds(struct WidgetRect *clip);
```

No docblock yet.

### Widget_OverlapsTextBatchForClear

```c
static inline s32 Widget_OverlapsTextBatchForClear(struct WidgetRect *area);
```

No docblock yet.

### Widget_OverlapsTextBatchForDraw

```c
static inline s32 Widget_OverlapsTextBatchForDraw(struct WidgetRect *area);
```

No docblock yet.

### textBegin

```c
static inline void textBegin(u8 font, u8 style);
```

No docblock yet.

### textOverlaps

```c
static inline s32 textOverlaps(BatchRec *next);
```

No docblock yet.

### textClipChanged

```c
static inline s32 textClipChanged(struct WidgetRect *current);
```

No docblock yet.

### Widget_FlushTextBatches

```c
void Widget_FlushTextBatches(void);
```

No docblock yet.

### Widget_DrawImageWidget

```c
void Widget_DrawImageWidget(WidgetFrontendDrawImageWidget *widget, sm_dldc args);
```

No docblock yet.

### Widget_DrawGradientWidget

```c
void Widget_DrawGradientWidget(WidgetLayout *widget, sm_dldc args);
```

No docblock yet.

### Widget_DrawTextWidget

```c
void Widget_DrawTextWidget(TextWidget *widget, sm_dldc args);
```

No docblock yet.

### drawWidgetChoice

```c
static inline void drawWidgetChoice(DraftWidget *widget, sm_dldc args);
```

No docblock yet.

### drawWidgetResetGroup

```c
static inline void drawWidgetResetGroup(DraftWidget *widget, sm_dldc args);
```

No docblock yet.

### drawWidgetGroup

```c
static inline void drawWidgetGroup(DraftWidget *widget, sm_dldc args);
```

No docblock yet.

### Widget_DrawWidget

```c
void Widget_DrawWidget(DraftWidget *widget, sm_dldc args);
```

No docblock yet.

### Widget_ComputeWidgetBounds

```c
s32 Widget_ComputeWidgetBounds(struct WidgetRect *draw, struct WidgetRect *hit, WidgetLayout *widget, sm_dldc *ctx);
```

No docblock yet.

### Widget_DrawVisibleWidgetClipped

```c
void Widget_DrawVisibleWidgetClipped(Widget *widget, sm_dldc args);
```

No docblock yet.

### Widget_DrawVisibleSiblings

```c
void Widget_DrawVisibleSiblings(Widget *node, sm_dldc event);
```

No docblock yet.

### Widget_ResetTextClipBounds

```c
void Widget_ResetTextClipBounds(void);
```

No docblock yet.

### Widget_SetWidgetFlag08

```c
void Widget_SetWidgetFlag08(void *object, int enabled);
```

No docblock yet.

### Widget_SetWidgetFlag01

```c
void Widget_SetWidgetFlag01(struct Widget *record, int enable);
```

No docblock yet.

### Widget_SetWidgetFlag40

```c
void Widget_SetWidgetFlag40(void *object, int enabled);
```

No docblock yet.

### Widget_SetWidgetFlag100

```c
void Widget_SetWidgetFlag100(void *object, int enable);
```

No docblock yet.

### Widget_SetPairValues

```c
void Widget_SetPairValues(struct Pair14 *record, s16 first, s16 second);
```

No docblock yet.

### Widget_FindWidgetAtPoint

```c
void Widget_FindWidgetAtPoint(WidgetPointHitView **hit, WidgetPointHitView *node, sm_dldc args, s32 px, s32 py);
```

No docblock yet.

### Widget_CollectSiblingFlags

```c
s32 Widget_CollectSiblingFlags(struct WidgetNode *node);
```

No docblock yet.

### Widget_AnyVisibleSibling

```c
s32 Widget_AnyVisibleSibling(struct WidgetNode *node);
```

No docblock yet.

### Widget_AnySiblingFlag01

```c
s32 Widget_AnySiblingFlag01(struct WidgetNode *node);
```

No docblock yet.

### Widget_AnySiblingFlag40

```c
s32 Widget_AnySiblingFlag40(struct WidgetNode *node);
```

No docblock yet.

### Widget_ListHasFlag100

```c
s32 Widget_ListHasFlag100(struct WidgetNode *node);
```

No docblock yet.

### Widget_SumNodeOffsets

```c
void Widget_SumNodeOffsets(struct WidgetAncestorOffsetView *node, s32 *x, s32 *y);
```

No docblock yet.

### Frontend_ReturnZeroCallback

```c
s32 Frontend_ReturnZeroCallback(void);
```

No docblock yet.

### Frontend_DrawEuropeanClippedChildren

```c
void Frontend_DrawEuropeanClippedChildren(MenuWidget *widget, sm_dldc args);
```

No docblock yet.

### Frontend_DrawChildListWithClip

```c
void Frontend_DrawChildListWithClip(MenuWidget *widget, sm_dldc args);
```

No docblock yet.

---

## Related

- Uses: [widget_texture_retention](../../Include/Common/widget_texture_retention.md), [player_updatefragtagselection_data](../../Include/Gfx/player_updatefragtagselection_data.md)
- Used By: none
- Related Blobs: none
