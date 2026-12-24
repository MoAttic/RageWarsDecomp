<!-- cakeunbake:generated, do not edit by hand -->

[Prev](floatconvert.md) | [Up](../../Home.md) | [Next](identifier.md)

# gfx

Source: `Source/Menu/gfx.c`

## Data

None.

## Functions

### sync_rect

```c
static inline void sync_rect(void);
```

Emits a pipeline sync unless one was already sent for this batch.

### emit_rect

```c
static inline void emit_rect(unsigned int w0, unsigned int w1);
```

Appends a raw command to the display list.

Parameters:

- `w0`: First command word.
- `w1`: Second command word.

### emitTextureState_rect

```c
static inline void emitTextureState_rect(s32 on);
```

Appends a texture command that turns sampling on or off with both scale factors at 0x8000, which is 1.0.

Parameters:

- `on`: Nonzero to turn sampling on.

### beginFrame_rect

```c
static inline void beginFrame_rect(void);
```

Emits the first pipeline sync of a batch and marks it as sent.

### Rect_DrawRect

```c
void Rect_DrawRect(f32 x, f32 y, f32 z, f32 width, f32 height, u32 color);
```

Draws a filled rectangle.

Behavior:

- Draws the rectangle through the clipped image path with the full texture area, so the clip bounds apply.

Parameters:

- `x`: left edge.
- `y`: top edge.
- `z`: depth.
- `width`: rectangle width.
- `height`: rectangle height.
- `color`: fill color.

### Rect_DrawGradientRectangle

```c
void Rect_DrawGradientRectangle(f32 x, f32 y, s32 depth, f32 z, f32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
```

Draws a rectangle with a four color gradient.

Behavior:

- Sets the shaded render and combine modes first and then draws the rectangle with the corner colors.

Parameters:

- `x`: left edge.
- `y`: top edge.
- `depth`: depth value.
- `z`: rectangle width.
- `a4`: rectangle height.
- `a5`: first corner color.
- `a6`: second corner color.
- `a7`: third corner color.
- `a8`: fourth corner color.

### Rect_ResetRenderState

```c
void Rect_ResetRenderState(void);
```

Clears the cached render state.

Behavior:

- Forgets every cached combine, tile and render mode, so the next draw reloads them. It does nothing when the state is already clear.

### Rect_SetTexturePerspectiveMode

```c
void Rect_SetTexturePerspectiveMode(s32 mode);
```

Selects the texture filtering and perspective mode.

Behavior:

- Does nothing when the mode is already active, and otherwise emits the other mode command for it after a pipe sync.

Parameters:

- `mode`: texture tile mode.

### Rect_SetTextureMode

```c
void Rect_SetTextureMode(s32 mode);
```

Selects the texture render mode.

Behavior:

- Falls back to mode 14 when translucency is off, ignores a mode that is already active and otherwise emits the render mode command after a pipe sync.

Parameters:

- `mode`: texture render mode.

### Rect_SyncPipeline

```c
void Rect_SyncPipeline(void);
```

Emits a pipe sync once.

Behavior:

- Adds a pipe sync to the display list unless one is already pending.

### Rect_ResetPipelineSync

```c
void Rect_ResetPipelineSync(void);
```

Clears the pending pipe sync flag.

Behavior:

- Lets the next state change emit a new pipe sync.

### Rect_SetPackedColor

```c
void Rect_SetPackedColor(u32 color);
```

Sets the color used for rectangles.

Behavior:

- Does nothing when the color is already set, and otherwise emits the fill color command.

Parameters:

- `color`: packed color.

### Rect_EmitTextureRect

```c
void Rect_EmitTextureRect(s32 left, s32 top, s32 right, s32 bottom, f32 startU, f32 startV, f32 endU, f32 endV);
```

Emits a texture rectangle command.

Behavior:

- Converts the edges and texture coordinates to the fixed point values of the command and appends it to the display list.

Parameters:

- `left`: left edge in screen pixels.
- `top`: top edge in screen pixels.
- `right`: right edge in screen pixels.
- `bottom`: bottom edge in screen pixels.
- `startU`: left texture coordinate.
- `startV`: top texture coordinate.
- `endU`: right texture coordinate.
- `endV`: bottom texture coordinate.

### Gfx_GetNormalizedCounter

```c
f64 Gfx_GetNormalizedCounter(void);
```

Reads the system timer in seconds.

Behavior:

- Divides the hardware counter by the counter frequency.

Returns: the elapsed time as a double.

### Gfx_GetConvertedCounterRatio

```c
f64 Gfx_GetConvertedCounterRatio(void);
```

Reads the system timer in seconds.

Behavior:

- Divides the hardware counter by the counter frequency.

Returns: the elapsed time as a double.

---

## Related

- Uses: [rectangle_draw](../../Include/Common/rectangle_draw.md), [resident_event_handler](../../Include/Common/resident_event_handler.md), [texture](../../Include/Common/texture.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
