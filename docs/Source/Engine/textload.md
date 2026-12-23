<!-- cakeunbake:generated, do not edit by hand -->

[Prev](tengine.md) | [Up](../../Home.md) | [Next](trigger_links.md)

# textload

Source: `Include/Engine/textload.h`, `Source/Engine/textload.c`

## Data

### struct Request

```c
struct Request
```

Texture request record.

Behavior:

- Holds the request type in its first half word.

## Functions

### Textload_PrepareTextureVariation

```c
void Textload_PrepareTextureVariation(s32 textureResource, TextureVariationResource *handle);
```

Builds the recolored variation of a texture resource.

Behavior:

- Unpacks the resource and returns when it is empty. It recolors the RGBA5551 frames by the global or per resource color mode and rebuilds the resource as a block of the header, one entry of list 1 and one entry of list 2 chosen by the texture number modulo the list counts. It replaces the handle's block with the new one.

Parameters:

- `textureResource`: Texture resource number, also the variation selector.
- `handle`: Resource handle to rebuild.

### Textload_LoadTextureFrame

```c
void Textload_LoadTextureFrame(s32 *output, void **resource, s32 frame, s32 secondary, s32 scaleS, s32 scaleT, s32 wrapS, s32 wrapT, s32 mode);
```

Non rev1 copy of Textload_LoadTextureFrameTiles. It emits the gDP texture and palette load for one frame of a texture resource, picked by the header format, without the two resource relocation calls rev1 makes before its switch.

Behavior:

- Marks the resource in use and skips the load when the cached resource, frame, wrap and palette variation are unchanged. Otherwise it loads the texture image with a block load by the header format and loads the palette when it changed. It sets the tile size and the texture state with the given scales.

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

Behavior:

- Writes the first and second values into the two words.

Parameters:

- `value`: Two word destination.
- `first`: First value.
- `second`: Second value.

### Textload_LocateTextureResource

```c
void Textload_LocateTextureResource(s32 *resourcePair, s32 sectionIndex);
```

Finds the resource pair of a texture section.

Behavior:

- Asks the world to locate the texture section and write its address and size into the pair.

Parameters:

- `resourcePair`: Two word output pair.
- `sectionIndex`: Texture section index.

### Textload_RequestTextureVariationSync

```c
void **Textload_RequestTextureVariationSync(s32 *resource, s32 variation);
```

Requests a texture variation and waits for it.

Behavior:

- Forwards to the texture request helper in synchronous mode.

Parameters:

- `resource`: Texture resource.
- `variation`: Variation index.

Returns: The resource handle.

### Textload_RequestTextureVariation

```c
s32 **Textload_RequestTextureVariation(s32 *resource, s32 variation);
```

Requests a texture variation without waiting.

Behavior:

- Forwards to the texture request helper in asynchronous mode.

Parameters:

- `resource`: Texture resource.
- `variation`: Variation index.

Returns: The resource handle.

### Textload_ReadTextureAnimationInfo

```c
void Textload_ReadTextureAnimationInfo(s32 **textureResource, Shared_AnimInfo *animInfo);
```

Reads the animation info of a texture resource.

Behavior:

- For a loaded resource it stores the frame table, the frame count and the variation count read from sections 0, 1 and 2. For an empty resource it stores zeros.

Parameters:

- `textureResource`: Texture resource.
- `animInfo`: Receives the frame table and counts.

### TextLoad_ResetTextureCache

```c
void TextLoad_ResetTextureCache(void);
```

Clear the global word.

Behavior:

- Clears the cached resource so the next frame load emits its commands.

### Textload_SetTextureEffect

```c
void Textload_SetTextureEffect(unsigned int value);
```

Replace the global state word.

Behavior:

- Stores the value in the palette override flag.

Parameters:

- `value`: New value.

### TextLoad_ResetArtsendTextureState

```c
void TextLoad_ResetArtsendTextureState(void);
```

Resets the texture viewer state of the debug tool.

Behavior:

- Clears the viewer, selection, resource, table and frame count fields, clears the 0x2000 byte selection area, fills the 0x100 byte table with 0xFF and loads the section root.

### TextLoad_CloseArtsendTexturePreview

```c
void TextLoad_CloseArtsendTexturePreview(void);
```

Closes the texture preview of the debug tool.

Behavior:

- Releases the preview resource.

### TextLoad_IsArtsendTexturePreviewEnabled

```c
int TextLoad_IsArtsendTexturePreviewEnabled(void);
```

Report the global count only while its enable byte is set.

Behavior:

- Returns whether the viewer has an alternate title and the bypass is enabled.

Returns: 1 or 0.

### TextLoad_ApplyArtsendTextureOverride

```c
void TextLoad_ApplyArtsendTextureOverride(s32 resource, s32 **texture);
```

