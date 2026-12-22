<!-- cakeunbake:generated, do not edit by hand -->

[Prev](tengine.md) | [Up](../../Home.md) | [Next](trigger_links.md)

# textload

Source: `Include/Engine/textload.h`, `Source/Engine/textload.c`

## Data

### struct Request

```c
struct Request
```

No docblock yet.

## Functions

### Textload_PrepareTextureVariation

```c
void Textload_PrepareTextureVariation(s32 textureResource, TextureVariationResource *handle);
```

No docblock yet.

### Textload_LoadTextureFrame

```c
void Textload_LoadTextureFrame(s32 *output, void **resource, s32 frame, s32 secondary, s32 scaleS, s32 scaleT, s32 wrapS, s32 wrapT, s32 mode);
```

Non rev1 copy of Textload_LoadTextureFrameTiles. It emits the gDP texture and palette load for one frame of a texture resource, picked by the header format, without the two resource relocation calls rev1 makes before its switch.

Parameters:

- `output`: unused by this copy
- `resource`: the texture resource handle, marked in use and cached by address
- `frame`: the frame index inside the resource
- `secondary`: the palette variation index
- `scaleS`: the S scale given to gSPTexture
- `scaleT`: the T scale given to gSPTexture
- `wrapS`: the S wrap flags, where G_TX_CLAMP removes the mask
- `wrapT`: the T wrap flags, where G_TX_CLAMP removes the mask
- `mode`: the shift value given to gDPSetTile for both axes

Note: Every image goes through G_LOADBLOCK on tile G_TX_LOADTILE, never G_LOADTILE. The texel count is the pixel count shifted for the pixel size, minus one, and is capped at 2047 because the field is 11 bits wide. The dxt value is G_TX_DXT_FRAC based and set from the row width in 64 bit words, so the texture unit swaps the 32 bit halves of odd rows.
Note: The texture and palette are reloaded only when the resource, frame, wrap flags or palette variation differ from the cached values, so the same call in a row emits no load commands.

### Textload_SetResourceLocation

```c
void Textload_SetResourceLocation(int *value, int first, int second);
```

Store two words into a two-word value.

### Textload_LocateTextureResource

```c
void Textload_LocateTextureResource(s32 *resourcePair, s32 sectionIndex);
```

No docblock yet.

### Textload_RequestTextureVariationSync

```c
void **Textload_RequestTextureVariationSync(s32 *resource, s32 variation);
```

No docblock yet.

### Textload_RequestTextureVariation

```c
s32 **Textload_RequestTextureVariation(s32 *resource, s32 variation);
```

No docblock yet.

### Textload_ReadTextureAnimationInfo

```c
void Textload_ReadTextureAnimationInfo(s32 **textureResource, Shared_AnimInfo *animInfo);
```

No docblock yet.

### TextLoad_ResetTextureCache

```c
void TextLoad_ResetTextureCache(void);
```

Clear the global word.

### Textload_SetTextureEffect

```c
void Textload_SetTextureEffect(unsigned int value);
```

Replace the global state word.

### TextLoad_ResetArtsendTextureState

```c
void TextLoad_ResetArtsendTextureState(void);
```

No docblock yet.

### TextLoad_CloseArtsendTexturePreview

```c
void TextLoad_CloseArtsendTexturePreview(void);
```

No docblock yet.

### TextLoad_IsArtsendTexturePreviewEnabled

```c
int TextLoad_IsArtsendTexturePreviewEnabled(void);
```

Report the global count only while its enable byte is set.

### TextLoad_ApplyArtsendTextureOverride

```c
void TextLoad_ApplyArtsendTextureOverride(s32 resource, s32 **texture);
```

No docblock yet.

### TextLoad_ApplyArtsendPaletteOverride

```c
void TextLoad_ApplyArtsendPaletteOverride(s32 resource, s32 **palette);
```

No docblock yet.

### TextLoad_SelectNextArtsendTexture

```c
void TextLoad_SelectNextArtsendTexture(void);
```

No docblock yet.

### TextLoad_SelectPreviousArtsendTexture

```c
void TextLoad_SelectPreviousArtsendTexture(void);
```

No docblock yet.

### TextLoad_ReleaseArtsendTextureResource

```c
void TextLoad_ReleaseArtsendTextureResource(void);
```

No docblock yet.

### TextLoad_InitializeArtsendPreviewState

```c
void TextLoad_InitializeArtsendPreviewState(void);
```

Reset the record's fields, marking slot 1 active.

### TextLoad_DecreaseArtsendSelectionValue

```c
void TextLoad_DecreaseArtsendSelectionValue(void);
```

No docblock yet.

### TextLoad_IncreaseArtsendSelectionValue

```c
void TextLoad_IncreaseArtsendSelectionValue(void);
```

No docblock yet.

### TextLoad_SelectPreviousArtsendPage

```c
void TextLoad_SelectPreviousArtsendPage(void);
```

No docblock yet.

### TextLoad_SelectNextArtsendPage

```c
void TextLoad_SelectNextArtsendPage(void);
```

No docblock yet.

### TextLoad_GetArtsendTextureOverride

```c
int TextLoad_GetArtsendTextureOverride(void);
```

No docblock yet.

### TextLoad_GetArtsendPaletteOverride

```c
int TextLoad_GetArtsendPaletteOverride(void);
```

No docblock yet.

### TextLoad_GetArtsendPrimaryButtonMask

```c
int TextLoad_GetArtsendPrimaryButtonMask(void);
```

Compute a bit mask from the byte of the global record.

### TextLoad_GetArtsendSecondaryButtonMask

```c
int TextLoad_GetArtsendSecondaryButtonMask(void);
```

No docblock yet.

### TextLoad_GetArtsendModeMask

```c
int TextLoad_GetArtsendModeMask(void);
```

Return the mode mask selected by the global record's leading byte.

### Textload_LoadTextureFrameTiles

```c
void Textload_LoadTextureFrameTiles(s32 *output, void **resource, s32 frame, s32 secondary, s32 scaleS, s32 scaleT, s32 wrapS, s32 wrapT, s32 mode);
```

Emits the gDP texture and palette load for one frame of a texture resource, picked by the header format. This is the rev1 version, which relocates the resource first.

Parameters:

- `output`: unused by this version
- `resource`: the texture resource handle, marked in use and cached by address
- `frame`: the frame index inside the resource
- `secondary`: the palette variation index
- `scaleS`: the S scale given to gSPTexture
- `scaleT`: the T scale given to gSPTexture
- `wrapS`: the S wrap flags, where G_TX_CLAMP removes the mask
- `wrapT`: the T wrap flags, where G_TX_CLAMP removes the mask
- `mode`: the shift value given to gDPSetTile for both axes

Note: Despite the name, every image goes through G_LOADBLOCK and never G_LOADTILE. G_LOADBLOCK streams one linear run of up to 2048 texels and uses dxt to swap the halves of odd rows. G_LOADTILE would load a rectangle by row and needs no swap.
Note: The shift expressions keep the original SDK macro expansion.

---

## Related

- Uses: [residentstate](../../Include/Common/residentstate.md), [texture_request](../../Include/Common/texture_request.md), [resident_texture_menu_views](../../Include/Render/resident_texture_menu_views.md), [textload_loadtextureframe](../../Include/Texture/textload_loadtextureframe.md), [Source/Engine/session](session.md)
- Used By: [loader](Cache/loader.md), [vhandler](Virtual/vhandler.md), [geometry](geometry.md), [tengine](tengine.md)
- Related Blobs: none
