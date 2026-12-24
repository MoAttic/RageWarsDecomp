<!-- cakeunbake:generated, do not edit by hand -->

[Prev](hud_effects.md) | [Up](../../Home.md) | [Next](label.md)

# integerstate2c

Source: `Include/Common/integerstate2c.h`

## Data

### struct Shared_Arg0

```c
struct Shared_Arg0
```

The navigation graph as object linking sees it.

Behavior:

- Linking MUST visit every search node of the graph.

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

A level actor as object linking sees it.

Behavior:

- Linking MUST match the actor type or model against the point.

### struct AiCharacterDefinition

```c
struct AiCharacterDefinition
```

A character definition as the computer player reads it.

Behavior:

- Difficulty scaling MUST start from these character values.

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

- Uses: [actor_definition](actor_definition.md), [ai_behaviour_types](ai_behaviour_types.md), [aiprofile](aiprofile.md), [navigation_graph](navigation_graph.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [Source/Ai/Nav/player](../../Source/Ai/Nav/player.md), [playerai](../../Source/Ai/playerai.md)
- Related Blobs: none
