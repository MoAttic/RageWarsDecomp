<!-- cakeunbake:generated, do not edit by hand -->

[Prev](shared_debugfield.md) | [Up](../../Home.md) | [Next](shared_menuselection.md)

# shared_gameslot

Source: `Include/Common/shared_gameslot.h`

## Data

### struct Shared_GameSlot

```c
struct Shared_GameSlot
```

No docblock yet.

Behavior:

- Per-slot player setup that stores the enabled flag, slot index, kind, controller, team, bot skill and escort settings.

### struct SceneVisibilitySettings

```c
struct SceneVisibilitySettings
```

No docblock yet.

Behavior:

- The run of game settings from the scene mask to the local view byte, as the actor visibility scan addresses it.

### struct Shared_Game

```c
struct Shared_Game
```

No docblock yet.

Behavior:

- The 0x688-byte game settings record that holds option bytes, unlocked levels, multiplayer rules, eight player slots and match counters.

## Functions

None.

---

## Related

- Uses: [gameplay_settings](gameplay_settings.md), [rendercounters](rendercounters.md), [types](../types.md)
- Used By: [menu_ui_providers](menu_ui_providers.md), [pak_save_text](pak_save_text.md), [results_text](results_text.md), [shared_optionsscreen](shared_optionsscreen.md), [results_setup_text](../Frontend/results_setup_text.md), [instcol](../../Source/Engine/Unicol/instcol.md), [geometry](../../Source/Engine/geometry.md), [playerstate](../../Source/Menu/Misc/playerstate.md), [confirming](../../Source/Ovlgame/confirming.md)
- Related Blobs: none
