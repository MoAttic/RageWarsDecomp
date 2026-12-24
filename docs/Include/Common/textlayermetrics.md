<!-- cakeunbake:generated, do not edit by hand -->

[Prev](struct_fade_meter_record.md) | [Up](../../Home.md) | [Next](texture.md)

# textlayermetrics

Source: `Include/Common/textlayermetrics.h`

## Data

### struct LayeredText

```c
struct LayeredText
```

A menu entry as the text formatting callbacks read it.

Behavior:

- Text callbacks MUST format into or repoint the message list of this entry.

### struct StyledMenuTextPanel

```c
struct StyledMenuTextPanel
```

A live menu block as the text drawing code reads it.

Behavior:

- Text drawing MUST take selection, position, fade and shadow choices from this block.

### struct PreviewWidget

```c
struct PreviewWidget
```

The 0x188 byte actor definition a preview entry copies and places at the menu.

Behavior:

- Preview code MUST copy the whole record, zero its placement words and build its actor from the copy.

### struct MenuCharacterPreviewState

```c
struct MenuCharacterPreviewState
```

Private block of a menu entry that shows a spinning model.

Behavior:

- Preview code MUST keep the definition copy, the actor and the height together.

### struct PakMenuVirtualNode

```c
struct PakMenuVirtualNode
```

A live menu block as the list draw dispatcher walks it.

Behavior:

- Dispatch MUST call the draw callback of each menu, following the previous links.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [level_actor](level_actor.md), [session_state](session_state.md), [vector](vector.md), [built_menu](../Menu/built_menu.md), [option_and_text_layer_views](../Menu/option_and_text_layer_views.md), [types](../types.md)
- Used By: [frontend_video_mode](frontend_video_mode.md), [timing_world](timing_world.md), [optioneditstate](../Menu/optioneditstate.md), [player_settings_text](../Menu/player_settings_text.md)
- Related Blobs: none
