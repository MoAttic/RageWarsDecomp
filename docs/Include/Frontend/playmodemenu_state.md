<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_menu_records.md) | [Up](../../Home.md) | [Next](results_layouts.md)

# playmodemenu_state

Source: `Include/Frontend/playmodemenu_state.h`

## Data

### struct PlayModeMenuState

```c
struct PlayModeMenuState
```

The 28-byte play-mode menu screen record Frontend_InitPlayModeMenu allocates: the menu music slider, the prompt and title widgets, the opening countdown (set to the controller mode), the scroll countdown, and the screen Frontend_ApplyModeChoice goes to.

Behavior:

- Holds the live state of the play mode menu, its widgets and countdowns and the screen the chosen mode leads to.

## Functions

None.

---

## Related

- Uses: [Include/Frontend/frontend](frontend.md), [types](../types.md)
- Used By: [menu_choice](../../Source/Frontend/menu_choice.md)
- Related Blobs: none
