<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mtx.md) | [Up](../../Home.md) | [Next](music_track_volume.md)

# multiplayeroptions

Source: `Include/Common/multiplayeroptions.h`

## Data

### struct PlayerBodyMotionView

```c
struct PlayerBodyMotionView
```

No docblock yet.

Behavior:

- Player body view exposing its position, vertical speed and input flags.

### struct BodyPlayerUpdateStandingState

```c
struct BodyPlayerUpdateStandingState
```

No docblock yet.

Behavior:

- Player body view read while standing, exposing the position, surface pointer, stroke, flags and heading.

### struct PlayerSequenceActorView

```c
struct PlayerSequenceActorView
```

No docblock yet.

Behavior:

- Player actor view used by sequences, exposing the model record index pointer, scale, view pointer, state flags and sequence enable flag.

### struct BodyPlayerUpdateWadingState

```c
struct BodyPlayerUpdateWadingState
```

No docblock yet.

Behavior:

- Player body view read while wading, exposing the position, surface pointer, stroke and flags.

### struct PlayerRespawnBodyView

```c
struct PlayerRespawnBodyView
```

No docblock yet.

Behavior:

- Player body view used on respawn, exposing the three motion words at offset 0x1C.

### struct TargetLockAttackerView

```c
struct TargetLockAttackerView
```

No docblock yet.

Behavior:

- Attacker view used for target locking, exposing the target probe state and the id of the attacker's weapon.

### struct BodyPlayerUpdateFloatingState

```c
struct BodyPlayerUpdateFloatingState
```

No docblock yet.

Behavior:

- Player body view read while floating, exposing the position, stroke and flags.

### struct PlayerGroundContactView

```c
struct PlayerGroundContactView
```

No docblock yet.

Behavior:

- Ground contact view of a player, exposing the surface speed factor at offset 0x30 and the contact flags.

### struct Tuning

```c
struct Tuning
```

No docblock yet.

Behavior:

- Tuning record exposing the stroke sound id at offset 0x22.

### struct ActorHealthDefinition

```c
struct ActorHealthDefinition
```

No docblock yet.

Behavior:

- Actor definition with a header followed by a 32-bit health word, selected by the definition kind.

### struct PickupHealthActorDefinition

```c
struct PickupHealthActorDefinition
```

No docblock yet.

Behavior:

- Pickup actor definition with a header followed by a 16-bit health halfword, selected by the definition kind.

### struct MovementDescriptor

```c
struct MovementDescriptor
```

No docblock yet.

Behavior:

- Movement descriptor with a health definition body, a speed, a secondary level and a level.

### struct PlayerWeaponsUpdatePlayerCamera

```c
struct PlayerWeaponsUpdatePlayerCamera
```

No docblock yet.

Behavior:

- Player view read when the camera updates, with camera mode, input, pitch base, crouch, duck, angles, sway, eye position and zoom.

### struct BodyWeaponsUpdatePlayerCamera

```c
struct BodyWeaponsUpdatePlayerCamera
```

No docblock yet.

Behavior:

- Player body view read when the camera updates, with its position, room, rotation quaternion and heading.

### struct PlayerViewSavedBytes

```c
struct PlayerViewSavedBytes
```

No docblock yet.

Behavior:

- Player view exposing a single saved byte at offset 1312.

### struct PlayerSequenceResourceView

```c
struct PlayerSequenceResourceView
```

No docblock yet.

Behavior:

- Sequence resource view exposing the resource flag bits at offset 0x44 and the X, Y and Z scale.

### struct Shared_HudOwner

```c
struct Shared_HudOwner
```

No docblock yet.

Behavior:

- HUD owner record holding a score, count, name, active flag and team of the player that owns a HUD.

### struct Shared_HudPlayer

```c
struct Shared_HudPlayer
```

No docblock yet.

Behavior:

- Player view read by the HUD, with health, lives, ammo, weapon, score and count animation state, name fades and effect buffers.

### struct SharedMovement

```c
struct SharedMovement
```

No docblock yet.

Behavior:

- Movement tuning with acceleration, speed limit, decay, strafe, boost and lift values, plus the boost sound id.

### struct PlayerFlyModeView

```c
struct PlayerFlyModeView
```

No docblock yet.

Behavior:

- Player view used in fly mode, exposing the controller, action, forward and lateral input and speed, motion flags and previous position.

### struct TargetLockTargetView

```c
struct TargetLockTargetView
```

No docblock yet.

Behavior:

- Target view used for target locking, exposing the actor definition, render flags, health, lock state and view pointer.

### struct PlayerFlyBodyView

```c
struct PlayerFlyBodyView
```

No docblock yet.

Behavior:

- Player body view used in fly mode, exposing the position, model, vertical speed and yaw.

### struct DraftAimPlayer

```c
struct DraftAimPlayer
```

No docblock yet.

Behavior:

- Player view used for aim assist, exposing the position, height, special aim vector, weapon and next player pointer.

### struct DraftAimWeapon

```c
struct DraftAimWeapon
```

No docblock yet.

Behavior:

- Weapon view used for aim assist, exposing the weapon angle at offset 0x1C.

### struct ThrowDefinition

```c
struct ThrowDefinition
```

No docblock yet.

Behavior:

- Definition of a throwable actor holding its kind.

### struct ThrowState

```c
struct ThrowState
```

No docblock yet.

Behavior:

- Throw state of an actor holding its flags, active flag, throw kind and timer.

### struct ThrowActor

```c
struct ThrowActor
```

No docblock yet.

Behavior:

- Thrown actor with its category, definition pointer, velocity vector and embedded throw state.

### struct ThrowPlayer

```c
struct ThrowPlayer
```

No docblock yet.

Behavior:

- Player view used when throwing, exposing the effect pointer, flags, speed and the selected throw actor.

### struct ThrowPosition

```c
struct ThrowPosition
```

No docblock yet.

Behavior:

- Position view used when throwing, exposing the position vector and the throw angle.

### struct PowerHudAnimation

```c
struct PowerHudAnimation
```

No docblock yet.

Behavior:

- Animation state of one power HUD counter, holding its object pointer, state, screen position and last shown value.

### struct PowerHudPlayer

```c
struct PowerHudPlayer
```

No docblock yet.

Behavior:

- Player view read by the power HUD, with three ammo values, the weapon, three counter animations and their refresh flags.

## Functions

None.

---

## Related

- Uses: [actor_definition](actor_definition.md), [aiprofile](aiprofile.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [aim_types](../Weapons/aim_types.md), [types](../types.md), [player_updateplayercamera](../../Source/Ai/player_updateplayercamera.md)
- Used By: [source](../Ai/source.md), [frag_tag_scores](frag_tag_scores.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md)
- Related Blobs: none
