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

Restores a previously saved engine clip rectangle.

Behavior:

- Sets the engine clip bounds to the four edges of the rectangle.

Parameters:

- `clip`: rectangle to restore, as returned earlier by the engine.

### Widget_OverlapsTextBatchForClear

```c
static inline s32 Widget_OverlapsTextBatchForClear(struct WidgetRect *area);
```

Reports whether an image area would be drawn over by text that is still queued.

Behavior:

- Compares the area with the area of each queued text batch, edges inclusive. Changes nothing.

Parameters:

- `area`: screen rectangle in pixels.

Returns: 1 when the area touches or overlaps a queued batch, otherwise 0.

### Widget_OverlapsTextBatchForDraw

```c
static inline s32 Widget_OverlapsTextBatchForDraw(struct WidgetRect *area);
```

Reports whether a gradient area would be drawn over by text that is still queued.

Behavior:

- Compares the area with the area of each queued text batch, edges inclusive. Changes nothing.

Parameters:

- `area`: screen rectangle in pixels.

Returns: 1 when the area touches or overlaps a queued batch, otherwise 0.

### textBegin

```c
static inline void textBegin(u8 font, u8 style);
```

Opens a text batch series for one font and style under the current clip rectangle.

Behavior:

- Saves the engine clip bounds and the font and style in the text batch globals, and loads that font's glyph buffer, letter spacing, line height and vertical offset.

Parameters:

- `font`: font index, read as a signed byte.
- `style`: style index, read as a signed byte.

### textOverlaps

```c
static inline s32 textOverlaps(BatchRec *next);
```

Reports whether a batch being built collides with text already queued.

Behavior:

- Compares the batch area with the area of each queued batch, edges inclusive. Changes nothing.

Parameters:

- `next`: batch whose area is already filled in and which is not yet counted in the queue.

Returns: 1 when it touches or overlaps a queued batch, otherwise 0.

### textClipChanged

```c
static inline s32 textClipChanged(struct WidgetRect *current);
```

Reports whether queued text was laid out under a different clip rectangle.

Behavior:

- Compares the four edges with the clip bounds saved for the queued batches. Changes nothing.

Parameters:

- `current`: clip rectangle now in effect.

Returns: 1 when any edge differs, otherwise 0.

### Widget_FlushTextBatches

```c
void Widget_FlushTextBatches(void);
```

Draws all queued text in one pass per glyph texture and empties the queue.

Behavior:

- Returns at once on an empty queue. Otherwise sets the text combine mode, applies the clip saved for the queue, loads each glyph texture once and draws its sprites from every batch, advancing the batch cursors. The previous clip is restored and the batch count becomes zero.

Invariants:

- The sprites of each queued batch are sorted by glyph index.

Note: When a glyph texture cannot be obtained, the batches that reach that glyph draw none of their remaining glyphs, because their cursors never advance past it.

### Widget_DrawImageWidget

```c
void Widget_DrawImageWidget(WidgetFrontendDrawImageWidget *widget, sm_dldc args);
```

Draws an image widget at the context alpha, keeping it in order with queued text.

Behavior:

- Does nothing when the widget is not visible or its clip area is empty. Narrows the clip when the widget has flag 0x200, flushes queued text that overlaps the area, draws the image tinted white at the context alpha, and restores the clip.

Parameters:

- `widget`: image widget to draw.
- `args`: draw context by value: parent origin, scale, flags and alpha from 0 to 255.

### Widget_DrawGradientWidget

```c
void Widget_DrawGradientWidget(WidgetLayout *widget, sm_dldc args);
```

Draws a rectangle shaded between the widget's four corner colours.

Behavior:

- Does nothing when the widget is not visible, all four corner alphas are zero or its clip area is empty. Narrows the clip when the widget has flag 0x200, flushes overlapping queued text, draws the gradient with each corner alpha scaled by the context alpha, and restores the clip.

Parameters:

- `widget`: gradient widget to draw, with corner colours packed as 0xAARRGGBB.
- `args`: draw context by value: parent origin, scale, flags and alpha from 0 to 255.

### Widget_DrawTextWidget

