<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frag_tag_scores.md) | [Up](../../Home.md) | [Next](game_player_and_menu_state.md)

# frontend_video_mode

Source: `Include/Common/frontend_video_mode.h`

## Data

### struct FrontendVideoModeParameters

```c
struct FrontendVideoModeParameters
```

Parameters of one frontend video mode.

Behavior:

- Setting a mode MUST apply the size, offsets and borders together.

### struct FrontendVideoDimensions

```c
struct FrontendVideoDimensions
```

Size of a frontend video mode.

Behavior:

- Readers MUST step through the mode table by the whole record.

### struct FrontendScreenViewport

```c
struct FrontendScreenViewport
```

Gameplay camera resized as a screen view.

Behavior:

- A video mode change MUST reset the view origin and size of every linked camera.

### struct VideoViewList

```c
struct VideoViewList
```

Camera group header followed by the default view.

Behavior:

- The default view MUST be resized even when the linked list is empty.

## Functions

None.

---

## Related

- Uses: [gameplay_camera](gameplay_camera.md), [pak_menu](pak_menu.md), [sharedplayer](sharedplayer.md), [textlayermetrics](textlayermetrics.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [common](../../Source/Data/common.md)
- Related Blobs: none
