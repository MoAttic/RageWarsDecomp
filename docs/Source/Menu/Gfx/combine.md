<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Event/widget.md) | [Up](../../../Home.md) | [Next](debug.md)

# combine

Source: `Source/Menu/Gfx/combine.c`

## Data

None.

## Functions

### putVertex_gfxDrawclippedgradientquad

```c
static inline void putVertex_gfxDrawclippedgradientquad(s32 index, s32 x, s32 y, u32 color);
```

Sets a loaded vertex's screen position, color and texture coordinates.

Parameters:

- `index`: Vertex index.
- `x`: Screen x.
- `y`: Screen y.
- `color`: Color with alpha in the top byte.

### Combine_DrawClippedGradientQuad

```c
void Combine_DrawClippedGradientQuad(f32 x, f32 y, f32 w, f32 h, u32 col0, u32 col1, u32 col2, u32 col3);
```

Draws a gradient quad clipped to the current clip bounds, interpolating the corner colours along each clipped edge before emitting the vertices.

Behavior:

- Fills the part of the quad inside the current clip bounds with a four corner gradient, and draws nothing when the quad is fully clipped.

Parameters:

- `x`: Left edge.
- `y`: Top edge.
- `w`: Width.
- `h`: Height.
- `col0`: Top left colour.
- `col1`: Top right colour.
- `col2`: Bottom left colour.
- `col3`: Bottom right colour.

### Gradient_PipeSync_gfxDrawclippedgradientquad

```c
static inline void Gradient_PipeSync_gfxDrawclippedgradientquad(void);
```

Emits a pipeline sync and marks it as sent for this batch.

### Combine_SetCombineMode

```c
void Combine_SetCombineMode(s32 mode);
```

Selects the color combiner program for one of five modes.

Behavior:

- Does nothing when the mode is already active. Otherwise it emits a pipe sync once per frame and loads the texture, shade or plain combiner program for that mode.

Parameters:

- `mode`: combiner mode from 1 to 5.

### Combine_SetPrimitiveVertexMode

```c
void Combine_SetPrimitiveVertexMode(s32 mode);
```

Selects the vertex mode used by the primitive drawing calls.

Behavior:

- Does nothing when the mode is already active. Mode 9 loads an identity model matrix and four white vertices at the projected origin so later draws land there.

Parameters:

- `mode`: vertex mode.

### Combine_SetRenderMode

```c
void Combine_SetRenderMode(s32 mode);
```

Selects the render mode for the primitive drawing calls.

Behavior:

- Falls back to mode 11 when the combine switch is off, ignores a mode that is already active, and rebuilds the render flags from the texturing, translucency and depth switches.

Parameters:

- `mode`: render mode, 11 for the shaded path and 12 for the flat path.

### Combine_PipeSync_gfxDrawclippedgradientquad

```c
static inline void Combine_PipeSync_gfxDrawclippedgradientquad(void);
```

Emits a pipeline sync unless one was already sent for this batch.

### Combine_ConfigurePrimitiveRenderFlags

```c
void Combine_ConfigurePrimitiveRenderFlags(s32 flags);
```

Applies a set of render flag groups to the display list.

Behavior:

- Records which flag groups are fully set, then emits one pipe sync and the other mode, geometry mode and render mode commands that match them.

Parameters:

- `flags`: bit mask of two bit flag pairs, a pair counts only when both bits are set.

### Chunks_PipeSync_gfxDrawclippedgradientquad

```c
static inline void Chunks_PipeSync_gfxDrawclippedgradientquad(void);
```

Emits a pipeline sync unless one was already sent for this batch.

### blockWord16_gfxDrawclippedgradientquad

```c
static inline u32 blockWord16_gfxDrawclippedgradientquad(void);
```

Builds the second word of a block load for the bound image at 16 bits per texel.

Returns: Tile, texel count and line step of the load command.

### blockWord8_gfxDrawclippedgradientquad

```c
static inline u32 blockWord8_gfxDrawclippedgradientquad(void);
```

Builds the second word of a block load for the bound image at 8 bits per texel.

Returns: Tile, texel count and line step of the load command.

### blockWord4_gfxDrawclippedgradientquad

```c
static inline u32 blockWord4_gfxDrawclippedgradientquad(void);
```

Builds the second word of a block load for the bound image at 4 bits per texel.

Returns: Tile, texel count and line step of the load command.

### rectangleEmit_gfxDrawclippedgradientquad

```c
static __inline__ void rectangleEmit_gfxDrawclippedgradientquad(u32 w0, u32 w1);
```

Appends a raw command to the display list.

Parameters:

- `w0`: First command word.
- `w1`: Second command word.

### rectangleEmitTextureState_gfxDrawclippedgradientquad

```c
static __inline__ void rectangleEmitTextureState_gfxDrawclippedgradientquad(s32 on);
```

Appends a texture command that turns sampling on or off with both scale factors at 0x8000, which is 1.0.

