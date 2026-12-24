<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Build/earlier_menu.md) | [Up](../../../Home.md) | [Next](Batch/batch_symbols.md)

# game_and_player_options

Source: `Include/Menu/Items/game_and_player_options.h`

## Data

### struct CPlayerOptions

```c
struct CPlayerOptions
```

The SN debug records name the options record g_gameSettings COptions_t and its 0x96-byte player records CPlayerOptions_t; these are views of them with the debug member names and types.

Behavior:

- Holds one player's saved options, kill and death statistics, controls, character, bot settings and name, which the options screens edit and matches read.

### struct COptions

```c
struct COptions
```

The saved game options record with its cheat flags, difficulty, display, audio and control settings and its player records.

Behavior:

- Holds every option the player can change, which the options screens edit and the game reads when it starts a match.

## Functions

### PlayerOptions_Reset

```c
static __inline__ void PlayerOptions_Reset(struct CPlayerOptions *player, s8 controller);
```

Resets a player's options to defaults: controls back to their default values, the controller index kept, and the default name set.

Parameters:

- `player`: Player options record to reset.
- `controller`: Controller index to keep.

---

## Related

- Uses: [gameplay_settings](../../Common/gameplay_settings.md), [menu_item_views](../menu_item_views.md), [player_settings_text](../player_settings_text.md), [types](../../types.md)
- Used By: [Source/Menu/Items/game](../../../Source/Menu/Items/game.md), [Source/Menu/Items/player](../../../Source/Menu/Items/player.md), [return](../../../Source/Menu/Items/return.md), [Source/Ovlgame/player](../../../Source/Ovlgame/player.md), [Source/Ovlgame/scene](../../../Source/Ovlgame/scene.md)
- Related Blobs: none
