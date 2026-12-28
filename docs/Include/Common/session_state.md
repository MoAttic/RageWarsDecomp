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

- Uses: [shared_gameslot](shared_gameslot.md), [types](../types.md)
- Used By: [game_session](game_session.md), [gameplay_camera](gameplay_camera.md), [runtime_declarations](runtime_declarations.md), [shared_optionsscreen](shared_optionsscreen.md), [textlayermetrics](textlayermetrics.md), [spawnai](../../Source/Ai/Devices/spawnai.md), [nav](../../Source/Ai/nav.md)
- Related Blobs: none
