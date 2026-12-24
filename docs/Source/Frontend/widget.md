<!-- cakeunbake:generated, do not edit by hand -->

[Prev](timed_transition.md) | [Up](../../Home.md) | [Next](Node/node_resource_and_collision_link_data.md)

# widget

Source: `Source/Frontend/widget.c`

## Data

None.

## Functions

### Widget_RestoreClipBounds

```c
static inline void Widget_RestoreClipBounds(struct WidgetRect *clip);
```

Sets the engine clip rectangle back to the given rectangle.

Parameters:

- `clip`: rectangle to restore.

### Widget_OverlapsTextBatchForClear

```c
static inline s32 Widget_OverlapsTextBatchForClear(struct WidgetRect *area);
```

Tests whether an area overlaps the area of any queued text batch, before an image is drawn.

Parameters:

- `area`: screen rectangle to test.

Returns: 1 when it overlaps a batch, otherwise 0.

### Widget_OverlapsTextBatchForDraw

```c
static inline s32 Widget_OverlapsTextBatchForDraw(struct WidgetRect *area);
```

Tests whether an area overlaps the area of any queued text batch, before a gradient is drawn.

Parameters:

- `area`: screen rectangle to test.

Returns: 1 when it overlaps a batch, otherwise 0.

### textBegin

```c
static inline void textBegin(u8 font, u8 style);
```

Starts a text batch for a font and style: saves the current clip bounds and loads the font's glyph buffer, spacing, line height and vertical offset.

Parameters:

- `font`: font index.
- `style`: style index.

### textOverlaps

```c
static inline s32 textOverlaps(BatchRec *next);
```

Tests whether the area of a new batch overlaps any queued text batch.

Parameters:

- `next`: batch whose area is tested.

Returns: 1 when it overlaps a queued batch, otherwise 0.

### textClipChanged

```c
static inline s32 textClipChanged(struct WidgetRect *current);
```

Tests whether the current clip rectangle differs from the one the queued text batches use.

Parameters:

- `current`: clip rectangle to compare.

Returns: 1 when any edge differs, otherwise 0.

### Widget_FlushTextBatches

```c
void Widget_FlushTextBatches(void);
```

Draws the queued text sprite batches page by page, loading each glyph texture once and restoring the clip rectangle, then empties the queue.

Behavior:

- Draws every queued text batch and empties the queue. The clip rectangle is the same afterwards.

### Widget_DrawImageWidget

```c
void Widget_DrawImageWidget(WidgetFrontendDrawImageWidget *widget, sm_dldc args);
```

Draws an image widget as a textured rectangle at its alpha, with optional clipping, flushing overlapping text first.

Behavior:

- Draws the widget's image as a textured rectangle at its alpha, clipped when the widget asks for it. Queued text is drawn first so the order stays correct.

Parameters:

- `widget`: image widget to draw.
- `args`: draw context holding the origin, scale, flags and alpha.

### Widget_DrawGradientWidget

```c
void Widget_DrawGradientWidget(WidgetLayout *widget, sm_dldc args);
```

Draws a gradient widget as a four-colour rectangle scaled by the context alpha, skipping it when every corner is transparent.

Behavior:

- Draws the widget as a rectangle shaded between four corner colours, faded by the context alpha. A fully transparent widget draws nothing.

Parameters:

- `widget`: gradient widget to draw.
- `args`: draw context holding the origin, scale, flags and alpha.

### Widget_DrawTextWidget

```c
void Widget_DrawTextWidget(TextWidget *widget, sm_dldc args);
```

Lays out a text widget's string by alignment, queues its glyph sprites as a text batch in the current font and flushes when 16 batches are queued.

Behavior:

- Lays out the widget's string by its alignment and queues it for drawing in the current font. The queue is flushed when it fills.

Parameters:

- `widget`: text widget to draw.
- `args`: draw context holding the origin, scale, flags and alpha.

### drawWidgetChoice

```c
static inline void drawWidgetChoice(DraftWidget *widget, sm_dldc args);
```

Draws the child of a choice widget that matches the context flags: disabled, selected or normal.

Parameters:

- `widget`: choice widget.
- `args`: draw context holding the origin, scale, flags and alpha.

### drawWidgetResetGroup

```c
static inline void drawWidgetResetGroup(DraftWidget *widget, sm_dldc args);
```

Resets the render state, then draws the visible children of a group widget inside its clip rectangle.

