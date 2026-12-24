<!-- cakeunbake:generated, do not edit by hand -->

[Prev](object.md) | [Up](../Home.md) | [Next](options.md)

# onscrn

Source: `Include/onscrn.h`, `Source/onscrn.c`

## Data

### struct LoadedImageTable

```c
struct LoadedImageTable
```

Loaded image resource: an eight-byte header followed by count eight-byte entries. Header bytes +2..+7 still require resource-format provenance.

Behavior:

- The on screen code reads the entry count and the entries of a loaded image resource from this table.

### struct TextureTileBlock

```c
struct TextureTileBlock
```

One tile block of a texture.

Behavior:

- The tile loader reads the width and height of the block and then its pixels.

### struct TextureTileGrid

```c
struct TextureTileGrid
```

Grid of texture tile blocks.

Behavior:

- The tile loader reads the columns, rows and blocks of the grid through this layout.

### struct ResolvedImageResource

```c
struct ResolvedImageResource
```

Resolved image payload and its one-byte resource tag; trailing bytes are ABI padding.

Behavior:

- The on screen code reads the resolved image data and its resource tag through this layout.

## Functions

### fontGlyphWidth

```c
static inline f32 fontGlyphWidth(void);
```

Finds the glyph width of the selected font, which the advance and the kerning scale follow.

Returns: The width in pixels, or 1 for an unknown font.

### OnScreen_DrawTextGlyphs

```c
void OnScreen_DrawTextGlyphs(u8 *text, f32 x, f32 y, f32 width, f32 height, s32 shadow, s32 alpha, s32 language);
```

Queues the glyph sprites of a string into the display list at a position, using the current text colours and font.

Behavior:

- Draws the string on screen at the given place. A shadow pass draws it in black and shifted, and the normal pass uses the current text colours.

Parameters:

- `text`: string to draw.
- `x`: left edge in screen pixels.
- `y`: top edge in screen pixels.
- `width`: glyph width scale.
- `height`: glyph height scale.
- `shadow`: nonzero draws the string in the shadow colour, offset by the shadow distance.
- `alpha`: opacity of the text.
- `language`: language that picks the glyph layout.

### Onscrn_DrawText

```c
void Onscrn_DrawText(void * text, s32 x, s32 y, s32 alpha, s32 centred, s32 shadow, f32 scaleX, f32 scaleY);
```

Draws a text string in the current text style, optionally centred and with a drop shadow.

Behavior:

- Puts the text on screen at the requested place. A centred string is measured first and shrinks when it would run past the screen edge.

Parameters:

- `text`: string to draw.
- `x`: horizontal position in screen pixels.
- `y`: vertical position in screen pixels.
- `alpha`: opacity of the text.
- `centred`: nonzero centres the string on x and shrinks it to fit the screen.
- `shadow`: nonzero draws a shadow behind the text.
- `scaleX`: horizontal scale of the glyphs.
- `scaleY`: vertical scale of the glyphs.

### Onscrn_SetupSpriteMode

```c
void Onscrn_SetupSpriteMode(s32 color);
```

Sets the graphics pipeline up for drawing flat coloured sprites.

Behavior:

- Leaves the display list ready for sprite drawing with the given tint. Texture filtering follows the current video mode.

Parameters:

- `color`: environment colour the sprites are tinted with.

### OnScreen_DrawTextureWithOpacity

```c
void OnScreen_DrawTextureWithOpacity(void *pTexture, void *pOpacity, int XPos, int YPos, int TextureWidth, int TextureHeight);
```

Draws a colour texture whose transparency comes from a separate mask texture.

Behavior:

- Shows the masked image on screen at its natural size.

Parameters:

- `pTexture`: colour texture data.
- `pOpacity`: mask texture data.
- `XPos`: left edge in screen pixels.
- `YPos`: top edge in screen pixels.
- `TextureWidth`: texture width in pixels.
- `TextureHeight`: texture height in pixels.

### OnScreen_DrawScaledMaskedImage

```c
void OnScreen_DrawScaledMaskedImage(void *pTexture, void *pOpacity, float XPos, float YPos, int TextureWidth, int TextureHeight, float ScaleX, float ScaleY);
```

Draws a colour texture with a separate mask texture, stretched by a scale and placed at a fractional position.

Behavior:

- Shows the masked image on screen scaled by the given factors.

Parameters:

- `pTexture`: colour texture data.
- `pOpacity`: mask texture data.
- `XPos`: left edge in screen pixels.
- `YPos`: top edge in screen pixels.
- `TextureWidth`: texture width in pixels.
- `TextureHeight`: texture height in pixels.
- `ScaleX`: horizontal stretch.
- `ScaleY`: vertical stretch.

