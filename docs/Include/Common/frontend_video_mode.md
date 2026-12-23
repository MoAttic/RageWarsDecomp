<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frag_tag_scores.md) | [Up](../../Home.md) | [Next](game_player_and_menu_state.md)

# frontend_video_mode

Source: `Include/Common/frontend_video_mode.h`

## Data

### struct FrontendVideoModeParameters

```c
struct FrontendVideoModeParameters
```

No docblock yet.

Behavior:

- Holds the parameters of one frontend video mode, namely its width, viewport height, horizontal and vertical offsets and border sizes.

### struct FrontendVideoDimensions

```c
struct FrontendVideoDimensions
```

No docblock yet.

Behavior:

- Holds the width and height of a frontend video mode, followed by five further mode words.

### struct FrontendScreenViewport

```c
struct FrontendScreenViewport
```

No docblock yet.

Behavior:

- Views a frontend screen viewport as a linked list node, exposing its width, height and x and y position.

### struct PakCancelActionView

```c
struct PakCancelActionView
```

No docblock yet.

Behavior:

- Views the pak menu state read when a pak action is cancelled, exposing the player, the controller index and the dialog list.

## Functions

None.

---

## Related

- Uses: [pak_menu](pak_menu.md), [sharedplayer](sharedplayer.md), [textlayermetrics](textlayermetrics.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [common](../../Source/Data/common.md)
- Related Blobs: none