```c
void Widget_DrawTextWidget(TextWidget *widget, sm_dldc args);
```

Pointer hazard: Glyphs are indexed by character code minus 32 with no range check, so the string MUST hold only characters present in the font.
Pointer hazard: The sprites live in the high frame heap, so the queue MUST be flushed within the same frame.

Lays out a widget's string and queues its glyphs for the next text flush.

Behavior:

- Takes the widget text, or else the string of its string id, and draws nothing when it has neither. Chooses the disabled (flag 0x100), selected (flag 0x40) or normal font and style, aligns the string, and queues one sprite per glyph that is horizontally on screen. It flushes first when font, style or clip change or the new text overlaps queued text, and after the sixteenth batch.

Parameters:

- `widget`: text widget. Align bits 0 to 1 select left (0), centre (1) or right (2). Bits 2 to 3 select top (0), middle (4) or bottom (8).
- `args`: draw context by value: parent origin, scale, flags and alpha from 0 to 255.

Note: A font or style of -1 for the selected or disabled state falls back to the normal one.

### drawWidgetChoice

```c
static inline void drawWidgetChoice(DraftWidget *widget, sm_dldc args);
```

Draws the one child of a choice widget that matches its current state.

Behavior:

- Picks the disabled child when context flag 0x100 is set, else the selected child for flag 0x40, else the normal child. It draws that child with the child's own x and y cancelled out, so it sits at the choice widget's origin. Draws nothing when the widget is not visible or the child is missing.

Parameters:

- `widget`: choice widget.
- `args`: draw context by value: parent origin, scale, flags and alpha.

### drawWidgetResetGroup

```c
static inline void drawWidgetResetGroup(DraftWidget *widget, sm_dldc args);
```

Draws a group of type 2 after forcing the frontend render state to be set up again.

Behavior:

- Marks the render state uninitialised, then draws the visible children, clipped to the group when it has flag 0x200, and restores the clip. Draws nothing when the group is not visible or its clip area is empty.

Parameters:

- `widget`: group widget.
- `args`: draw context by value: parent origin, scale, flags and alpha.

### drawWidgetGroup

```c
static inline void drawWidgetGroup(DraftWidget *widget, sm_dldc args);
```

Draws the contents of a plain group widget.

Behavior:

- Draws the visible children, clipped to the group when it has flag 0x200, and restores the clip. Draws nothing when the group is not visible or its clip area is empty.

Parameters:

- `widget`: group widget.
- `args`: draw context by value: parent origin, scale, flags and alpha.

### Widget_DrawWidget

```c
void Widget_DrawWidget(DraftWidget *widget, sm_dldc args);
```

Sends a widget to the drawing routine of its type.

Behavior:

- Type 3 is an image, 4 text, 6 a gradient, 8 a choice, 2 and 1 groups. Any other type goes to its registered widget callback. Unless the type's handler flags have bit 0, the render state is reset before that call and a no-op command follows a nonzero result, and the frontend render state is marked uninitialised.

Parameters:

- `widget`: widget to draw.
- `args`: draw context by value: parent origin, scale, flags and alpha.

### Widget_ComputeWidgetBounds

```c
s32 Widget_ComputeWidgetBounds(struct WidgetRect *draw, struct WidgetRect *hit, WidgetLayout *widget, sm_dldc *ctx);
```

Folds a widget into the draw context and computes where it draws and where it can be hit.

Behavior:

- Merges the widget's flag bits and alpha into the context, halving the alpha for flag 1. For a visible result it writes both rectangles, applies context and widget scale, clamps the hit box to the viewport with a minimum size of one pixel, and moves the context origin and region to the draw rectangle.

Parameters:

- `draw`: receives the draw rectangle in screen pixels, not clamped to the viewport.
- `hit`: receives the clamped hit and clip box. Flags 0x800 and 0x400 choose whether it follows the widget scale and offset.
- `widget`: widget to measure.
- `ctx`: draw context, updated in place. Pass a copy to keep the parent values.

Returns: 1 when the widget has alpha, has the visible flag 8 and its hit box reaches the viewport, otherwise 0.