Substitutes the viewer's texture for a resource.

Behavior:

- When the bypass is on, the texture is set and overrides are not switched off, it replaces the texture of the selected resource with the viewer's selected or override texture. A flickering pattern by the reserved counter chooses between them.

Parameters:

- `resource`: Resource number.
- `texture`: Texture pointer to override.

### TextLoad_ApplyArtsendPaletteOverride

```c
void TextLoad_ApplyArtsendPaletteOverride(s32 resource, s32 **palette);
```

Substitutes the viewer's palette for a resource.

Behavior:

- When the bypass is on, the palette is set and overrides are not switched off, it replaces the palette of the selected resource with the viewer's selected or override palette.

Parameters:

- `resource`: Resource number.
- `palette`: Palette pointer to override.

### TextLoad_SelectNextArtsendTexture

```c
void TextLoad_SelectNextArtsendTexture(void);
```

Selects the next texture in the viewer.

Behavior:

- After the button has been held for three updates it advances the selection by one, wrapping at the count, and marks the selection changed.

### TextLoad_SelectPreviousArtsendTexture

```c
void TextLoad_SelectPreviousArtsendTexture(void);
```

Selects the previous texture in the viewer.

Behavior:

- After the button has been held for three updates it moves the selection back by one, wrapping at the count, and marks the selection changed.

### TextLoad_ReleaseArtsendTextureResource

```c
void TextLoad_ReleaseArtsendTextureResource(void);
```

Releases the viewer's texture resource.

Behavior:

- Unlocks the resource when one is held and clears the resource, texture override, palette override and selector.

### TextLoad_InitializeArtsendPreviewState

```c
void TextLoad_InitializeArtsendPreviewState(void);
```

Reset the record's fields, marking slot 1 active.

Behavior:

- Clears the viewer fields and sets the active flag.

### TextLoad_DecreaseArtsendSelectionValue

```c
void TextLoad_DecreaseArtsendSelectionValue(void);
```

Lowers the viewer's selection value.

Behavior:

- After the button has been held for three updates it lowers the selection value by one and marks the title as shown.

### TextLoad_IncreaseArtsendSelectionValue

```c
void TextLoad_IncreaseArtsendSelectionValue(void);
```

Raises the viewer's selection value.

Behavior:

- After the button has been held for three updates it raises the selection value by one and marks the title as shown.

### TextLoad_SelectPreviousArtsendPage

```c
void TextLoad_SelectPreviousArtsendPage(void);
```

Moves the viewer back by one page of five textures.

Behavior:

- After the button has been held for three updates it moves the selection back by five, wrapping at the count, and marks the selection changed.

### TextLoad_SelectNextArtsendPage

```c
void TextLoad_SelectNextArtsendPage(void);
```

Moves the viewer forward by one page of five textures.

Behavior:

- After the button has been held for three updates it moves the selection forward by five, wrapping at the count, and marks the selection changed.

### TextLoad_GetArtsendTextureOverride

```c
int TextLoad_GetArtsendTextureOverride(void);
```

Returns the viewer's texture override.

Behavior:

- Returns the texture override pointer as an integer.

Returns: The override.

### TextLoad_GetArtsendPaletteOverride

```c
int TextLoad_GetArtsendPaletteOverride(void);
```

Returns the viewer's palette override.

Behavior:

- Returns the palette override pointer as an integer.

Returns: The override.

### TextLoad_GetArtsendPrimaryButtonMask

```c
int TextLoad_GetArtsendPrimaryButtonMask(void);
```

Compute a bit mask from the byte of the global record.

Behavior:

- Returns 1 shifted by the selector's primary button.

Returns: The mask.

### TextLoad_GetArtsendSecondaryButtonMask

```c
int TextLoad_GetArtsendSecondaryButtonMask(void);
```

Returns the mask of the viewer's secondary button.

Behavior:

- Returns 1 shifted by the selector's secondary button.

Returns: The mask.

### TextLoad_GetArtsendModeMask

```c
int TextLoad_GetArtsendModeMask(void);
```

Return the mode mask selected by the global record's leading byte.

Behavior:

- Maps the selector's mode 0 to 5 to a button mask, for example 16 for mode 4 and 32 for others, and 0 for unknown modes.

Returns: The mask.

### Textload_LoadTextureFrameTiles

```c
void Textload_LoadTextureFrameTiles(s32 *output, void **resource, s32 frame, s32 secondary, s32 scaleS, s32 scaleT, s32 wrapS, s32 wrapT, s32 mode);
```

Emits the gDP texture and palette load for one frame of a texture resource, picked by the header format. This is the rev1 version, which relocates the resource first.

Behavior:

- Does the same as Textload_LoadTextureFrame with the two resource relocation calls that rev 1 makes before the format switch.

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
