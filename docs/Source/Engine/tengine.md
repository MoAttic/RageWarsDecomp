<!-- cakeunbake:generated, do not edit by hand -->

[Prev](simppool.md) | [Up](../../Home.md) | [Next](textload.md)

# tengine

Source: `Source/Engine/tengine.c`

## Data

None.

## Functions

### Tengine_LoadSelectedTexture

```c
void Tengine_LoadSelectedTexture(void);
```

Loads the entry selected in the us-rev1 texture viewer and formats its title.

Behavior:

- Unlocks the previously selected resource, zeroes the viewer reset words and requests pack entry g_artsendTextureViewer.selectionIndex. It records the entry's tables, the texture and palette picked by the frame selection modulo their counts, and clears overridesOff. It writes the title into displayData and zeroes frameCount.

Note: A negative frame selection is raised by the texture count until it is not negative, and the raised value is stored back.
Note: For a four-section entry the fourth section is a name; it is cut in place at its first period and appended to the title.

### Tengine_UpdateArtsendTexturePreview

```c
void Tengine_UpdateArtsendTexturePreview(void);
```

Original bug: Stepping back by five wraps with a signed remainder and then negates a negative result, so with fewer than five entries the selection lands on the mirrored index.

Handles the us-rev1 texture viewer controls and draws the viewer title.

Behavior:

- Does nothing while g_textureVariationBypassEnabled is zero. Button 0x10 toggles the viewer's active flag and posts a screen message. With 0x2000 held, 0x200 and 0x100 step the frame selection; otherwise they step the entry by one, and 0x400 and 0x800 by five. A changed selection reloads the entry, frameCount advances and the title is drawn at the lower left.

Note: A step fires on the fourth frame counted for its button. The hold counters are not cleared on release, so short presses accumulate.
Note: The viewer fields selectionIndex, selectionValue and titleWasShown alias the separate selection, frame and changed globals the body writes.

### Tengine_QueryArtsendOverride

```c
s32 Tengine_QueryArtsendOverride(s32 overrideSelector);
```

Answers a texture viewer query with an override pointer or a controller button mask.

Behavior:

- Returns 0 while g_textureVariationBypassEnabled is zero. Selectors 0x101 and 0x102 return the texture and palette overrides, 0x103 and 0x104 the mask of the selector's primary and secondary button, and 0x105 a mask chosen by the selector mode. Selector 0x106 sets the viewer's overridesOff flag.

Parameters:

- `overrideSelector`: Query code; 0x101 to 0x106 are recognised.

Returns: The override pointer as an integer or a button mask: mode 0 gives 8, modes 1, 3 and 5 give 4, mode 2 gives 32 and mode 4 gives 16. Returns 0 for selector 0x106, an unknown selector or a mode above 5.

Note: Selectors 0x101 to 0x105 read the loaded entry, so Tengine_LoadSelectedTexture MUST have run first. Session code registers this function as the debug link callback.

---

## Related

- Uses: [pakqueuestate](../../Include/Common/pakqueuestate.md), [residentstate](../../Include/Common/residentstate.md), [texture_request](../../Include/Common/texture_request.md), [resident_texture_menu_views](../../Include/Render/resident_texture_menu_views.md), [Source/Engine/session](session.md), [textload](textload.md)
- Used By: none
- Related Blobs: none