Parameters:

- `widget`: group widget.
- `args`: draw context holding the origin, scale, flags and alpha.

### drawWidgetGroup

```c
static inline void drawWidgetGroup(DraftWidget *widget, sm_dldc args);
```

Draws the visible children of a group widget inside its clip rectangle.

Parameters:

- `widget`: group widget.
- `args`: draw context holding the origin, scale, flags and alpha.

### Widget_DrawWidget

```c
void Widget_DrawWidget(DraftWidget *widget, sm_dldc args);
```

Draws a widget by its type: image, text, gradient, choice or group, or the registered callback for other types.

Behavior:

- Draws a widget with the routine that fits its type. Types without a built in routine use the registered callback.

Parameters:

- `widget`: widget to draw.
- `args`: draw context holding the origin, scale, flags and alpha.

### Widget_ComputeWidgetBounds

```c
s32 Widget_ComputeWidgetBounds(struct WidgetRect *draw, struct WidgetRect *hit, WidgetLayout *widget, sm_dldc *ctx);
```

Applies a widget's flags, opacity and scale to the draw context and computes its draw rectangle and clipped hit box.

Behavior:

- Works out where a widget draws and which part of it responds to hits, after its flags, opacity and scale are applied to the draw context.

Parameters:

- `draw`: receives the draw rectangle.
- `hit`: receives the hit box, clipped to the screen.
- `widget`: widget to measure.
- `ctx`: draw context that is updated.

Returns: 1 when the widget is visible, and the context origin then moves to the draw rectangle, otherwise 0.

### Widget_DrawVisibleWidgetClipped

```c
void Widget_DrawVisibleWidgetClipped(Widget *widget, sm_dldc args);
```

Draws a visible widget inside its clip rectangle and restores the previous clip.

Behavior:

- Draws a visible widget inside its clip rectangle. The earlier clip comes back afterwards.

Parameters:

- `widget`: widget to draw.
- `args`: draw context holding the origin, scale, flags and alpha.

### Widget_DrawVisibleSiblings

```c
void Widget_DrawVisibleSiblings(Widget *node, sm_dldc event);
```

Draws every node of a sibling list whose visible flag is set.

Behavior:

- Draws every visible node in a sibling list and skips the hidden ones.

Parameters:

- `node`: first node of the list.
- `event`: draw context passed to each draw.

### Widget_ResetTextClipBounds

```c
void Widget_ResetTextClipBounds(void);
```

Flushes the queued text and resets the text clip bounds to the full viewport.

Behavior:

- Draws any queued text and widens the text clip to the whole viewport.

### Widget_SetWidgetFlag08

```c
void Widget_SetWidgetFlag08(void *object, int enabled);
```

Sets or clears the visible flag, bit 3, of a widget.

Behavior:

- Shows or hides the widget by setting or clearing its visible flag.

Parameters:

- `object`: widget to change.
- `enabled`: nonzero sets the flag, zero clears it.

### Widget_SetWidgetFlag01

```c
void Widget_SetWidgetFlag01(struct Widget *record, int enable);
```

Sets or clears bit 0 of a widget's flags.

Behavior:

- Sets or clears the first flag bit of the widget and leaves the other flags as they were.

Parameters:

- `record`: widget to change.
- `enable`: nonzero sets the flag, zero clears it.

### Widget_SetWidgetFlag40

```c
void Widget_SetWidgetFlag40(void *object, int enabled);
```

Sets or clears bit 6 of a widget's flags.

Behavior:

- Sets or clears flag bit 6 of the widget and leaves the other flags as they were.

Parameters:

- `object`: widget to change.
- `enabled`: nonzero sets the flag, zero clears it.

### Widget_SetWidgetFlag100

```c
void Widget_SetWidgetFlag100(void *object, int enable);
```

Sets or clears bit 8 of a widget's flags.

Behavior:

- Sets or clears flag bit 8 of the widget and leaves the other flags as they were.

Parameters:

- `object`: widget to change.
- `enable`: nonzero sets the flag, zero clears it.

### Widget_SetPairValues

```c
void Widget_SetPairValues(struct Pair14 *record, s16 first, s16 second);
```

Stores two halfwords in a record.

Behavior:

- Stores two 16 bit values in the record.

Parameters:

- `record`: record to change.
- `first`: value stored in the first field.
- `second`: value stored in the second field.

