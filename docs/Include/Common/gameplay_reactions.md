<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gameplay_reaction_rules.md) | [Up](../../Home.md) | [Next](gameplay_round_rules.md)

# gameplay_reactions

Source: `Include/Common/gameplay_reactions.h`

## Data

### struct CDamageInfo_t

```c
struct CDamageInfo_t (typedef CDamageInfo)
```

No docblock yet.

Behavior:

- Damage request describing the target actor, hit count, damage radius, flags and the shield node involved.

### struct Shared_ReactionObjectKind

```c
struct Shared_ReactionObjectKind
```

No docblock yet.

Behavior:

- Object classification pair holding the category byte and the type half word of an actor.

### struct Shared_ReactionActor

```c
struct Shared_ReactionActor
```

No docblock yet.

Behavior:

- Actor view used for reaction selection, holding its object kind, position, heading, height, team, flags, owner, health and player link.

### struct Shared_ReactionPlayer

```c
struct Shared_ReactionPlayer
```

No docblock yet.

Behavior:

- Player view used for reactions, holding position, damage state, health, kill history, last killer, reaction timers, message slots and bot record link.

### struct Shared_ReactionFlags

```c
struct Shared_ReactionFlags
```

No docblock yet.

Behavior:

- Partial view of a reaction record exposing its height, flag words and the mask of enabled effect objects.

### struct Shared_ReactionPlayerIndex

```c
struct Shared_ReactionPlayerIndex
```

No docblock yet.

Behavior:

- Partial view of a player that exposes the profile index used to look up its statistics.

### struct Shared_ReactionStatistics

```c
struct Shared_ReactionStatistics
```

No docblock yet.

Behavior:

- Per player match statistics holding deaths, score, special and normal kill and death counts, name, human flag and team.

### struct Shared_ReactionPlayerRecord

```c
struct Shared_ReactionPlayerRecord
```

No docblock yet.

Behavior:

- Bot record holding the search node key, the attacker memory countdown and a pointer to the last attacker.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [vector](vector.md), [shared_reactioninteraction](../Render/shared_reactioninteraction.md), [types](../types.md)
- Used By: [playerai_playerai](../Ai/Playerai/playerai_playerai.md), [playerai](../../Source/Ai/playerai.md)
- Related Blobs: none
