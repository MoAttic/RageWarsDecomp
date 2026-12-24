<!-- cakeunbake:generated, do not edit by hand -->

[Prev](self.md) | [Up](../../Home.md) | [Next](shared_debugfield.md)

# session_state

Source: `Include/Common/session_state.h`

## Data

### struct MessageList

```c
struct MessageList
```

The open menus of one owner: an intrusive list of menu nodes and the slot the next menu takes.

Behavior:

- Head of the on-screen menu list, with its link offsets, live node count and list rotation.

### struct RosterEntry

```c
struct RosterEntry
```

Roster record of one player slot, 0x96 bytes apart.

Behavior:

- Session code reads whether the slot is active and which team it plays for.

### struct Settings580

```c
struct Settings580
```

The option bytes and eight player roster at the start of the game settings record.

Behavior:

- Session settings block that holds the trial kind, an allowed flag and a roster of eight player entries.

### struct GameRules

```c
struct GameRules
```

The match clock, limits, scores and frag tag and capture the flag state, laid out as CGameStatus.

Behavior:

- Rules and running match state inside the owning GameSession, including time and score limits, team points, rounds and the human won flag.

### struct GameSessionState

```c
struct GameSessionState
```

The fallback camera message list, the globals up to the game settings and the settings record, as one run of memory.

Behavior:

- Game session record that combines the message list, session settings and match rules at their measured offsets.

## Functions

None.

---

## Related

- Uses: [gameplay_settings](gameplay_settings.md), [types](../types.md)
- Used By: [game_session](game_session.md), [gameplay_camera](gameplay_camera.md), [runtime_declarations](runtime_declarations.md), [shared_optionsscreen](shared_optionsscreen.md), [textlayermetrics](textlayermetrics.md), [player_rules](../Game/player_rules.md), [menu_createmenufromparameters](../Menu/menu_createmenufromparameters.md), [nav](../../Source/Ai/nav.md)
- Related Blobs: none