Note: The context flags and alpha are already changed when 0 is returned. Context flag 0x4000 stops the widget from adding its selected and disabled bits.

### Widget_DrawVisibleWidgetClipped

```c
void Widget_DrawVisibleWidgetClipped(Widget *widget, sm_dldc args);
```

Draws a top-level widget, holding the engine clip to its box when it asks for clipping.

Behavior:

- Does nothing for a hidden widget. Measures it on a copy of the context, narrows the clip when the resulting flags have 0x200, draws it with the unchanged context and restores the clip.

Parameters:

- `widget`: widget to draw.
- `args`: draw context by value: parent origin, scale, flags and alpha.

### Widget_DrawVisibleSiblings

```c
void Widget_DrawVisibleSiblings(Widget *node, sm_dldc event);
```

Draws a widget list, leaving out the hidden entries.

Behavior:

- Draws in list order every node that has the visible flag 8.

Parameters:

- `node`: first node of the list, or 0 for none.
- `event`: draw context handed unchanged to each draw.

### Widget_ResetTextClipBounds

```c
void Widget_ResetTextClipBounds(void);
```

Ends a screen's text drawing and opens the text clip to the full viewport again.

Behavior:

- Flushes the queued text, then sets the saved text clip bounds to the viewport.

### Widget_SetWidgetFlag08

```c
void Widget_SetWidgetFlag08(void *object, int enabled);
```

Shows or hides a widget.

Behavior:

- Sets or clears flag bit 3, the visible flag, and keeps the other bits.

Parameters:

- `object`: widget to change.
- `enabled`: nonzero shows the widget, zero hides it.

### Widget_SetWidgetFlag01

```c
void Widget_SetWidgetFlag01(struct Widget *record, int enable);
```

Dims or restores a widget.

Behavior:

- Sets or clears flag bit 0, which halves the widget's alpha when drawn, and keeps the other bits.

Parameters:

- `record`: widget to change.
- `enable`: nonzero sets the flag, zero clears it.

### Widget_SetWidgetFlag40

```c
void Widget_SetWidgetFlag40(void *object, int enabled);
```

Marks or unmarks a widget as selected.

Behavior:

- Sets or clears flag bit 6, which picks the selected font, style and choice child, and keeps the other bits.

Parameters:

- `object`: widget to change.
- `enabled`: nonzero sets the flag, zero clears it.

### Widget_SetWidgetFlag100

```c
void Widget_SetWidgetFlag100(void *object, int enable);
```

Marks or unmarks a widget as disabled.

Behavior:

- Sets or clears flag bit 8, which picks the disabled font, style and choice child, and keeps the other bits.

Parameters:

- `object`: widget to change.
- `enable`: nonzero sets the flag, zero clears it.

### Widget_SetPairValues

```c
void Widget_SetPairValues(struct MenuWidget *record, s16 first, s16 second);
```

Writes the two adjacent 16-bit fields at byte offset 0x14 of a record.

Behavior:

- Stores the two values and changes nothing else.

Parameters:

- `record`: record to change.
- `first`: value for the field at offset 0x14.
- `second`: value for the field at offset 0x16.

### Widget_FindWidgetAtPoint

```c
void Widget_FindWidgetAtPoint(Widget **hit, Widget *node, sm_dldc args, s32 px, s32 py);
```

Finds the widget under a screen point, preferring whatever is drawn last.

Behavior:

- Searches later siblings first, then children, then the node itself, adding each node's x and y to the origin on the way down. A node is accepted when its id is not -1, the point is inside its rectangle, edges inclusive, and its kind has a registered handler.

Parameters:

- `hit`: receives the accepted node. It MUST be 0 on entry, since a nonzero value ends the search at once.
- `node`: first node to search, which MUST NOT be 0.
- `args`: draw context by value whose x and y are the parent origin in pixels.
- `px`: screen x of the point.
- `py`: screen y of the point.

Note: Neither the visible flag nor the widget scale is taken into account.

### Widget_CollectSiblingFlags

```c
s32 Widget_CollectSiblingFlags(struct WidgetNode *node);
```

Gathers the flag bits present anywhere on a parent chain.

