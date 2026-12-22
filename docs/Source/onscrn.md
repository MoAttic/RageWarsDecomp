<!-- cakeunbake:generated, do not edit by hand -->

[Prev](object.md) | [Up](../Home.md) | [Next](options.md)

# onscrn

Source: `Include/onscrn.h`, `Source/onscrn.c`

## Data

### struct LoadedImageTable

```c
struct LoadedImageTable
```

No docblock yet.

### struct TextureTileBlock

```c
struct TextureTileBlock
```

No docblock yet.

### struct TextureTileGrid

```c
struct TextureTileGrid
```

No docblock yet.

### struct ResourceView

```c
struct ResourceView
```

No docblock yet.

## Functions

### fontGlyphWidth

```c
static inline f32 fontGlyphWidth(void);
```

No docblock yet.

### OnScreen_DrawTextGlyphs

```c
void OnScreen_DrawTextGlyphs(u8 *text, f32 x, f32 y, f32 width, f32 height, s32 shadow, s32 alpha, s32 language);
```

No docblock yet.

### Onscrn_DrawText

```c
void Onscrn_DrawText(void * text, s32 x, s32 y, s32 alpha, s32 centred, s32 shadow, f32 scaleX, f32 scaleY);
```

No docblock yet.

### Onscrn_SetupSpriteMode

```c
void Onscrn_SetupSpriteMode(s32 color);
```

No docblock yet.

### OnScreen_DrawTextureWithOpacity

```c
void OnScreen_DrawTextureWithOpacity(void *pTexture, void *pOpacity, int XPos, int YPos, int TextureWidth, int TextureHeight);
```

No docblock yet.

### OnScreen_DrawScaledMaskedImage

```c
void OnScreen_DrawScaledMaskedImage(void *pTexture, void *pOpacity, float XPos, float YPos, int TextureWidth, int TextureHeight, float ScaleX, float ScaleY);
```

No docblock yet.

### OnScreen_DrawIntensityTexture

```c
void OnScreen_DrawIntensityTexture(void *pTexture, int XPos, int YPos, int TextureWidth, int TextureHeight);
```

No docblock yet.

### OnScreen_DrawScaledIntensityTexture

```c
void OnScreen_DrawScaledIntensityTexture(void *pTexture, f32 XPos, f32 YPos, int TextureWidth, int TextureHeight, f32 ScaleX, f32 ScaleY);
```

No docblock yet.

### Text_DrawTileGrid

```c
void Text_DrawTileGrid(void *handle, s32 index, s32 initialX, s16 initialY, f32 scaleX, f32 scaleY, s32 scaled);
```

No docblock yet.

### OnScreen_InitMover

```c
void OnScreen_InitMover(void *moverStorage, s16 x, s16 y);
```

No docblock yet.

### OnScreen_StartMoverScript

```c
void OnScreen_StartMoverScript(void *widget, s32 *script);
```

No docblock yet.

### OnScreen_StartFirstStatusBar

```c
void OnScreen_StartFirstStatusBar(Hud *hud, s32 owner, s32 target);
```

No docblock yet.

### OnScreen_StartSecondStatusBar

```c
void OnScreen_StartSecondStatusBar(Hud *hud, s32 owner, s32 target);
```

No docblock yet.

### OnScreen_SetFirstBarTarget

```c
void OnScreen_SetFirstBarTarget(char *object, int value);
```

No docblock yet.

### OnScreen_SetSecondBarTarget

```c
void OnScreen_SetSecondBarTarget(void *object, int value);
```

No docblock yet.

### OnScreen_DrawStatusBars

```c
void OnScreen_DrawStatusBars(void *playerHud);
```

No docblock yet.

### OnScreen_GetGlyphWidth

```c
f32 OnScreen_GetGlyphWidth(void);
```

No docblock yet.

### OnScreen_GetImageEntry

```c
void OnScreen_GetImageEntry(LoadedImageTable **handle, s32 index, void **out, u8 *tag);
```

No docblock yet.

### OnScreen_GetImageDimensions

```c
void OnScreen_GetImageDimensions(s32 resourceId, s32 frameIndex, s32 *widthOutput, s32 *heightOutput);
```

No docblock yet.

### OnScreen_SetupFillMode

```c
void OnScreen_SetupFillMode(void);
```

No docblock yet.

### OnScreen_FillRectangle

```c
void OnScreen_FillRectangle(s32 x0,s32 y0,s32 x1,s32 y1,u8 r,u8 g,u8 b,u8 a);
```

No docblock yet.

### OnScreen_SetTextColors

```c
void OnScreen_SetTextColors(int topRed, int topGreen, int topBlue, int alpha, int bottomGreen, int bottomBlue);
```

No docblock yet.

### OnScreen_SetTextScale

