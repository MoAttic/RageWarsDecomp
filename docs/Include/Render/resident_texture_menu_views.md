<!-- cakeunbake:generated, do not edit by hand -->

[Prev](rangenode.md) | [Up](../../Home.md) | [Next](sequence_prompt_state_views.md)

# resident_texture_menu_views

Source: `Include/Render/resident_texture_menu_views.h`

## Data

### struct ResidentSlot

```c
struct ResidentSlot
```

Slot of the resident texture menu.

Behavior:

- The texture menu reads the override switch and the selected resource word through this layout.

### struct ResidentEntry

```c
struct ResidentEntry
```

Entry of the resident texture menu.

Behavior:

- The texture menu reads the resource and the palette of an entry through this layout.

### struct SelectionTextLoadApplyArtsendTextureOverride

```c
struct SelectionTextLoadApplyArtsendTextureOverride
```

Texture override of the selection text load.

Behavior:

- The text load reads the value and the alternative of the override through this layout.

### struct FrontendInputSelector

```c
struct FrontendInputSelector
```

Frontend action mapping selected by g_artsendActionMappingSelection.

Behavior:

- The frontend maps its buttons by the mode and the two buttons of the selector.

### struct ArtsendTextureMenuState

```c
struct ArtsendTextureMenuState
```

The us-rev1 resident texture menu state (g_artsendTextureViewer, 0x21BC bytes): TextLoad_ResetArtsendTextureState clears it, Tengine_LoadSelectedTexture loads the selected entry and Tengine_UpdateArtsendTexturePreview steps the selection.

Behavior:

- The texture viewer keeps its selection, loaded entry, overrides and tables in this record.

### struct ArtsendTextureSelection

```c
struct ArtsendTextureSelection
```

Selection of the texture viewer.

Behavior:

- The texture viewer reads the selected index and value and whether the selection changed.

## Functions

None.

---

## Related

- Uses: [residentstate](../Common/residentstate.md), [round_session](../Common/round_session.md), [sequence_prompt_state_views](sequence_prompt_state_views.md)
- Used By: [Source/Engine/session](../../Source/Engine/session.md), [simppool](../../Source/Engine/simppool.md), [tengine](../../Source/Engine/tengine.md), [textload](../../Source/Engine/textload.md)
- Related Blobs: none