Behavior:

- ORs the flags of every node along the parent links. Changes nothing.

Parameters:

- `node`: widget the walk starts at, or 0 for none.

Returns: the union of the flag halfwords, zero for an empty chain.

### Widget_AnyVisibleSibling

```c
s32 Widget_AnyVisibleSibling(struct WidgetNode *node);
```

Reports whether anything on a parent chain would be drawn.

Behavior:

- Checks flag bit 3 up the chain. Changes nothing.

Parameters:

- `node`: widget the walk starts at, or 0 for none.

Returns: 1 when at least one node is visible, otherwise 0.

### Widget_AnySiblingFlag01

```c
s32 Widget_AnySiblingFlag01(struct WidgetNode *node);
```

Reports whether a parent chain holds a dimmed widget.

Behavior:

- Checks flag bit 0 up the chain. Changes nothing.

Parameters:

- `node`: widget the walk starts at, or 0 for none.

Returns: 1 when at least one node has the flag, otherwise 0.

### Widget_AnySiblingFlag40

```c
s32 Widget_AnySiblingFlag40(struct WidgetNode *node);
```

Reports whether a parent chain holds a selected widget.

Behavior:

- Checks flag bit 6 up the chain. Changes nothing.

Parameters:

- `node`: widget the walk starts at, or 0 for none.

Returns: 1 when at least one node has the flag, otherwise 0.

### Widget_ListHasFlag100

```c
s32 Widget_ListHasFlag100(struct WidgetNode *node);
```

Reports whether a parent chain holds a disabled widget.

Behavior:

- Checks flag bit 8 up the chain. Changes nothing. Menus use it to skip entries that cannot be chosen.

Parameters:

- `node`: widget the walk starts at, or 0 for none.

Returns: 1 when at least one node has the flag, otherwise 0.

### Widget_SumNodeOffsets

```c
void Widget_SumNodeOffsets(struct Widget *node, s32 *x, s32 *y);
```

Gets a widget's position relative to the root by walking up its parents.

Behavior:

- Adds the x and y of the node and of every ancestor on its parent chain and writes both totals.

Parameters:

- `node`: widget to locate, which MUST NOT be 0.
- `x`: receives the summed horizontal offset in pixels.
- `y`: receives the summed vertical offset in pixels.

### Frontend_ReturnZeroCallback

```c
s32 Frontend_ReturnZeroCallback(void);
```

Placeholder callback that reports nothing happened.

Behavior:

- Has no effects.

Returns: always zero.

### Frontend_DrawEuropeanClippedChildren

```c
void Frontend_DrawEuropeanClippedChildren(MenuWidget *widget, sm_dldc args);
```

Widget draw routine that clips the children to the widget's box, built for eu-x.

Behavior:

- Draws nothing when the widget is not visible. Narrows the clip when the widget has flag 0x200, draws the visible children and restores the clip.

Parameters:

- `widget`: parent widget.
- `args`: draw context by value: parent origin, scale, flags and alpha.

Note: The result of the clip intersection is ignored, so the children are drawn even when nothing of the box lies inside the old clip.

### Frontend_DrawChildListWithClip

```c
void Frontend_DrawChildListWithClip(MenuWidget *widget, sm_dldc args);
```

Widget draw routine that clips the children to the widget's box, built for us-rev1.

Behavior:

- Draws nothing when the widget is not visible. Narrows the clip when the widget has flag 0x200, draws the visible children and restores the clip.

Parameters:

- `widget`: parent widget.
- `args`: draw context by value: parent origin, scale, flags and alpha.

Note: The result of the clip intersection is ignored, so the children are drawn even when nothing of the box lies inside the old clip.

---

## Related

- Uses: [archive_chunk_images](../../Include/Common/archive_chunk_images.md), [rectangle_draw](../../Include/Common/rectangle_draw.md), [resident_event_handler](../../Include/Common/resident_event_handler.md), [texture](../../Include/Common/texture.md), [widget_layouts](../../Include/Frontend/widget_layouts.md), [player_updatefragtagselection_data](../../Include/Gfx/player_updatefragtagselection_data.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
