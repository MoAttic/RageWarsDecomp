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

Rewrites a loaded vertex's screen position, color and texture coordinates through G_MODIFYVTX.

Behavior:

- Appends three commands at g_displayListCursor and sets the texture coordinates to 0.

Parameters:

- `index`: Vertex buffer slot of an already loaded vertex.
- `x`: Screen x in pixels.
- `y`: Screen y in pixels.
- `color`: Color with alpha in the top byte.

### Combine_DrawClippedGradientQuad

```c
void Combine_DrawClippedGradientQuad(f32 x, f32 y, f32 w, f32 h, u32 col0, u32 col1, u32 col2, u32 col3);
```

Draws a rectangle with a color per corner, cut to the current clip bounds with the corner colors interpolated to match.

Behavior:

- Draws nothing when fully clipped. Rewrites vertices 0 to 3, then draws two triangles, or four edge lines when the combine switch is off. The caller MUST have loaded those vertices (primitive vertex mode 9).

Parameters:

- `x`: Left edge in screen pixels.
- `y`: Top edge.
- `w`: Width.
- `h`: Height.
- `col0`: Top left color, alpha in the top byte.
- `col1`: Top right color.
- `col2`: Bottom left color.
- `col3`: Bottom right color.

### Gradient_PipeSync_gfxDrawclippedgradientquad

```c
static inline void Gradient_PipeSync_gfxDrawclippedgradientquad(void);
```

Appends a pipeline sync and records that one has been sent.

Behavior:

- Sets g_combinePipelineSyncPending to 1 and appends gDPPipeSync, without testing the flag first.

### Combine_SetCombineMode

```c
void Combine_SetCombineMode(s32 mode);
```

Selects the color combiner for one of five modes, if it is not already selected.

Behavior:

- Caches the mode, emits a pipeline sync if none is flagged, sets one cycle mode and the combine command. Modes 1 and 2 use the texture and environment color, 3 texture and environment with alpha 1, 4 texture times shade, 5 shade only; g_primitiveRenderFlagSelectLowGroup changes modes 1, 2, 4 and 5.

Parameters:

- `mode`: Combiner mode 1 to 5; other values change only the cached mode and cycle type.

### Combine_SetPrimitiveVertexMode

```c
void Combine_SetPrimitiveVertexMode(s32 mode);
```

Caches the primitive vertex mode; mode 9 also loads the four vertices that gradient quads rewrite.

Behavior:

- Does nothing when already cached. For mode 9 emits an identity matrix, loads four white vertices from the frame heap at the transformed point (0, 0, g_gradientQuadProjectionDepth) and sets their screen depth to 0.

Parameters:

- `mode`: Vertex mode.

### Combine_SetRenderMode

```c
void Combine_SetRenderMode(s32 mode);
```

Selects the primitive render mode, rebuilding the render flags from the current switches when it changes.

Behavior:

- Forced to 11 while the combine switch is off. An unchanged mode does nothing; values other than 11 and 12 are only cached. Otherwise resets the render state and applies the texturing, translucency, coverage and depth switches through Combine_ConfigurePrimitiveRenderFlags.

Parameters:

- `mode`: 11 (combine switch off, quads drawn as edge lines) or 12 (combine switch on, filled triangles).

### Combine_PipeSync_gfxDrawclippedgradientquad

```c
static inline void Combine_PipeSync_gfxDrawclippedgradientquad(void);
```

Appends a pipeline sync unless one is already flagged as sent.

Behavior:

- When g_combinePipelineSyncPending is 0, sets it to 1 and appends gDPPipeSync.

### Combine_ConfigurePrimitiveRenderFlags

```c
void Combine_ConfigurePrimitiveRenderFlags(s32 flags);
```

Stores a new set of render switches and emits the cycle, geometry and render mode commands for them.

Behavior:

- Resets the cached render state, emits a pipe sync, caches render mode 11 or 12 from the combine bit, sets one cycle mode, shade, back face culling and smooth shading (plus Z buffer with depth), picks the render mode from coverage and depth, sets g_combineRenderStateEnabled and stores the switches.

Parameters:

- `flags`: Five flag pairs, on only when both bits are set: 0x5 texturing, 0x30 combine, 0x300 translucency, 0x3000 coverage blend, 0x30000 depth buffer.

### Chunks_PipeSync_gfxDrawclippedgradientquad

```c
static inline void Chunks_PipeSync_gfxDrawclippedgradientquad(void);
```

Appends a pipeline sync unless one is already flagged as sent.

Behavior:

- When g_combinePipelineSyncPending is 0, sets it to 1 and appends gDPPipeSync.

### blockWord16_gfxDrawclippedgradientquad

```c
static inline u32 blockWord16_gfxDrawclippedgradientquad(void);
```

Builds the second G_LOADBLOCK word for the bound 4 bit image.

Behavior:

- Reads g_combineBoundImage, which MUST NOT be null. Writes nothing.

Returns: Load tile, 16 bit word count minus 1 (capped at 2047) and dxt, using stride / 16 words per row.

### blockWord8_gfxDrawclippedgradientquad

```c
static inline u32 blockWord8_gfxDrawclippedgradientquad(void);
```

Builds the second G_LOADBLOCK word for the bound 8 bit image.

Behavior:

- Reads g_combineBoundImage, which MUST NOT be null. Writes nothing.

Returns: Load tile, 16 bit word count minus 1 (capped at 2047) and dxt, using stride / 8 words per row.

### blockWord4_gfxDrawclippedgradientquad

```c
static inline u32 blockWord4_gfxDrawclippedgradientquad(void);
```

Builds the second G_LOADBLOCK word for the bound 16 bit image.

Behavior:

- Reads g_combineBoundImage, which MUST NOT be null. Writes nothing.

Returns: Load tile, texel count minus 1 (capped at 2047) and dxt, using stride / 4 words per row.

### rectangleEmit_gfxDrawclippedgradientquad

```c
static __inline__ void rectangleEmit_gfxDrawclippedgradientquad(u32 w0, u32 w1);
```

Appends a raw two word command to the display list.

Behavior:

- Writes the command at g_displayListCursor and advances it.

Parameters:

- `w0`: First command word.
- `w1`: Second command word.

### rectangleEmitTextureState_gfxDrawclippedgradientquad

```c
static __inline__ void rectangleEmitTextureState_gfxDrawclippedgradientquad(s32 on);
```

Appends a G_TEXTURE command with both scales 0x8000 on the render tile.

Behavior:

- Writes the command at g_displayListCursor and advances it.

Parameters:

- `on`: G_ON or G_OFF.

### rectangleSync_gfxDrawclippedgradientquad

```c
static __inline__ void rectangleSync_gfxDrawclippedgradientquad(void);
```

Appends a pipeline sync unless one is already flagged as sent.

Behavior:

- When g_combinePipelineSyncPending is 0, sets it to 1 and appends gDPPipeSync.

### scaleClip_gfxDrawclippedgradientquad

```c
static inline f32 scaleClip_gfxDrawclippedgradientquad(f32 delta, f32 ratio);
```

Scales a texture coordinate span by the clipped fraction of a rectangle.

Behavior:

- Reads and writes no state.

Parameters:

- `delta`: Texture coordinate span.
- `ratio`: Fraction of the rectangle that was clipped.

Returns: ratio times delta.

### Combine_LoadPalette

```c
s32 Combine_LoadPalette(s32 bits, void *palette);
```

Makes a palette the current texture lookup table, skipping the load when the same pointer is already current.

Behavior:

- Records the pointer and emits a pipe sync if needed; for 4 and 8 bit enables the RGBA16 lookup table and loads 16 or 256 entries, for 16 bit turns lookup off. Other types emit no more.

Parameters:

- `bits`: Pixel type of the image: 4, 8 or 16.
- `palette`: Palette data; cached by address only.