### OnScreen_DrawIntensityTexture

```c
void OnScreen_DrawIntensityTexture(void *pTexture, int XPos, int YPos, int TextureWidth, int TextureHeight);
```

Draws a 4 bit intensity texture as a rectangle tinted by the current text colours.

Behavior:

- Shows the intensity image on screen at its natural size.

Parameters:

- `pTexture`: intensity texture data.
- `XPos`: left edge in screen pixels.
- `YPos`: top edge in screen pixels.
- `TextureWidth`: texture width in pixels.
- `TextureHeight`: texture height in pixels.

### OnScreen_DrawScaledIntensityTexture

```c
void OnScreen_DrawScaledIntensityTexture(void *pTexture, f32 XPos, f32 YPos, int TextureWidth, int TextureHeight, f32 ScaleX, f32 ScaleY);
```

Draws a 4 bit intensity texture at a fractional position, stretched by a scale.

Behavior:

- Shows the intensity image on screen scaled by the given factors.

Parameters:

- `pTexture`: intensity texture data.
- `XPos`: left edge in screen pixels.
- `YPos`: top edge in screen pixels.
- `TextureWidth`: texture width in pixels.
- `TextureHeight`: texture height in pixels.
- `ScaleX`: horizontal stretch.
- `ScaleY`: vertical stretch.

### Text_DrawTileGrid

```c
void Text_DrawTileGrid(void *handle, s32 index, s32 initialX, s16 initialY, f32 scaleX, f32 scaleY, s32 scaled);
```

Draws one image of a loaded image table as a grid of tiles, with or without scaling.

Behavior:

- Shows the chosen image on screen. A missing table or an image with no tiles draws nothing.

Parameters:

- `handle`: loaded image table.
- `index`: image number in the table.
- `initialX`: left edge in screen pixels.
- `initialY`: top edge in screen pixels.
- `scaleX`: horizontal stretch used when scaled is nonzero.
- `scaleY`: vertical stretch used when scaled is nonzero.
- `scaled`: nonzero applies the scale factors.

### OnScreen_InitMover

```c
void OnScreen_InitMover(void *moverStorage, s16 x, s16 y);
```

Prepares an overlay mover as idle at a screen position.

Behavior:

- Leaves the mover idle with no script and no sprite, ready to be started at the given place.

Parameters:

- `moverStorage`: overlay mover to prepare.
- `x`: starting horizontal position.
- `y`: starting vertical position.

### OnScreen_StartMoverScript

```c
void OnScreen_StartMoverScript(void *widget, s32 *script);
```

Points an overlay at a mover script, marks it as running and applies the first step.

Behavior:

- Starts the overlay on its script and shows its first step at once.

Parameters:

- `widget`: overlay to move.
- `script`: mover script to run.

### OnScreen_StartFirstStatusBar

```c
void OnScreen_StartFirstStatusBar(Hud *hud, s32 owner, s32 target);
```

Turns on the first gauge of the head up panel.

Behavior:

- Shows the first gauge full, labelled, and sliding in on its entry script.

Parameters:

- `hud`: head up panel state.
- `owner`: nonzero enables the gauge.
- `target`: label shown with the gauge.

### OnScreen_StartSecondStatusBar

```c
void OnScreen_StartSecondStatusBar(Hud *hud, s32 owner, s32 target);
```

Turns on the second gauge of the head up panel.

Behavior:

- Shows the second gauge full, labelled, and sliding in on its entry script.

Parameters:

- `hud`: head up panel state.
- `owner`: nonzero enables the gauge.
- `target`: label shown with the gauge.

### OnScreen_SetFirstBarTarget

```c
void OnScreen_SetFirstBarTarget(char *object, int value);
```

Sets the value the first gauge moves toward.

Behavior:

- The first gauge animates toward the new amount over the next frames.

Parameters:

- `object`: head up panel state.
- `value`: new target amount.

### OnScreen_SetSecondBarTarget

```c
void OnScreen_SetSecondBarTarget(void *object, int value);
```

Sets the value the second gauge moves toward.

Behavior:

- The second gauge animates toward the new amount over the next frames.

Parameters:

- `object`: head up panel state.
- `value`: new target amount.

### OnScreen_DrawStatusBars

```c
void OnScreen_DrawStatusBars(void *playerHud);
```

Draws the enabled gauges of a player's head up panel.

Behavior:

- Shows each enabled gauge with the status bar text style and the options fade. The frontend refreshes first when it is active.

Parameters:

- `playerHud`: head up panel state.

### OnScreen_GetGlyphWidth