```c
void OnScreen_SetTextScale(float scaleX, float scaleY);
```

No docblock yet.

### OnScreen_DrawTextWithShadow

```c
void OnScreen_DrawTextWithShadow(u8 *text, f32 x, f32 y, f32 scaleX, f32 scaleY, s32 drawShadow, s32 alpha, s32 textFlags);
```

No docblock yet.

### OnScreen_GetImageDimensions

```c
void OnScreen_GetImageDimensions(s32 resourceId, s32 frameIndex, s32 *outWidth, s32 *outHeight);
```

No docblock yet.

### OnScreen_SetTextColors

```c
void OnScreen_SetTextColors(int environmentRed, int environmentGreen, int environmentBlue, int primitiveRed, int primitiveGreen, int primitiveBlue);
```

Store six words into the global record.

### OnScreen_SetTextScale

```c
void OnScreen_SetTextScale(float horizontalScale, float verticalScale);
```

No docblock yet.

### OnScreen_DrawTextWithShadow

```c
void OnScreen_DrawTextWithShadow(u8 *text, f32 x, f32 y, f32 width, f32 height, s32 drawShadow, s32 alpha, s32 language);
```

No docblock yet.

### OnScreen_DrawSpriteResource

```c
s32 OnScreen_DrawSpriteResource(s32 resourceId, s32 index, s16 x, s16 y, f32 scaleX, f32 scaleY, s32 scaled);
```

No docblock yet.

### OnScreen_LoadFontTexture

```c
void OnScreen_LoadFontTexture(void);
```

No docblock yet.

### OnScreen_GetFontTexture

```c
u8 *OnScreen_GetFontTexture(void);
```

Return the global word at g_onScreenFontTexture.

### OnScreen_DrawMaskedTileGrid

```c
void OnScreen_DrawMaskedTileGrid(u16 *grid, s16 x0, s32 y);
```

No docblock yet.

### OnScreen_DrawScaledMaskedTileGrid

```c
void OnScreen_DrawScaledMaskedTileGrid(u16 *grid, f32 x0, f32 y, f32 sx, f32 sy);
```

No docblock yet.

### Pickup_DrawIntensityTileGrid

```c
void Pickup_DrawIntensityTileGrid(u16 *grid, s16 x0, s16 y);
```

No docblock yet.

### Pickup_DrawScaledIntensityTileGrid

```c
void Pickup_DrawScaledIntensityTileGrid(u16 *grid, f32 x0, f32 y, f32 sx, f32 sy);
```

No docblock yet.

### Pickup_BuildByteLookup

```c
void Pickup_BuildByteLookup(int hud, unsigned char *pairs, int count, unsigned char *table);
```

No docblock yet.

### Pickup_SetupPickupText

```c
void Pickup_SetupPickupText(void);
```

No docblock yet.

### OnScreen_DrawStatusBar

```c
void OnScreen_DrawStatusBar(Hud *hud, s32 which);
```

No docblock yet.

### rectangle

```c
static inline void rectangle(s32 x0,s32 y0,s32 x1,s32 y1,s32 r,s32 g,s32 b,s32 a);
```

No docblock yet.

### OnScreen_UpdateMoverScript

```c
void OnScreen_UpdateMoverScript(COverlay *m);
```

No docblock yet.

### OnScreen_DrawBevelBox

```c
void OnScreen_DrawBevelBox(s32 x0,s32 y0,s32 x1,s32 y1,s32 border,s32 invert,s32 red,s32 green,s32 blue,s32 alpha);
```

No docblock yet.

### OnScreen_DrawSpriteNumber

```c
void OnScreen_DrawSpriteNumber(s32 value, f32 x, f32 y, f32 size, f32 scaleY, s32 scaled, s32 rightAlign, s32 minDigits);
```

No docblock yet.

### OnScreen_SetupTextRendering

```c
void OnScreen_SetupTextRendering(void);
```

No docblock yet.

### OnScreen_LoadTextTileModeOne

```c
void OnScreen_LoadTextTileModeOne(void);
```

No docblock yet.

### OnScreen_LoadTextTileModeTwo

```c
void OnScreen_LoadTextTileModeTwo(void);
```

No docblock yet.

---

## Related

- Uses: [game_session](../Include/Common/game_session.md), [hud_effects](../Include/Common/hud_effects.md), [small_records](../Include/Common/small_records.md), [weapon_marker_and_profile_views](../Include/Common/weapon_marker_and_profile_views.md), [engine_data_source](../Include/System/engine_data_source.md)
- Used By: [aiprofile](../Include/Common/aiprofile.md), [gameplay_transition](../Include/Common/gameplay_transition.md), [runtime_declarations](../Include/Common/runtime_declarations.md)
- Related Blobs: none