Returns: 1 when palette was already current and nothing was emitted, otherwise 0.

### Combine_BindImageTexture

```c
void Combine_BindImageTexture(struct Texture *image);
```

Makes an image the current combine texture, loading it now when it fits in texture memory.

Behavior:

- Updates the bound image globals and loads the palette. Unless the image needs strips, emits the load and tile commands for pixel types 4, 8 or 16.

Parameters:

- `image`: Image to bind, or null to clear the bound image state.

Note: An image with nonzero flags above 2048 bytes, or zero flags above 4096 bytes, is left for Combine_DrawTextureRectangleChunks to load in strips.
Note: The G_LOADBLOCK words are built by hand with the block word helpers, and the 8 bit path orders its commands differently.

### Combine_DrawClippedImageRectangle

```c
void Combine_DrawClippedImageRectangle(f32 x, f32 y, f32 unusedDepth, f32 width, f32 height, f32 startU, f32 startV, f32 endU, f32 endV, u32 color);
```

Pointer hazard: The textured path requires a bound image.

Draws the bound image, or a flat color rectangle, according to the render switches, clipped to the clip bounds.

Behavior:

- With translucency or combine off, draws a flat quad of color if the texturing switch is also clear, else nothing. With both on, draws the image only while the texturing switch is clear, in strips if mirrored or too large to load whole.

Parameters:

- `x`: Left edge in screen pixels.
- `y`: Top edge.
- `unusedDepth`: Not used.
- `width`: Width; negative mirrors horizontally.
- `height`: Height; negative mirrors vertically.
- `startU`: Left texture coordinate, a fraction of the image width.
- `startV`: Top texture coordinate, a fraction of the height.
- `endU`: Right texture coordinate.
- `endV`: Bottom texture coordinate.
- `color`: Tint color, alpha in the top byte.

### Combine_DrawTextureRectangleChunks

```c
void Combine_DrawTextureRectangleChunks(s32 x0, s32 y0, s32 x1, s32 y1, f32 startU, f32 startV, f32 endU, f32 endV);
```

Pointer hazard: The strip height is 0 for pixel types other than 4, 8, 16 and 24, or rows too wide for texture memory, and the loop then never ends.

Draws the bound image across a screen rectangle in horizontal strips, loading each strip before its texture rectangle.

Behavior:

- Appends load, tile and texture rectangle commands per visible strip. A bound image MUST exist. When it was marked for strips, G_LOADBLOCK uses dxt 0, so no odd row swap occurs; otherwise dxt comes from the stride.

Parameters:

- `x0`: Left edge in screen pixels.
- `y0`: Top edge.
- `x1`: Right edge, inclusive.
- `y1`: Bottom edge, inclusive.
- `startU`: Left texture coordinate, a fraction of the image width.
- `startV`: Top texture coordinate, a fraction of the height.
- `endU`: Right texture coordinate.
- `endV`: Bottom texture coordinate.

Note: Returns without drawing for a zero width or height image, or when x0 equals x1 or y0 equals y1, so a one pixel wide or tall rectangle is skipped.

### Gfx_BlinkVideoUnlessBypassed

```c
void Gfx_BlinkVideoUnlessBypassed(s32 bypass);
```

Blinks the picture forever by toggling video blanking, unless the bypass value is given.

Behavior:

- For any other value never returns, calling osViBlack on every iteration with a state that flips every 0x100000 iterations.

Parameters:

- `bypass`: 5 returns at once.

---

## Related

- Uses: [argb_color](../../../Include/Common/argb_color.md), [rectangle_draw](../../../Include/Common/rectangle_draw.md), [resident_event_handler](../../../Include/Common/resident_event_handler.md), [texture](../../../Include/Common/texture.md), [layout](../../../Include/Frontend/layout.md), [text_render](../../../Include/Frontend/text_render.md), [image_and_display_command_views](../../../Include/Menu/image_and_display_command_views.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