```c
f32 OnScreen_GetGlyphWidth(void);
```

Returns the width of one glyph for the current text drawing mode.

Behavior:

- Reports the glyph width that the active text mode uses for layout.

Returns: glyph width in pixels, 1 for an unknown mode.

### OnScreen_GetImageEntry

```c
void OnScreen_GetImageEntry(LoadedImageTable **handle, s32 index, void **out, u8 *tag);
```

Looks up one image of a loaded image table.

Behavior:

- Gives the data and tag of the numbered image. An index past the end wraps around.

Parameters:

- `handle`: loaded image table.
- `index`: image number, wrapped by the table size.
- `out`: receives the image data, or null for a missing table.
- `tag`: receives the entry's tag byte.

### OnScreen_GetImageDimensions

```c
void OnScreen_GetImageDimensions(s32 resourceId, s32 frameIndex, s32 *widthOutput, s32 *heightOutput);
```

Reads the size of one image of a screen image resource.

Behavior:

- Reports the image size. The outputs stay unchanged when screen images are off or the resource is missing.

Parameters:

- `resourceId`: screen image resource.
- `frameIndex`: image number in the resource.
- `widthOutput`: receives the width in pixels.
- `heightOutput`: receives the height in pixels.

### OnScreen_SetupFillMode

```c
void OnScreen_SetupFillMode(void);
```

Sets the graphics pipeline up for filling flat coloured rectangles.

Behavior:

- Leaves the display list ready for rectangle fills with a single cycle pipeline.

### OnScreen_FillRectangle

```c
void OnScreen_FillRectangle(s32 x0,s32 y0,s32 x1,s32 y1,u8 r,u8 g,u8 b,u8 a);
```

Fills a rectangle with a flat colour.

Behavior:

- Paints the rectangle on screen. Edges left of or above the screen are clamped to zero.

Parameters:

- `x0`: left edge.
- `y0`: top edge.
- `x1`: right edge.
- `y1`: bottom edge.
- `r`: red.
- `g`: green.
- `b`: blue.
- `a`: opacity.

### OnScreen_SetTextColors

```c
void OnScreen_SetTextColors(int topRed, int topGreen, int topBlue, int alpha, int bottomGreen, int bottomBlue);
```

Chooses the two colours that text is drawn with.

Behavior:

- Text drawn afterwards uses the new colours.

Parameters:

- `topRed`: red of the first colour.
- `topGreen`: green of the first colour.
- `topBlue`: blue of the first colour.
- `alpha`: red of the second colour.
- `bottomGreen`: green of the second colour.
- `bottomBlue`: blue of the second colour.

### OnScreen_SetTextScale

```c
void OnScreen_SetTextScale(float scaleX, float scaleY);
```

Sets the size that text glyphs are drawn at.

Behavior:

- Text drawn afterwards uses the new size.

Parameters:

- `scaleX`: horizontal glyph scale.
- `scaleY`: vertical glyph scale.

### OnScreen_DrawTextWithShadow

```c
void OnScreen_DrawTextWithShadow(u8 *text, f32 x, f32 y, f32 scaleX, f32 scaleY, s32 drawShadow, s32 alpha, s32 textFlags);
```

Draws a string, with a shadow underneath when asked.

Behavior:

- Shows the string on screen, with a dark offset copy behind it when drawShadow is set.

Parameters:

- `text`: string to draw.
- `x`: left edge in screen pixels.
- `y`: top edge in screen pixels.
- `scaleX`: horizontal glyph scale.
- `scaleY`: vertical glyph scale.
- `drawShadow`: nonzero draws the shadow first.
- `alpha`: opacity of the text.
- `textFlags`: language or layout flags.

### OnScreen_GetImageDimensions

```c
void OnScreen_GetImageDimensions(s32 resourceId, s32 frameIndex, s32 *outWidth, s32 *outHeight);
```

Reads the size of one image of a screen image resource.

Behavior:

- Reports the image size. The outputs stay unchanged when screen images are off or the resource is missing.

Parameters:

- `resourceId`: screen image resource.
- `frameIndex`: image number in the resource.
- `outWidth`: receives the width in pixels.
- `outHeight`: receives the height in pixels.

### OnScreen_SetTextColors

```c
void OnScreen_SetTextColors(int environmentRed, int environmentGreen, int environmentBlue, int primitiveRed, int primitiveGreen, int primitiveBlue);
```

Chooses the environment and primitive colours that text is drawn with.

Behavior:

- Text drawn afterwards uses the new colours.

Parameters:

- `environmentRed`: red of the environment colour.
- `environmentGreen`: green of the environment colour.
- `environmentBlue`: blue of the environment colour.
- `primitiveRed`: red of the primitive colour.
- `primitiveGreen`: green of the primitive colour.
- `primitiveBlue`: blue of the primitive colour.

### OnScreen_SetTextScale

```c
void OnScreen_SetTextScale(float horizontalScale, float verticalScale);
```

Sets the size that text glyphs are drawn at.

Behavior:

- Text drawn afterwards uses the new size.

Parameters:

- `horizontalScale`: horizontal glyph scale.
- `verticalScale`: vertical glyph scale.

### OnScreen_DrawTextWithShadow

```c
void OnScreen_DrawTextWithShadow(u8 *text, f32 x, f32 y, f32 width, f32 height, s32 drawShadow, s32 alpha, s32 language);
```

Draws a string, with a shadow underneath when asked.

Behavior:

- Shows the string on screen, with a dark offset copy behind it when drawShadow is set.

Parameters:

- `text`: string to draw.
- `x`: left edge in screen pixels.
- `y`: top edge in screen pixels.
- `width`: glyph width scale.
- `height`: glyph height scale.
- `drawShadow`: nonzero draws the shadow first.
- `alpha`: opacity of the text.
- `language`: language that picks the glyph layout.

### OnScreen_DrawSpriteResource

```c
s32 OnScreen_DrawSpriteResource(s32 resourceId, s32 index, s16 x, s16 y, f32 scaleX, f32 scaleY, s32 scaled);
```

Draws one image of a screen image resource.

Behavior:

- Shows the image on screen and keeps the resource loaded only while drawing.

Parameters:

- `resourceId`: screen image resource.
- `index`: image number in the resource.
- `x`: left edge in screen pixels.
- `y`: top edge in screen pixels.
- `scaleX`: horizontal stretch used when scaled is nonzero.
- `scaleY`: vertical stretch used when scaled is nonzero.
- `scaled`: nonzero applies the scale factors.

Returns: 1 when the image was drawn, 0 when screen images are off, the resource is missing or the display list is nearly full.

### OnScreen_LoadFontTexture

```c
void OnScreen_LoadFontTexture(void);
```

Finds the font texture of the on screen text.

Behavior:

- Records where the font texture lives so text drawing can use it. The record stays empty when the font resource is missing.

### OnScreen_GetFontTexture

```c
u8 *OnScreen_GetFontTexture(void);
```

Returns the font texture of the on screen text.

Behavior:

- Gives the font texture found by the last font load.

Returns: font texture data, or null when it is not loaded.

### OnScreen_DrawMaskedTileGrid

```c
void OnScreen_DrawMaskedTileGrid(u16 *grid, s16 x0, s32 y);
```

Draws a grid of masked image tiles.

Behavior:

- Shows the tiles side by side, row after row, each with its own transparency mask.

Parameters:

- `grid`: tile grid data.
- `x0`: left edge in screen pixels.
- `y`: top edge in screen pixels.

### OnScreen_DrawScaledMaskedTileGrid

```c
void OnScreen_DrawScaledMaskedTileGrid(u16 *grid, f32 x0, f32 y, f32 sx, f32 sy);
```

Draws a grid of masked image tiles stretched by a scale.

Behavior:

- Shows the tiles side by side, row after row, scaled by the given factors.

Parameters:

- `grid`: tile grid data.
- `x0`: left edge in screen pixels.
- `y`: top edge in screen pixels.
- `sx`: horizontal stretch.
- `sy`: vertical stretch.

### Pickup_DrawIntensityTileGrid

```c
void Pickup_DrawIntensityTileGrid(u16 *grid, s16 x0, s16 y);
```

Draws a grid of 4 bit intensity image tiles.

Behavior:

- Shows the tiles side by side, row after row, tinted by the current text colours.

Parameters:

- `grid`: tile grid data.
- `x0`: left edge in screen pixels.
- `y`: top edge in screen pixels.

### Pickup_DrawScaledIntensityTileGrid

```c
void Pickup_DrawScaledIntensityTileGrid(u16 *grid, f32 x0, f32 y, f32 sx, f32 sy);
```

Draws a grid of 4 bit intensity image tiles stretched by a scale.

Behavior:

- Shows the tiles side by side, row after row, scaled by the given factors.

Parameters:

- `grid`: tile grid data.
- `x0`: left edge in screen pixels.
- `y`: top edge in screen pixels.
- `sx`: horizontal stretch.
- `sy`: vertical stretch.

### Pickup_BuildByteLookup

```c
void Pickup_BuildByteLookup(int hud, unsigned char *pairs, int count, unsigned char *table);
```

