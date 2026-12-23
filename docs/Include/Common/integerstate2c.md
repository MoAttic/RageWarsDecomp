<!-- cakeunbake:generated, do not edit by hand -->

[Prev](hud_effects.md) | [Up](../../Home.md) | [Next](label.md)

# integerstate2c

Source: `Include/Common/integerstate2c.h`

## Data

### struct CountedEffectActionConfig

```c
struct CountedEffectActionConfig
```

No docblock yet.

Behavior:

- Tuning values of the counted effect action, giving the base and spread of the first and second wait times.

### struct CountedEffectActionState

```c
struct CountedEffectActionState
```

No docblock yet.

Behavior:

- Controller state read by the counted effect action, holding the target view, effect count shortfall flag, action flag frames, phase countdown and wait timer.

### struct Shared_Node

```c
struct Shared_Node
```

No docblock yet.

Behavior:

- Navigation search node holding a node key, the next node link and the actor linked to the node.

### struct Shared_Arg0

```c
struct Shared_Arg0
```

No docblock yet.

Behavior:

- Navigation data header holding the point storage pointer and the list of search nodes.

### struct NavigationRawByteStorage

```c
struct NavigationRawByteStorage
```

No docblock yet.

Behavior:

- Raw byte window onto navigation data, accessed by indexing past its single declared byte.

### struct Shared_WeaponSlot

```c
struct Shared_WeaponSlot
```

No docblock yet.

Behavior:

- Weapon slot view holding a position byte, the model blend pointer and the object identifier.

### struct AiCharacterDefinition

```c
struct AiCharacterDefinition
```

No docblock yet.

Behavior:

- AI character definition holding aggression, engagement, attack range and character setting scales plus the starting loadout item identifiers.

### struct AiConfig

```c
struct AiConfig
```

No docblock yet.

Behavior:

- AI action timing configuration with base and spread values for primary and alternate delays, durations, countdown and meter cooldown, plus pulse chance and meter threshold.

## Functions

None.

---

## Related

- Uses: [ai_behaviour_types](ai_behaviour_types.md), [aiprofile](aiprofile.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [Source/Ai/Nav/player](../../Source/Ai/Nav/player.md), [playerai](../../Source/Ai/playerai.md)
- Related Blobs: none
