<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game_player_and_menu_state.md) | [Up](../../Home.md) | [Next](gameplay_camera.md)

# game_session

Source: `Include/Common/game_session.h`

## Data

### struct GameSession

```c
struct GameSession
```

No docblock yet.

Behavior:

- Aggregate state of one running game session, holding the display ring, world, HUD, player pools, screen message owners, render settings and fade transition.

## Functions

None.

---

## Related

- Uses: [display](display.md), [hud_effects](hud_effects.md), [player_pool_and_inode_cache_views](player_pool_and_inode_cache_views.md), [rendersettings](rendersettings.md), [session_state](session_state.md), [world](world.md), [types](../types.md), [channel](../../Source/Engine/Audio/channel.md)
- Used By: [handle_unlocked_level_selection_body](../Menu/handle_unlocked_level_selection_body.md), [actionai](../../Source/Ai/Devices/actionai.md), [Source/Ai/Devices/actionhit](../../Source/Ai/Devices/actionhit.md), [damageai](../../Source/Ai/Devices/damageai.md), [Source/Ai/Nav/player](../../Source/Ai/Nav/player.md), [player_updateplayercamera](../../Source/Ai/player_updateplayercamera.md), [T2SoundElement](../../Source/Engine/Audio/T2SoundElement.md), [sequence](../../Source/Engine/Cinema/sequence.md), [Source/Frontend/game](../../Source/Frontend/game.md), [resident](../../Source/Frontend/resident.md), [timed](../../Source/Frontend/timed.md), [Source/Menu/Items/game](../../Source/Menu/Items/game.md), [snapshot](../../Source/Menu/Pak/snapshot.md), [timer](../../Source/Menu/Pak/timer.md), [Source/Menu/pak](../../Source/Menu/pak.md), [initial](../../Source/Multi/initial.md), [Source/Ovlgame/player](../../Source/Ovlgame/player.md), [smp_overlay](../../Source/Ui/Tsmos/Smp/smp_overlay.md), [tsmos_setidletimer](../../Source/Ui/Tsmos/tsmos_setidletimer.md), [fx](../../Source/fx.md), [Source/menu](../../Source/menu.md), [onscrn](../../Source/onscrn.md), [options](../../Source/options.md), [pause](../../Source/pause.md)
- Related Blobs: none
