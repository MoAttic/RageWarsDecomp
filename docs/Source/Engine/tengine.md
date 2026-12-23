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

Loads the selected entry of the texture viewer.

Behavior:

- Releases the previous viewer entry, loads entry g_artsendTextureViewer.selectionIndex from the resident pack, wraps the frame selection into its texture and palette tables and prints the "tex N frm F of C" title.

### Tengine_UpdateArtsendTexturePreview

```c
void Tengine_UpdateArtsendTexturePreview(void);
```

Handles the texture viewer inputs and draws its display.

Behavior:

- Does nothing while the texture variation bypass is off. A button 0x10 press toggles the viewer title and posts an activated or deactivated message. With the 0x2000 button held, buttons 0x200 and 0x100 step the frame selection by one after a hold of 4 frames. Without it, buttons 0x200 and 0x100 step the texture index by one and buttons 0x400 and 0x800 step it by five, each wrapped by the texture count. A change reloads the viewer entry through Tengine_LoadSelectedTexture, and the viewer title is drawn at the lower left of the screen.

### Tengine_QueryArtsendOverride

```c
s32 Tengine_QueryArtsendOverride(s32 overrideSelector);
```

Answers a frontend input selector from the texture viewer.

Behavior:

- Returns 0 while the texture variation bypass is off. Selectors 0x101 and 0x102 return the texture and palette overrides, 0x103 and 0x104 return the mask of the selector's primary and secondary button, and 0x105 and above decode the selector mode into its current button mask.

Parameters:

- `overrideSelector`: Selector code, from 0x101 to 0x106.

Returns: The override, button mask or 0.

---

## Related

- Uses: [pakqueuestate](../../Include/Common/pakqueuestate.md), [residentstate](../../Include/Common/residentstate.md), [texture_request](../../Include/Common/texture_request.md), [resident_texture_menu_views](../../Include/Render/resident_texture_menu_views.md), [Source/Engine/session](session.md), [textload](textload.md)
- Used By: none
- Related Blobs: none
