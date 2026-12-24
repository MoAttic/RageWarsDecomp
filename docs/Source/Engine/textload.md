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

Pointer hazard: The image entry count is used as a divisor unchecked, and Cache_ReplaceResourceBlock runs even when the allocation returned null.

Cache load callback that recolours a texture resource and reduces it to one image and palette.

Behavior:

- Unpacks the resource, then for CI formats 0 and 1 recolours every RGBA5551 palette by the colour mode. It then replaces the block with the header, image entry number % count and palette entry number % count, in a newly allocated block.

Parameters:

- `textureResource`: Variation number that selects the entries; negative only unpacks and recolours.
- `handle`: Resource handle to rebuild; flags bits 30-31 give the colour mode.

Note: Mode 4 (global override) leaves only a blue level of (r+g+b)/12; modes 1 to 3 swap red and green, or copy red or green into both.

### Textload_LoadTextureFrame

```c
void Textload_LoadTextureFrame(s32 *output, void **resource, s32 frame, s32 secondary, s32 scaleS, s32 scaleT, s32 wrapS, s32 wrapT, s32 mode);
```

Emits the texture and palette load for one frame of a texture resource (builds other than US rev 1).

Behavior:

- Marks the resource in use. It reloads the image when resource, frame or wrap flags differ from the cache, and the palette when resource or variation differ, updating the cache; otherwise it emits a pipe sync. It always ends with gSPTexture, using mipmap levels for formats 4 and 5.

Parameters:

- `output`: Not used.
- `resource`: Texture resource handle; marked in use and cached by address.
- `frame`: Frame index inside the resource.
- `secondary`: Palette variation index.
- `scaleS`: S scale given to gSPTexture.
- `scaleT`: T scale given to gSPTexture.
- `wrapS`: S wrap flags; G_TX_CLAMP removes the mask.
- `wrapT`: T wrap flags; G_TX_CLAMP removes the mask.
- `mode`: Tile shift used for both axes.

Note: Header formats: 0 CI8, 1 CI4, 3 CI4 with IA16 palette and 2 RGBA32 load by G_LOADBLOCK (at most 2048 texels); 4 RGBA16 and 5 I16 finish through a prebuilt display list.

### Textload_SetResourceLocation

```c
void Textload_SetResourceLocation(int *value, int first, int second);
```

Stores a resource id and size into a pair.

Behavior:

- Writes two words.

Parameters:

- `value`: Two word destination.
- `first`: First word.
- `second`: Second word.

### Textload_LocateTextureResource

```c
void Textload_LocateTextureResource(s32 *resourcePair, s32 sectionIndex);
```

Looks up the location of a texture section in the world.

Behavior:

- Writes the section's resource address and size, found in the g_world texture directory, into the pair.

Parameters:

- `resourcePair`: Two word output: address then size.
- `sectionIndex`: Texture section index.

### Textload_RequestTextureVariationSync

```c
void **Textload_RequestTextureVariationSync(s32 *resource, s32 variation);
```

Requests a texture variation from the cache and waits for the load.

Behavior:

- Requests the resource through the cache with Textload_PrepareTextureVariation as load callback, offsetting the id by the variation and the palette override.

Parameters:

- `resource`: Resource pair of id and size.
- `variation`: Texture variation index.

Returns: The resource handle.

### Textload_RequestTextureVariation

```c
s32 **Textload_RequestTextureVariation(s32 *resource, s32 variation);
```

Requests a texture variation from the cache without waiting.

Behavior:

- Same request as the synchronous form, but does not block for the load.

Parameters:

- `resource`: Resource pair of id and size.
- `variation`: Texture variation index.

Returns: The resource handle.

### Textload_ReadTextureAnimationInfo

```c
void Textload_ReadTextureAnimationInfo(s32 **textureResource, Shared_AnimInfo *animInfo);
```

Pointer hazard: animInfo->frame points into the cached block and is valid only while the block stays in place.

Reads the frame and palette counts of a texture resource.

Behavior:

- For a non-empty pack stores the section 0 header, the entry count of section 1 and that of section 2; otherwise stores zeros.

Parameters:

- `textureResource`: Loaded texture resource handle.
- `animInfo`: Receives the header pointer, frame count and variation count.

### TextLoad_ResetTextureCache

```c
void TextLoad_ResetTextureCache(void);
```

Forgets the cached texture so the next frame load emits its commands.

Behavior:

- Clears g_textureCacheResource.

### Textload_SetTextureEffect

```c
void Textload_SetTextureEffect(unsigned int value);
```

Turns the global texture recolour override on or off.

Behavior:

- Stores the value in g_texturePaletteOverrideEnabled, which forces colour mode 4 and offsets texture cache ids.

Parameters:

- `value`: Nonzero enables the override.

Note: Request ids add value * 128, so callers SHOULD pass 0 or 1.

### TextLoad_ResetArtsendTextureState

```c
void TextLoad_ResetArtsendTextureState(void);
```

Resets the texture viewer state of the debug tool.

Behavior:

- Clears the viewer selection, resource, table and frame count fields, zero fills the 0x2000 byte texture buffer, fills the 0x100 byte palette buffer with 0xFF and sets the item count from the texture resource section root.

### TextLoad_CloseArtsendTexturePreview

```c
void TextLoad_CloseArtsendTexturePreview(void);
```

Closes the texture preview of the debug tool.

Behavior:

- Releases the preview resource and clears the overrides.

### TextLoad_IsArtsendTexturePreviewEnabled

```c
int TextLoad_IsArtsendTexturePreviewEnabled(void);
```

Tests whether the texture preview is active.

Behavior:

- Reads the viewer flag and the variation bypass switch.

Returns: 1 when the viewer's alternateTitle flag and g_textureVariationBypassEnabled are both nonzero, otherwise 0.

### TextLoad_ApplyArtsendTextureOverride

```c
void TextLoad_ApplyArtsendTextureOverride(s32 resource, s32 **texture);
```

Substitutes the viewer's image for the selected resource.

Behavior:

- With the bypass on and overrides not disabled, redirects *texture for the selected resource to the selected entry's buffer. While the preview is active it does so 3 counts in 10 of the reserved counter and uses the override pointer otherwise.

Parameters:

- `resource`: Resource handle address being drawn.
- `texture`: Image pointer to replace; ignored when it holds null.

### TextLoad_ApplyArtsendPaletteOverride

```c
void TextLoad_ApplyArtsendPaletteOverride(s32 resource, s32 **palette);
```

Substitutes the viewer's palette for the selected resource.

Behavior:

- With the bypass on and overrides not disabled, redirects *palette for the selected resource to the selected entry's palette buffer. While the preview is active it does so 3 counts in 10 of the reserved counter and uses the override pointer otherwise.

Parameters:

- `resource`: Resource handle address being drawn.
- `palette`: Palette pointer to replace; ignored when it holds null.

### TextLoad_SelectNextArtsendTexture

```c
void TextLoad_SelectNextArtsendTexture(void);
```

Steps the viewer to the next texture while the button is held.

Behavior:

- Every fourth call advances the selection index by one, wrapping at the count, marks it changed and clears the hold counter.

### TextLoad_SelectPreviousArtsendTexture

```c
void TextLoad_SelectPreviousArtsendTexture(void);
```

Steps the viewer to the previous texture while the button is held.

Behavior:

- Every fourth call moves the selection index back by one, wrapping at the count, marks it changed and clears the hold counter.

### TextLoad_ReleaseArtsendTextureResource

```c
void TextLoad_ReleaseArtsendTextureResource(void);
```

Releases the viewer's texture resource.

Behavior:

- Unlocks the held resource if any and clears the resource, texture override, palette override and selector.

### TextLoad_InitializeArtsendPreviewState

```c
void TextLoad_InitializeArtsendPreviewState(void);
```

Initialises the texture viewer record.

Behavior:

- Zeroes the viewer flags, selection, resource, override, selector, table and frame count fields and sets the item count (active) to 1.

### TextLoad_DecreaseArtsendSelectionValue

```c
void TextLoad_DecreaseArtsendSelectionValue(void);
```

Lowers the viewer's frame value while the button is held.

Behavior:

- Every fourth call lowers selectionValue by one with no bound, marks the selection changed and clears the hold counter.

### TextLoad_IncreaseArtsendSelectionValue

```c
void TextLoad_IncreaseArtsendSelectionValue(void);
```

Raises the viewer's frame value while the button is held.

Behavior:

- Every fourth call raises selectionValue by one with no bound, marks the selection changed and clears the hold counter.

### TextLoad_SelectPreviousArtsendPage

```c
void TextLoad_SelectPreviousArtsendPage(void);
```

Moves the viewer back five textures while the button is held.

Behavior:

- Every fourth call moves the selection index back by five, wraps it at the count, marks it changed and clears the hold counter.

Note: It adds the count once and takes the absolute value of the remainder, so with fewer than five items the wrap is not circular.

### TextLoad_SelectNextArtsendPage

```c
void TextLoad_SelectNextArtsendPage(void);
```

Moves the viewer forward five textures while the button is held.

Behavior:

- Every fourth call moves the selection index forward by five modulo the count, marks it changed and clears the hold counter.

### TextLoad_GetArtsendTextureOverride

```c
int TextLoad_GetArtsendTextureOverride(void);
```

Returns the viewer's image override.

Behavior:

- Reads g_artsendTextureViewer.textureOverride.

Returns: The override pointer as an integer, or 0.

### TextLoad_GetArtsendPaletteOverride

```c
int TextLoad_GetArtsendPaletteOverride(void);
```

Returns the viewer's palette override.

Behavior:

- Reads g_artsendTextureViewer.paletteOverride.

Returns: The override pointer as an integer, or 0.

### TextLoad_GetArtsendPrimaryButtonMask

```c
int TextLoad_GetArtsendPrimaryButtonMask(void);
```

Returns the mask of the viewer selector's primary button.

Behavior:

- Reads the selector of the viewer, which MUST be set.

Returns: 1 shifted left by primaryButton.

### TextLoad_GetArtsendSecondaryButtonMask

```c
int TextLoad_GetArtsendSecondaryButtonMask(void);
```

Returns the mask of the viewer selector's secondary button.

Behavior:

- Reads the selector of the viewer, which MUST be set.

Returns: 1 shifted left by secondaryButton.

### TextLoad_GetArtsendModeMask

```c
int TextLoad_GetArtsendModeMask(void);
```

Maps the viewer selector's mode to a button mask.

Behavior:

- Reads the selector of the viewer, which MUST be set.

Returns: 8 for mode 0, 4 for modes 1, 3 and 5, 32 for mode 2, 16 for mode 4, otherwise 0.

### Textload_LoadTextureFrameTiles

```c
void Textload_LoadTextureFrameTiles(s32 *output, void **resource, s32 frame, s32 secondary, s32 scaleS, s32 scaleT, s32 wrapS, s32 wrapT, s32 mode);
```

Emits the texture and palette load for one frame of a texture resource (US rev 1).

Behavior:

- Behaves as Textload_LoadTextureFrame with its own cache globals, and when reloading first lets the debug viewer replace the image and palette pointers.

Parameters:

- `output`: Not used.
- `resource`: Texture resource handle; marked in use and cached by address.
- `frame`: Frame index inside the resource.
- `secondary`: Palette variation index.
- `scaleS`: S scale given to gSPTexture.
- `scaleT`: T scale given to gSPTexture.
- `wrapS`: S wrap flags; G_TX_CLAMP removes the mask.
- `wrapT`: T wrap flags; G_TX_CLAMP removes the mask.
- `mode`: Tile shift used for both axes.

Note: Despite the name, formats 0 to 3 load by G_LOADBLOCK, never G_LOADTILE.

---

## Related

- Uses: [residentstate](../../Include/Common/residentstate.md), [texture_request](../../Include/Common/texture_request.md), [resident_texture_menu_views](../../Include/Render/resident_texture_menu_views.md), [textload_loadtextureframe](../../Include/Texture/textload_loadtextureframe.md), [Source/Engine/session](session.md)
- Used By: [loader](Cache/loader.md), [vhandler](Virtual/vhandler.md), [geometry](geometry.md), [tengine](tengine.md)
- Related Blobs: none
