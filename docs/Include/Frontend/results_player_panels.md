<!-- cakeunbake:generated, do not edit by hand -->

[Prev](results_layouts.md) | [Up](../../Home.md) | [Next](results_setup_text.md)

# results_player_panels

Source: `Include/Frontend/results_player_panels.h`

## Data

### struct ResultsPlayerPanel

```c
struct ResultsPlayerPanel
```

One player's panel on the equipment and results screen, with its preview, state, selection, values and item widget.

Behavior:

- Holds what one player sees and has chosen on the equipment screen, which the screen updates and draws once per player.

### struct FourPlayerResultsScreen

```c
struct FourPlayerResultsScreen
```

The four player equipment and results screen, with four player panels, the shared arrows and state, and four badge models.

Behavior:

- Runs the equipment and results screen for up to four players at once, which the frontend creates and steps through its states.

## Functions

None.

---

## Related

- Uses: [label](../Common/label.md), [resident_event_handler](../Common/resident_event_handler.md), [Include/Frontend/frontend](frontend.md), [types](../types.md)
- Used By: [archivedata](archivedata.md), [equip](../../Source/Frontend/equip.md), [menu_image](../../Source/Frontend/menu_image.md), [menuimage](../../Source/Frontend/menuimage.md), [Source/Frontend/player](../../Source/Frontend/player.md)
- Related Blobs: none