Builds a 256 entry byte lookup table from key and value pairs.

Behavior:

- Every key in the pairs maps to its value in the table. Every other entry holds 0xFF.

Parameters:

- `hud`: unused panel argument kept for the call convention.
- `pairs`: key and value byte pairs.
- `count`: number of pairs.
- `table`: receives the 256 entry table.

### Pickup_SetupPickupText

```c
void Pickup_SetupPickupText(void);
```

Prepares the text style used for pickup messages.

Behavior:

- Text drawn afterwards uses a small white style suited to pickup messages.

### OnScreen_DrawStatusBar

```c
void OnScreen_DrawStatusBar(Hud *hud, s32 which);
```

Draws one of the two gauges of the head up panel.

Behavior:

- Shows the gauge as a coloured bar with a label. The shown amount moves toward the gauge's target a little each frame.

Parameters:

- `hud`: head up panel state.
- `which`: 1 for the first gauge, 2 for the second.

### rectangle

```c
static inline void rectangle(s32 x0,s32 y0,s32 x1,s32 y1,s32 r,s32 g,s32 b,s32 a);
```

Fills a screen rectangle with a color. Corners left of or above the screen move to its edge.

Parameters:

- `x0`: Left edge.
- `y0`: Top edge.
- `x1`: Right edge.
- `y1`: Bottom edge.
- `r`: Red.
- `g`: Green.
- `b`: Blue.
- `a`: Alpha.

### OnScreen_UpdateMoverScript

```c
void OnScreen_UpdateMoverScript(COverlay *m);
```

Advances an overlay along its mover script by one frame.

Behavior:

- Moves the overlay through the steps of its script and stops it when the script ends or the overlay leaves the screen.

Parameters:

- `m`: overlay to move.

### OnScreen_DrawBevelBox

```c
void OnScreen_DrawBevelBox(s32 x0,s32 y0,s32 x1,s32 y1,s32 border,s32 invert,s32 red,s32 green,s32 blue,s32 alpha);
```

Draws a rectangle with a raised or sunken bevelled border.

Behavior:

- Paints the box with a lighter top and left edge and a darker bottom and right edge, or the reverse when inverted.

Parameters:

- `x0`: left edge.
- `y0`: top edge.
- `x1`: right edge.
- `y1`: bottom edge.
- `border`: border thickness in pixels.
- `invert`: nonzero swaps the light and dark sides to look sunken.
- `red`: red of the base colour.
- `green`: green of the base colour.
- `blue`: blue of the base colour.
- `alpha`: opacity.

### OnScreen_DrawSpriteNumber

```c
void OnScreen_DrawSpriteNumber(s32 value, f32 x, f32 y, f32 size, f32 scaleY, s32 scaled, s32 rightAlign, s32 minDigits);
```

Draws a signed whole number of up to four digits with the digit sprites.

Behavior:

- Shows the number with a leading minus sign when negative.

Parameters:

- `value`: number to draw.
- `x`: horizontal anchor in screen pixels.
- `y`: top edge in screen pixels.
- `size`: digit width scale.
- `scaleY`: digit height scale.
- `scaled`: nonzero applies the scale factors.
- `rightAlign`: nonzero anchors the right end of the number at x.
- `minDigits`: number of digits to show at least, padded with zeros.

### OnScreen_SetupTextRendering

```c
void OnScreen_SetupTextRendering(void);
```

Sets the graphics pipeline up for drawing text.

Behavior:

- Leaves the display list ready for glyph drawing with the font texture. Nothing changes when the font is not loaded.

### OnScreen_LoadTextTileModeOne

```c
void OnScreen_LoadTextTileModeOne(void);
```

Loads the font texture into the first text tile layout.

Behavior:

- Switches text drawing to the first glyph layout. Nothing changes when the font is not loaded.

### OnScreen_LoadTextTileModeTwo

```c
void OnScreen_LoadTextTileModeTwo(void);
```

Loads the font texture into the second text tile layout.

Behavior:

- Switches text drawing to the second glyph layout. Nothing changes when the font is not loaded.

---

## Related

- Uses: [game_session](../Include/Common/game_session.md), [hud_effects](../Include/Common/hud_effects.md), [small_records](../Include/Common/small_records.md), [weapon_marker_and_profile_views](../Include/Common/weapon_marker_and_profile_views.md), [engine_data_source](../Include/System/engine_data_source.md)
- Used By: [aiprofile](../Include/Common/aiprofile.md), [gameplay_transition](../Include/Common/gameplay_transition.md), [runtime_declarations](../Include/Common/runtime_declarations.md)
- Related Blobs: none
