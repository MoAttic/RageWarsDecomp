<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gameplay_reactions.md) | [Up](../../Home.md) | [Next](gameplay_settings.md)

# gameplay_round_rules

Source: `Include/Common/gameplay_round_rules.h`

## Data

### struct FragTagPlayerStateView

```c
struct FragTagPlayerStateView
```

No docblock yet.

Behavior:

- Player view for the frag tag selection, holding position, model, health, body and weapon state, animation state, profile link and computer control flag.

### struct FragTagSelectionProfileView

```c
struct FragTagSelectionProfileView
```

No docblock yet.

Behavior:

- Profile view used when picking frag tag players, exposing the team, assigned flag and selected flag.

### struct PlayerCameraTargetView

```c
struct PlayerCameraTargetView
```

No docblock yet.

Behavior:

- Camera view of a player used as a target, holding position, orientation, transform matrix, viewport rectangle and a disabled flag.

### struct FragTagActiveProfileView

```c
struct FragTagActiveProfileView
```

No docblock yet.

Behavior:

- Profile view that exposes the signed frag tag enabled flag of the active player.

### struct FragTagActorModelView

```c
struct FragTagActorModelView
```

No docblock yet.

Behavior:

- Model view of a frag tag actor that exposes the model identifier.

### struct FragTagPlayerInputView

```c
struct FragTagPlayerInputView
```

No docblock yet.

Behavior:

- Player view for frag tag input handling, with the same layout as the player state view but a profile pointer typed for the enable flag.

### struct FragTagCameraStateView

```c
struct FragTagCameraStateView
```

No docblock yet.

Behavior:

- Camera view for the frag tag selection, exposing the viewport rectangle and the disabled flag.

### struct FragTagEnableProfileView

```c
struct FragTagEnableProfileView
```

No docblock yet.

Behavior:

- Profile view that exposes the unsigned frag tag enabled flag of a player.

### struct FragTagTeamProfileView

```c
struct FragTagTeamProfileView
```

No docblock yet.

Behavior:

- Profile view used when balancing frag tag teams, exposing the team, enabled flag and selected flag.

### struct FragTagAssignmentProfileView

```c
struct FragTagAssignmentProfileView
```

No docblock yet.

Behavior:

- Profile view used when assigning frag tag players, exposing the enabled flag and the assigned flag.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [playerai](../../Source/Ai/playerai.md), [weaponai](../../Source/Ai/weaponai.md), [audioworld](../../Source/Engine/Audio/audioworld.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md)
- Related Blobs: none
