<!-- cakeunbake:generated, do not edit by hand -->

[Prev](struct_fade_meter_record.md) | [Up](../../Home.md) | [Next](texture.md)

# textlayermetrics

Source: `Include/Common/textlayermetrics.h`

## Data

### struct LayeredText

```c
struct LayeredText
```

No docblock yet.

Behavior:

- Layered text entry with a mode, flags, spacing and a per language array of message strings.

### struct StyledMenuTextPanel

```c
struct StyledMenuTextPanel
```

No docblock yet.

Behavior:

- Styled menu text panel with selected index, screen position, entry list and count, alpha and fade, shadow state and bounds data.

### struct PakMenuInputStateView

```c
struct PakMenuInputStateView
```

No docblock yet.

Behavior:

- Partial view of a Controller Pak menu exposing its held buttons, newly pressed buttons and first history word.

### struct PreviewWidget

```c
struct PreviewWidget
```

No docblock yet.

Behavior:

- Menu preview widget with a position and depth, a direction vector and a size.

### struct MenuCharacterPreviewState

```c
struct MenuCharacterPreviewState
```

No docblock yet.

Behavior:

- Character preview state in a menu holding the selection, a preview widget, an embedded actor, an active flag and a size.

### struct PakMenuVirtualNode

```c
struct PakMenuVirtualNode
```

No docblock yet.

Behavior:

- Controller Pak menu node with a virtual function table pointer at offset 0x14 and a link to the next node.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [level_actor](level_actor.md), [session_state](session_state.md), [built_menu](../Menu/built_menu.md), [option_and_text_layer_views](../Menu/option_and_text_layer_views.md), [types](../types.md)
- Used By: [frontend_video_mode](frontend_video_mode.md), [pak_preview_selection](pak_preview_selection.md), [respawn_menu_actor](respawn_menu_actor.md), [timing_world](timing_world.md), [optioneditstate](../Menu/optioneditstate.md), [player_settings_text](../Menu/player_settings_text.md)
- Related Blobs: none
