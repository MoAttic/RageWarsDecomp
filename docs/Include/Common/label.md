<!-- cakeunbake:generated, do not edit by hand -->

[Prev](integerstate2c.md) | [Up](../../Home.md) | [Next](legacy_collision_actor.md)

# label

Source: `Include/Common/label.h`

## Data

### struct PreviewPositionView

```c
struct PreviewPositionView
```

No docblock yet.

Behavior:

- Partial view of a preview model exposing its world position vector.

### struct Object49C

```c
struct Object49C
```

No docblock yet.

Behavior:

- Partial view of an overlay object that exposes the value word at offset 0x49C.

### struct PreviewFacingView

```c
struct PreviewFacingView
```

No docblock yet.

Behavior:

- Partial view of a preview model exposing its facing vector.

### struct PreviewAngleView

```c
struct PreviewAngleView
```

No docblock yet.

Behavior:

- Partial view of a preview model exposing its rotation angle.

### struct FrontendPreviewMenuView

```c
struct FrontendPreviewMenuView
```

No docblock yet.

Behavior:

- Partial view of a frontend preview menu that exposes the start of its model data.

### struct ProfileStatisticsScreen

```c
struct ProfileStatisticsScreen
```

No docblock yet.

Behavior:

- Profile statistics screen holding a handle, an index and the formatted kills, wins, deaths, score and count text buffers.

### struct NodeFrontendAnimateSlotSelectionMenu

```c
struct NodeFrontendAnimateSlotSelectionMenu
```

No docblock yet.

Behavior:

- Slot selection menu node holding a style byte and the x and y screen position that the frontend animates.

### struct MenuFrontendRefreshUnlockedFocusLabel

```c
struct MenuFrontendRefreshUnlockedFocusLabel
```

No docblock yet.

Behavior:

- Partial view of a menu used to refresh the unlocked focus label, exposing the focused widget, its label and the player index.

### struct OverlayWidgetListView

```c
struct OverlayWidgetListView
```

No docblock yet.

Behavior:

- Partial view of an overlay widget list holding the item count followed by the item pointers.

### struct FrontendPanelTransitionView

```c
struct FrontendPanelTransitionView
```

No docblock yet.

Behavior:

- Frontend panel transition state holding the left and right slot nodes with their steps, the state, timer, fade, group nodes and alpha step.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [menu_model_preview](menu_model_preview.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [Include/Frontend/frontend](../Frontend/frontend.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [frontend_drawmodelpreview](../Frontend/frontend_drawmodelpreview.md), [results_player_panels](../Frontend/results_player_panels.md)
- Related Blobs: none
