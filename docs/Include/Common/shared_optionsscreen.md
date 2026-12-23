<!-- cakeunbake:generated, do not edit by hand -->

[Prev](shared_menuselection.md) | [Up](../../Home.md) | [Next](shared_particleinstance.md)

# shared_optionsscreen

Source: `Include/Common/shared_optionsscreen.h`

## Data

### struct Shared_MenuReply

```c
struct Shared_MenuReply
```

No docblock yet.

Behavior:

- Reply of a menu request that holds the returned value and a ready flag.

### struct Shared_MenuObject

```c
struct Shared_MenuObject
```

No docblock yet.

Behavior:

- Menu owned settings object that exposes eight player settings records and the language byte at fixed offsets.

### struct Shared_MenuData

```c
struct Shared_MenuData
```

No docblock yet.

Behavior:

- Overlaid views of the menu data block that expose either the transient players, reset mode, stage and pause state or the dialog owner and game.

### struct Shared_MenuContext

```c
struct Shared_MenuContext
```

No docblock yet.

Behavior:

- Context of the camera and menu sequence player that holds callbacks, timing, track requests, fade state and queued messages.

## Functions

None.

---

## Related

- Uses: [gameplay_settings](gameplay_settings.md), [runtime_declarations](runtime_declarations.md), [session_state](session_state.md), [shared_gameslot](shared_gameslot.md), [sharedplayer](sharedplayer.md), [track_transform_keys](track_transform_keys.md), [options_types](../Menu/options_types.md), [types](../types.md)
- Used By: [pak_load](../Menu/pak_load.md)
- Related Blobs: none
