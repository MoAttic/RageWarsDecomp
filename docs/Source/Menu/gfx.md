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

Emits a pipe sync unless one is already recorded as sent.

Behavior:

- When g_combinePipelineSyncPending is 0, sets it to 1 and appends gDPPipeSync to the display list.

### emit_rect

```c
static inline void emit_rect(unsigned int w0, unsigned int w1);
```

Appends a raw two word command to the display list.

Behavior:

- Writes the words at g_displayListCursor and advances the cursor.

Parameters:

- `w0`: first command word.
- `w1`: second command word.

### emitTextureState_rect

```c
static inline void emitTextureState_rect(s32 on);
```

Appends a gSPTexture command for the render tile with both scale factors 0x8000.

Behavior:

- Writes one command and advances g_displayListCursor.

Parameters:

- `on`: G_ON or G_OFF to enable or disable texturing.

### beginFrame_rect

```c
static inline void beginFrame_rect(void);
```

Appends a pipe sync and records it as sent.

Behavior:

- Sets g_combinePipelineSyncPending to 1 and writes gDPPipeSync at the display list cursor, without testing the flag.

### Rect_DrawRect

```c
void Rect_DrawRect(f32 x, f32 y, f32 z, f32 width, f32 height, u32 color);
```

Draws a colored rectangle that samples the whole bound image, honoring the clip bounds.

Behavior:

- Calls Combine_DrawClippedImageRectangle with texture coordinates from 0 to g_fullImageTextureCoordinate, which updates the render state and appends display list commands.

Parameters:

- `x`: left edge in screen pixels.
- `y`: top edge in screen pixels.
- `z`: depth, passed on to a parameter the callee does not use.
- `width`: rectangle width in pixels.
- `height`: rectangle height in pixels.
- `color`: packed color.

### Rect_DrawGradientRectangle

```c
void Rect_DrawGradientRectangle(f32 x, f32 y, s32 depth, f32 z, f32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
```

Draws an untextured rectangle with a color per corner.

Behavior:

- Clears the textured rectangle and pipe sync flags, selects render mode 12, combine mode 5, no texture perspective and texturing off, then, only when the texturing render switch is 0, draws the clipped gradient quad.

Parameters:

- `x`: left edge in screen pixels.
- `y`: top edge in screen pixels.
- `depth`: not used.
- `z`: rectangle width in pixels.
- `a4`: rectangle height in pixels.
- `a5`: top left color.
- `a6`: top right color.
- `a7`: bottom left color.
- `a8`: bottom right color.

### Rect_ResetRenderState

```c
void Rect_ResetRenderState(void);
```

Invalidates the cached render state so that later draws emit it again.

Behavior:

- When g_combineRenderStateEnabled is nonzero, clears it and the cached combine, tile, primitive, render, texture, state word, palette, color and textured rectangle values. Otherwise does nothing. Emits no commands.

### Rect_SetTexturePerspectiveMode

```c
void Rect_SetTexturePerspectiveMode(s32 mode);
```

Switches texture perspective correction on or off.

Behavior:

- Does nothing when mode matches g_combineTextureTileMode. Otherwise stores it, emits a pipe sync if none is recorded, and appends gDPSetTexturePersp for mode 6 or 7.

Parameters:

- `mode`: 6 for perspective correction, 7 for none; other values only update the cache.

### Rect_SetTextureMode

```c
void Rect_SetTextureMode(s32 mode);
```

Switches RSP texturing on or off.

Behavior:

- Forces mode 14 when the translucency render switch is off. Does nothing when mode matches g_combineTextureRenderMode; otherwise stores it, emits a pipe sync if none is recorded, and appends gSPTexture for 13 or 14.

Parameters:

- `mode`: 13 for texturing on, 14 for off; other values only update the cache.

### Rect_SyncPipeline

```c
void Rect_SyncPipeline(void);
```

Emits a pipe sync unless one is already recorded.

Behavior:

- When g_combinePipelineSyncPending is 0, sets it to 1 and appends gDPPipeSync.

### Rect_ResetPipelineSync

```c
void Rect_ResetPipelineSync(void);
```

Forgets that a pipe sync was sent.

Behavior:

- Clears g_combinePipelineSyncPending, so the next state change emits a new sync.

### Rect_SetPackedColor

```c
void Rect_SetPackedColor(u32 color);
```

Sets the environment and primitive colors for rectangle drawing from one packed color.

Behavior:

- Does nothing when color matches g_combineRectangleColor. Otherwise stores it and appends an environment color command (RGB, alpha 0) and a primitive color command (RGB and alpha), without a pipe sync.

Parameters:

- `color`: color as 0xAARRGGBB.

### Rect_EmitTextureRect

```c
void Rect_EmitTextureRect(s32 left, s32 top, s32 right, s32 bottom, f32 startU, f32 startV, f32 endU, f32 endV);
```

Pointer hazard: right equal to left - 1 or bottom equal to top - 1 divides by zero.

Appends a texture rectangle that maps part of the bound image onto inclusive screen edges.

Behavior:

- Reads g_combineBoundImage, which MUST be set, and draws nothing when it has zero width or height or when left equals right or top equals bottom. Otherwise appends gSPTextureRectangle on tile 0.

Parameters:

- `left`: first column in screen pixels.
- `top`: first row in screen pixels.
- `right`: last column, inclusive.
- `bottom`: last row, inclusive.
- `startU`: left texture coordinate as a fraction of the image width.
- `startV`: top texture coordinate as a fraction of the image height.
- `endU`: right texture coordinate as a fraction of the image width.
- `endV`: bottom texture coordinate as a fraction of the image height.

Note: Because the edges are inclusive, the equality test also rejects rectangles exactly one pixel wide or tall.

### Gfx_GetNormalizedCounter

```c
f64 Gfx_GetNormalizedCounter(void);
```

Gives the time of the OS counter in seconds.

Behavior:

- Reads the OS timer and the counter rate; changes nothing.

Returns: osGetTime() divided by g_systemClockFrequency, both as doubles.

### Gfx_GetConvertedCounterRatio

```c
f64 Gfx_GetConvertedCounterRatio(void);
```

Gives the time of the OS counter in seconds, using the US revision 1 conversion helper.

Behavior:

- Reads the OS timer and the counter rate; changes nothing.

Returns: osGetTime() divided by g_systemClockFrequency, both as doubles.

---

## Related

- Uses: [rectangle_draw](../../Include/Common/rectangle_draw.md), [resident_event_handler](../../Include/Common/resident_event_handler.md), [texture](../../Include/Common/texture.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
