<!-- cakeunbake:generated, do not edit by hand -->

[Prev](actorresourceheader.md) | [Up](../../Home.md) | [Next](aiprofile.md)

# ai_behaviour_types

Source: `Include/Common/ai_behaviour_types.h`

## Data

### struct PlayerAimActorView

```c
struct PlayerAimActorView
```

No docblock yet.

Behavior:

- View of a player actor used for aiming. Exposes the current gear at offset 0x594 and the steering value.

### struct PlayerAimBrainView

```c
struct PlayerAimBrainView
```

No docblock yet.

Behavior:

- View of an AI brain used for aiming. Exposes the controlled player pointer and four speed values.

### struct Behaviour

```c
struct Behaviour
```

No docblock yet.

Behavior:

- Behaviour object of a player. Holds the update callback word at offset 0x8.

### struct PitchProfile

```c
struct PitchProfile
```

No docblock yet.

Behavior:

- Profile view used when computing target pitch. Exposes the scaled flag byte at offset 0x8F.

### struct PitchModel

```c
struct PitchModel
```

No docblock yet.

Behavior:

- Model view used when computing target pitch. Exposes the model height at offset 0x12C.

### struct PitchPlayer

```c
struct PitchPlayer
```

No docblock yet.

Behavior:

- Player view used when computing target pitch. Exposes position, profile and model pointers and the transformed flag.

### struct PitchTarget

```c
struct PitchTarget
```

No docblock yet.

Behavior:

- Target view used when computing target pitch. Exposes the targeted player pointer at offset 0x1D8.

### struct PitchBrain

```c
struct PitchBrain
```

No docblock yet.

Behavior:

- Brain view used when computing target pitch. Holds the player and target pointers, current and previous angle, target position and distance.

### struct AiTarget

```c
struct AiTarget
```

No docblock yet.

Behavior:

- Candidate target seen by an AI controller. Holds the position, a flag word where 0x300000 marks it targetable, and the player pointer.

### struct AiBehaviourEntry

```c
struct AiBehaviourEntry
```

No docblock yet.

Behavior:

- One entry of an AI behaviour table. Holds the behaviour id and its enter and update callback words.

### struct AiBehaviourTable

```c
struct AiBehaviourTable
```

No docblock yet.

Behavior:

- Linked table of AI behaviours. Holds the next table pointer, a default animation and the array of behaviour entries.

### struct AiController

```c
struct AiController
```

No docblock yet.

Behavior:

- State of one computer controlled player. Holds the current behaviour, route and target candidates, wheel ray measurements, aim and speed values, and action timers.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [brain](brain.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [rom_callback_word](../Data/rom_callback_word.md), [types](../types.md)
- Used By: [farthest](../Ai/Nav/farthest.md), [integerstate2c](integerstate2c.md), [attack](../../Source/Ai/Nav/attack.md), [behaviour](../../Source/Ai/Nav/behaviour.md), [targetfollow](../../Source/Ai/Nav/targetfollow.md), [Source/Ai/player](../../Source/Ai/player.md), [Source/Ai/weapon](../../Source/Ai/weapon.md), [weaponai](../../Source/Ai/weaponai.md)
- Related Blobs: none
