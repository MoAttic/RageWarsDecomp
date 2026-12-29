<!-- cakeunbake:generated, do not edit by hand -->

[Prev](onscrn.md) | [Up](../Home.md) | [Next](ovlgame.md)

# options

Source: `Include/options.h`, `Source/options.c`

## Data

### struct MatchOptionsScreen

```c
struct MatchOptionsScreen
```

Match options screen state.

Behavior:

- The match options screen keeps its transition state, widgets and count limits in this record.

## Functions

### Options_CreateOptionsPage

```c
s32 Options_CreateOptionsPage(void);
```

Builds the options page with its lists and sliders.

Behavior:

- The page shows the blood mode, split screen and other lists and sliders at the values held in the game settings.

Returns: Result of the page creation.

### Options_OpenOptionsScreen

```c
s32 Options_OpenOptionsScreen(void *node);
```

Opens the options screen on its first page.

Behavior:

- The screen state is allocated, music playback is switched and other audio stopped, and the tabs are placed for page one of four.

Parameters:

- `node`: Root of the menu tree.

Returns: Result of the open.

---

## Related

- Uses: [game_session](../Include/Common/game_session.md), [osviscale](../Include/Common/osviscale.md), [game_options_labels](../Include/Frontend/game_options_labels.md), [scroll](../Include/Menu/scroll.md), [types](../Include/types.md), [menuimage](Frontend/menuimage.md)
- Used By: [match_options](Frontend/match_options.md)
- Related Blobs: none
