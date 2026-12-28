<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_score_table.md) | [Up](../../Home.md) | [Next](probe.md)

# player_settings

Source: `Include/Common/player_settings.h`

## Data

### struct PlayerSettings

```c
struct PlayerSettings
```

Settings and match statistics of one player.

Behavior:

- A 0x96 byte record. The match settings, the player's profile pointer and the fallback record of the settings screens MUST all be read through this layout.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [aiprofile](aiprofile.md), [gameplay_reactions](gameplay_reactions.md), [gameplay_transition](gameplay_transition.md), [level_spawn](level_spawn.md), [runtime_declarations](runtime_declarations.md), [selectionscreenstate](selectionscreenstate.md), [shared_gameslot](shared_gameslot.md), [shared_optionsscreen](shared_optionsscreen.md), [player_menu_records](../Frontend/player_menu_records.md), [game_and_player_options](../Menu/Items/game_and_player_options.md), [match_qualifies](../../Source/Achieve/match_qualifies.md), [match_reason](../../Source/Ui/Tsmos/Screens/match_reason.md)
- Related Blobs: none
