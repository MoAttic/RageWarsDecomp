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

No docblock yet.

### Combine_DrawClippedGradientQuad

```c
void Combine_DrawClippedGradientQuad(f32 x, f32 y, f32 w, f32 h, u32 col0, u32 col1, u32 col2, u32 col3);
```

Draws a gradient quad clipped to the current clip bounds, interpolating the corner colours along each clipped edge before emitting the vertices.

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

No docblock yet.

### Combine_SetCombineMode

```c
void Combine_SetCombineMode(s32 mode);
```

No docblock yet.

### Combine_SetPrimitiveVertexMode

```c
void Combine_SetPrimitiveVertexMode(s32 mode);
```

No docblock yet.

### Combine_SetRenderMode

```c
void Combine_SetRenderMode(s32 mode);
```

No docblock yet.

### Combine_PipeSync_gfxDrawclippedgradientquad

```c
static inline void Combine_PipeSync_gfxDrawclippedgradientquad(void);
```

No docblock yet.

### Combine_ConfigurePrimitiveRenderFlags

```c
void Combine_ConfigurePrimitiveRenderFlags(s32 flags);
```

No docblock yet.

### Chunks_PipeSync_gfxDrawclippedgradientquad

```c
static inline void Chunks_PipeSync_gfxDrawclippedgradientquad(void);
```

No docblock yet.

### blockWord16_gfxDrawclippedgradientquad

```c
static inline u32 blockWord16_gfxDrawclippedgradientquad(void);
```

No docblock yet.

### blockWord8_gfxDrawclippedgradientquad

```c
static inline u32 blockWord8_gfxDrawclippedgradientquad(void);
```

No docblock yet.

### blockWord4_gfxDrawclippedgradientquad

```c
static inline u32 blockWord4_gfxDrawclippedgradientquad(void);
```

No docblock yet.

### rectangleEmit_gfxDrawclippedgradientquad

```c
static __inline__ void rectangleEmit_gfxDrawclippedgradientquad(u32 w0, u32 w1);
```

No docblock yet.

### rectangleEmitTextureState_gfxDrawclippedgradientquad

```c
static __inline__ void rectangleEmitTextureState_gfxDrawclippedgradientquad(s32 on);
```

No docblock yet.

### rectangleSync_gfxDrawclippedgradientquad

```c
static __inline__ void rectangleSync_gfxDrawclippedgradientquad(void);
```

No docblock yet.

### scaleClip_gfxDrawclippedgradientquad

```c
static inline f32 scaleClip_gfxDrawclippedgradientquad(f32 delta, f32 ratio);
```

No docblock yet.

### Combine_LoadPalette

```c
s32 Combine_LoadPalette(s32 bits, void *palette);
```

No docblock yet.

### Combine_BindImageTexture

```c
void Combine_BindImageTexture(struct Texture *image);
```

Binds an image as the current combine texture and, when it fits texture memory, emits its tile setup and load. Passing null clears the bound image state.

Parameters:

- `image`: the image to bind, or null to unbind

Note: A paletted image above 2048 bytes and a true color image above 4096 bytes cannot be loaded in one piece. They set g_combineImageRequiresChunks and no load is emitted here, because Combine_DrawTextureRectangleChunks loads them in strips.
Note: The G_LOADBLOCK command of the 4, 8 and 16 bit paths is written word by word with _SHIFTL(G_LOADBLOCK,24,8) in the high word and a block word helper for the low word, instead of the gDPLoadBlock macro.
Note: The 8 bit path reorders its commands: the tile and size setup come before gDPSetTextureImage.

### Combine_DrawClippedImageRectangle

```c
void Combine_DrawClippedImageRectangle(f32 x, f32 y, f32 unusedDepth, f32 width, f32 height, f32 startU, f32 startV, f32 endU, f32 endV, u32 color);
```

No docblock yet.

### Combine_DrawTextureRectangleChunks

```c
void Combine_DrawTextureRectangleChunks(s32 x0, s32 y0, s32 x1, s32 y1, f32 startU, f32 startV, f32 endU, f32 endV);
```

Draws the bound image as a screen rectangle in horizontal strips, loading each strip into texture memory with G_LOADBLOCK before its texture rectangle command.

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

---

## Related

- Uses: [argb_color](../../../Include/Common/argb_color.md), [text_render](../../../Include/Frontend/text_render.md), [image_and_display_command_views](../../../Include/Menu/image_and_display_command_views.md)
- Used By: none
- Related Blobs: none
