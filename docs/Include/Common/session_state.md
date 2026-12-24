<!-- cakeunbake:generated, do not edit by hand -->

[Prev](self.md) | [Up](../../Home.md) | [Next](shared_debugfield.md)

# session_state

Source: `Include/Common/session_state.h`

## Data

### struct MessageList

```c
struct MessageList
```

No docblock yet.

Behavior:

- Head of the on-screen message list that stores the first menu node, a flag and the list rotation.

### struct RosterEntry

```c
struct RosterEntry
```

No docblock yet.

Behavior:

- Roster record of one player slot that exposes the active flag at offset 0x78 and the team byte at offset 0x92.

### struct Settings580

```c
struct Settings580
```

No docblock yet.

Behavior:

- Session settings block that holds the trial kind, an allowed flag and a roster of eight player entries.

### struct GameRules

```c
struct GameRules
```

No docblock yet.

Behavior:

- Rules and running match state inside the owning GameSession, including time and score limits, team points, rounds and the human won flag.

### struct GameSessionState

```c
struct GameSessionState
```

No docblock yet.

Behavior:

- Game session record that combines the message list, session settings and match rules at their measured offsets.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [game_session](game_session.md), [gameplay_camera](gameplay_camera.md), [runtime_declarations](runtime_declarations.md), [shared_optionsscreen](shared_optionsscreen.md), [textlayermetrics](textlayermetrics.md), [player_rules](../Game/player_rules.md), [menu_createmenufromparameters](../Menu/menu_createmenufromparameters.md), [nav](../../Source/Ai/nav.md)
- Related Blobs: none
