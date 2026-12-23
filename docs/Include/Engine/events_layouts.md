<!-- cakeunbake:generated, do not edit by hand -->

[Prev](debug_value_labels.md) | [Up](../../Home.md) | [Next](geometry_layouts.md)

# events_layouts

Source: `Include/Engine/events_layouts.h`

## Data

### struct ContactNode

```c
struct ContactNode
```

Node of the chained player list that contact effects walk.

Behavior:

- Holds the link to the next node at offset 0x16E0.

### struct DamageDefinition

```c
struct DamageDefinition
```

Definition of an actor as the damage code reads it.

Behavior:

- Holds the definition kind.

### struct DamageActor

```c
struct DamageActor
```

Actor as the damage code reads it.

Behavior:

- Holds the actor category and kind, its definition, team, flag word, property table, owner and player.

### struct ReactionDisplay

```c
struct ReactionDisplay
```

Display of a player as the hit reaction reads it.

Behavior:

- Holds the origin of the player's view at offset 0x128.

### struct ReactionPlayer

```c
struct ReactionPlayer
```

Player as the hit reaction reads it.

Behavior:

- Holds the player display and the sound base number.

### struct ReactionActor

```c
struct ReactionActor
```

Actor as the hit reaction reads it.

Behavior:

- Holds the actor category, position, definition, velocity, turn, flag word, event and effect flags, and its player.

### struct ReactionShield

```c
struct ReactionShield
```

Shield as the hit reaction reads it.

Behavior:

- Holds the impact response variant, 4 or 5, at offset 0x66.

### struct PushScale

```c
struct PushScale
```

Impulse scale of a radial push.

Behavior:

- Holds the signed impulse byte of the damage packet in a word.

## Functions

None.

---

## Related

- Uses: [vector](../Common/vector.md), [types](../types.md)
- Used By: [events](../../Source/Engine/events.md)
- Related Blobs: none
