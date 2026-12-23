<!-- cakeunbake:generated, do not edit by hand -->

[Prev](residentstate.md) | [Up](../../Home.md) | [Next](response.md)

# respawn_menu_actor

Source: `Include/Common/respawn_menu_actor.h`

## Data

### struct ControllerPakMenuActorView

```c
struct ControllerPakMenuActorView
```

No docblock yet.

Behavior:

- Partial view of a menu actor that exposes the flag words read by the Controller Pak menu.

### struct ControllerPakMenuContext

```c
struct ControllerPakMenuContext
```

No docblock yet.

Behavior:

- Menu callback context that carries the Controller Pak menu actor view and the owning player address.

### struct PlayerRespawnMenuActor

```c
struct PlayerRespawnMenuActor
```

No docblock yet.

Behavior:

- Partial view of a player actor that exposes the respawn delay in frames and the computer controlled flag.

### struct PlayerRespawnMenuContext

```c
struct PlayerRespawnMenuContext
```

No docblock yet.

Behavior:

- Menu callback context that points at the player actor whose respawn state the menu reads.

### struct Leaf

```c
struct Leaf
```

No docblock yet.

Behavior:

- Innermost record of the nested menu flag chain that holds a single flag byte at offset 0x8E.

### struct Middle

```c
struct Middle
```

No docblock yet.

Behavior:

- Intermediate record of the nested menu flag chain that links to the Leaf holding the flag byte.

### struct NestedPlayerMenuFlagContext

```c
struct NestedPlayerMenuFlagContext
```

No docblock yet.

Behavior:

- Menu callback context whose Middle pointer leads through a Leaf to a player menu flag byte.

### struct PlayerMenuFlagContext

```c
struct PlayerMenuFlagContext
```

No docblock yet.

Behavior:

- Menu callback context that carries the menu actor view and the parent Player used for flag lookups.

### struct PlayerMenuResumeActor

```c
struct PlayerMenuResumeActor
```

No docblock yet.

Behavior:

- Partial view of a menu actor that exposes its waiting flag and the profile flag info pointer used when resuming.

### struct PlayerMenuResumeContext

```c
struct PlayerMenuResumeContext
```

No docblock yet.

Behavior:

- Menu callback context that points at the menu actor being resumed.

### struct CaptionEntry

```c
struct CaptionEntry
```

No docblock yet.

Behavior:

- Layout record for one caption that stores its width, X and Y screen position and horizontal and vertical scale.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [textlayermetrics](textlayermetrics.md), [types](../types.md)
- Used By: none
- Related Blobs: none