Parameters:

- `on`: Nonzero to turn sampling on.

### rectangleSync_gfxDrawclippedgradientquad

```c
static __inline__ void rectangleSync_gfxDrawclippedgradientquad(void);
```

Emits a pipeline sync unless one was already sent for this batch.

### scaleClip_gfxDrawclippedgradientquad

```c
static inline f32 scaleClip_gfxDrawclippedgradientquad(f32 delta, f32 ratio);
```

Scales a clipped distance by the texture step.

Parameters:

- `delta`: Distance that was clipped.
- `ratio`: Texture step per unit.

Returns: The texture distance.

### Combine_LoadPalette

```c
s32 Combine_LoadPalette(s32 bits, void *palette);
```

Loads a color palette into texture memory for an indexed image.

Behavior:

- Emits the palette load for 4 bit and 8 bit images and switches palette lookup off for 16 bit images.

Parameters:

- `bits`: index width of the image, 4, 8 or 16.
- `palette`: palette data.

Returns: zero.

### Combine_BindImageTexture

```c
void Combine_BindImageTexture(struct Texture *image);
```

Binds an image as the current combine texture and, when it fits texture memory, emits its tile setup and load. Passing null clears the bound image state.

Behavior:

- Makes the image the texture for later rectangle draws, loading its palette and pixels only when they fit in texture memory.

Parameters:

- `image`: the image to bind, or null to unbind

Note: A paletted image above 2048 bytes and a true color image above 4096 bytes cannot be loaded in one piece. They set g_combineImageRequiresChunks and no load is emitted here, because Combine_DrawTextureRectangleChunks loads them in strips.
Note: The G_LOADBLOCK command of the 4, 8 and 16 bit paths is written word by word with _SHIFTL(G_LOADBLOCK,24,8) in the high word and a block word helper for the low word, instead of the gDPLoadBlock macro.
Note: The 8 bit path reorders its commands: the tile and size setup come before gDPSetTextureImage.

### Combine_DrawClippedImageRectangle

```c
void Combine_DrawClippedImageRectangle(f32 x, f32 y, f32 unusedDepth, f32 width, f32 height, f32 startU, f32 startV, f32 endU, f32 endV, u32 color);
```

Draws the bound image into a screen rectangle, cut to the current clip bounds.

Behavior:

- Adjusts the texture coordinates to match the clipped rectangle, and splits the draw into strips when the image needs chunked loading or is mirrored.

Parameters:

- `x`: left edge.
- `y`: top edge.
- `unusedDepth`: depth, not used.
- `width`: rectangle width.
- `height`: rectangle height.
- `startU`: left texture coordinate.
- `startV`: top texture coordinate.
- `endU`: right texture coordinate.
- `endV`: bottom texture coordinate.
- `color`: tint color.

### Combine_DrawTextureRectangleChunks

```c
void Combine_DrawTextureRectangleChunks(s32 x0, s32 y0, s32 x1, s32 y1, f32 startU, f32 startV, f32 endU, f32 endV);
```

Draws the bound image as a screen rectangle in horizontal strips, loading each strip into texture memory with G_LOADBLOCK before its texture rectangle command.

Behavior:

- Draws the bound image across the rectangle in strips that each fit texture memory, and draws nothing for an empty image or an empty rectangle.

Parameters:

- `x0`: the left edge in screen pixels
- `y0`: the top edge in screen pixels
- `x1`: the right edge in screen pixels
- `y1`: the bottom edge in screen pixels
- `startU`: the left texture coordinate as a fraction of the image width
- `startV`: the top texture coordinate as a fraction of the image height
- `endU`: the right texture coordinate as a fraction of the image width
- `endV`: the bottom texture coordinate as a fraction of the image height

Note: Each strip loads at most 2047 as its texel count, the largest value of the 11 bit field. When g_combineImageRequiresChunks is zero the dxt value is computed from the stride in 64 bit words, and when it is set the dxt value is zero, so no odd row swap happens for the strips.
Note: The function returns without drawing when the image has no width or height or when x0 equals x1 or y0 equals y1.

### Gfx_BlinkVideoUnlessBypassed

```c
void Gfx_BlinkVideoUnlessBypassed(s32 bypass);
```

Blinks the video output forever, as a fatal error signal, unless bypassed.

Behavior:

- Returns at once for a bypass of 5. For any other value it never returns and toggles the video blanking in a steady rhythm.

Parameters:

- `bypass`: value 5 skips the blink and returns.

---

## Related

- Uses: [argb_color](../../../Include/Common/argb_color.md), [rectangle_draw](../../../Include/Common/rectangle_draw.md), [resident_event_handler](../../../Include/Common/resident_event_handler.md), [texture](../../../Include/Common/texture.md), [text_render](../../../Include/Frontend/text_render.md), [image_and_display_command_views](../../../Include/Menu/image_and_display_command_views.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
