<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_prompt_lines.md) | [Up](../../Home.md) | [Next](playersettings.md)

# player_settings_text

Source: `Include/Menu/player_settings_text.h`

## Data

### struct PlayerOptions

```c
struct PlayerOptions
```

A player's option record as the settings screens edit it: the record an owner holds at 0x5D8, or the defaults g_playerPartnerNameFallback.

Behavior:

- Settings rows MUST edit this record through the player of the menu, or the fallback record when there is none.

### struct MenuPlayerContext

```c
struct MenuPlayerContext
```

The head of a live menu block, up to the player the menu belongs to.

Behavior:

- Menu callbacks MUST reach the menu entries and the owning player through this layout.

## Functions

None.

---

## Related

- Uses: [textlayermetrics](../Common/textlayermetrics.md), [built_menu](built_menu.md), [types](../types.md)
- Used By: [game_and_player_options](Items/game_and_player_options.md), [playerai](../../Source/Ai/playerai.md), [playerstate](../../Source/Menu/Misc/playerstate.md), [initial](../../Source/Multi/initial.md), [confirming](../../Source/Ovlgame/confirming.md)
- Related Blobs: none