### Widget_FindWidgetAtPoint

```c
void Widget_FindWidgetAtPoint(Widget **hit, Widget *node, sm_dldc args, s32 px, s32 py);
```

Hit-tests a widget tree at a point, searching later siblings, then children, then the node itself, and records the first accepted node.

Behavior:

- Finds the widget under a screen point, trying later siblings, then children, then the node itself. The first widget that accepts the point is stored in the hit pointer.

Parameters:

- `hit`: receives the found node, and a set value stops the search.
- `node`: node to search from.
- `args`: draw context whose origin is offset down the tree.
- `px`: point x.
- `py`: point y.

### Widget_CollectSiblingFlags

```c
s32 Widget_CollectSiblingFlags(struct WidgetNode *node);
```

Combines the flags of every node in a sibling list.

Behavior:

- Returns the flags of every node in a sibling list merged into one value.

Parameters:

- `node`: first node of the list.

Returns: the union of the flag halfwords.

### Widget_AnyVisibleSibling

```c
s32 Widget_AnyVisibleSibling(struct WidgetNode *node);
```

Tests whether any node in a sibling list has the visible flag, bit 3.

Behavior:

- Returns nonzero when at least one node in the sibling list is visible.

Parameters:

- `node`: first node of the list.

Returns: 1 when one does, otherwise 0.

### Widget_AnySiblingFlag01

```c
s32 Widget_AnySiblingFlag01(struct WidgetNode *node);
```

Tests whether any node in a sibling list has bit 0 set.

Behavior:

- Returns nonzero when at least one node in the sibling list has the first flag bit set.

Parameters:

- `node`: first node of the list.

Returns: 1 when one does, otherwise 0.

### Widget_AnySiblingFlag40

```c
s32 Widget_AnySiblingFlag40(struct WidgetNode *node);
```

Tests whether any node in a sibling list has bit 6 set.

Behavior:

- Returns nonzero when at least one node in the sibling list has flag bit 6 set.

Parameters:

- `node`: first node of the list.

Returns: 1 when one does, otherwise 0.

### Widget_ListHasFlag100

```c
s32 Widget_ListHasFlag100(struct WidgetNode *node);
```

Tests whether any node in a sibling list has bit 8 set.

Behavior:

- Returns nonzero when at least one node in the sibling list has flag bit 8 set.

Parameters:

- `node`: first node of the list.

Returns: 1 when one does, otherwise 0.

### Widget_SumNodeOffsets

```c
void Widget_SumNodeOffsets(struct Widget *node, s32 *x, s32 *y);
```

Sums the x and y offsets along a linked list starting at a node.

Behavior:

- Adds the horizontal and vertical offsets of a node and every linked node after it into the two outputs.

Parameters:

- `node`: first node of the list.
- `x`: receives the x total.
- `y`: receives the y total.

### Frontend_ReturnZeroCallback

```c
s32 Frontend_ReturnZeroCallback(void);
```

Callback placeholder that does nothing.

Behavior:

- Does nothing and returns zero.

Returns: always zero.

### Frontend_DrawEuropeanClippedChildren

```c
void Frontend_DrawEuropeanClippedChildren(MenuWidget *widget, sm_dldc args);
```

Draws the visible children of a widget inside its clip rectangle and restores the previous clip.

Behavior:

- Draws the visible children of the widget inside its clip rectangle. The earlier clip comes back afterwards.

Parameters:

- `widget`: parent widget.
- `args`: draw context holding the origin, scale, flags and alpha.

### Frontend_DrawChildListWithClip

```c
void Frontend_DrawChildListWithClip(MenuWidget *widget, sm_dldc args);
```

Draws the visible children of a widget inside its clip rectangle and restores the previous clip.

Behavior:

- Draws the visible children of the widget inside its clip rectangle. The earlier clip comes back afterwards.

Parameters:

- `widget`: parent widget.
- `args`: draw context holding the origin, scale, flags and alpha.

---

## Related

- Uses: [rectangle_draw](../../Include/Common/rectangle_draw.md), [resident_event_handler](../../Include/Common/resident_event_handler.md), [texture](../../Include/Common/texture.md), [widget_texture_retention](../../Include/Common/widget_texture_retention.md), [widget_layouts](../../Include/Frontend/widget_layouts.md), [player_updatefragtagselection_data](../../Include/Gfx/player_updatefragtagselection_data.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
