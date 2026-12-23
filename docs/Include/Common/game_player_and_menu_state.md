<!-- cakeunbake:generated, do not edit by hand -->

[Prev](frontend_video_mode.md) | [Up](../../Home.md) | [Next](game_session.md)

# game_player_and_menu_state

Source: `Include/Common/game_player_and_menu_state.h`

## Data

### struct SpecialPickupMatchModeView

```c
struct SpecialPickupMatchModeView
```

No docblock yet.

Behavior:

- Overlay of the match mode block that the special pickup commands read, exposing team mode and the flag pickup, return, carried and dropped state.

### struct SpecialPickupLinkedPlayerOptions

```c
struct SpecialPickupLinkedPlayerOptions
```

No docblock yet.

Behavior:

- Partial view of a player's option record that exposes only the team byte the special pickups compare.

### struct SpecialPickupLinkedPlayerView

```c
struct SpecialPickupLinkedPlayerView
```

No docblock yet.

Behavior:

- Partial view of a linked player record used by pickup effects, exposing options, message camera, bonus duration, reaction flags and the next player link.

### struct GamePlayerAndMenuState

```c
struct GamePlayerAndMenuState
```

No docblock yet.

Behavior:

- Game root holding the player records, the linked list of active players and the match globals. The match globals contain the modes block that pickup commands write.

## Functions

None.

---

## Related

- Uses: [menu_match_globals](menu_match_globals.md), [types](../types.md)
- Used By: [gobjinst](../../Source/Engine/Instance/gobjinst.md), [Source/Ovlgame/scene](../../Source/Ovlgame/scene.md), [pickup](../../Source/pickup.md)
- Related Blobs: none
