<!-- cakeunbake:generated, do not edit by hand -->

[Prev](memory_stream_buffer.md) | [Up](../../Home.md) | [Next](menu_model_preview.md)

# menu_match_globals

Source: `Include/Common/menu_match_globals.h`

## Data

### struct MatchModes

```c
struct MatchModes
```

No docblock yet.

Behavior:

- Match game-mode switches for tag, capture the flag and remote session, which the reaction messages use to pick their text.

### struct MenuMatchGlobals

```c
struct MenuMatchGlobals
```

No docblock yet.

Behavior:

- Resident root of the frontend match state, with the camera list, fallback camera, menu settings, status words and match modes.

## Functions

None.

---

## Related

- Uses: [playerai_playerai](../Ai/Playerai/playerai_playerai.md), [gameplay_camera](gameplay_camera.md), [rendercounters](rendercounters.md), [types](../types.md)
- Used By: [game_player_and_menu_state](game_player_and_menu_state.md), [gameplay_sound_table](gameplay_sound_table.md), [menu_ui_providers](menu_ui_providers.md), [resident](../../Source/Frontend/resident.md), [optionscene](../../Source/Menu/optionscene.md)
- Related Blobs: none
