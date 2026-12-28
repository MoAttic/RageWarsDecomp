<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gameplay_movement.md) | [Up](../../Home.md) | [Next](gameplay_sound_table.md)

# gameplay_reactions

Source: `Include/Common/gameplay_reactions.h`

## Data

### struct CDamageInfo_t

```c
struct CDamageInfo_t (typedef CDamageInfo)
```

Damage request handed to a damage hook.

Behavior:

- Damage events fill it and the victim hook reads the target, hits, radius, flags and shield.

### struct Shared_ReactionObjectKind

```c
struct Shared_ReactionObjectKind
```

Leading bytes of a level actor that classify it.

Behavior:

- Damage code reads category (1 player, 2 effect) and the type of the actor.

### struct Shared_ReactionActor

```c
struct Shared_ReactionActor
```

Level actor as seen by damage and reaction code.

Behavior:

- Damage events read its kind, position, heading, height and owner, and store health and flags.

### struct Shared_ReactionPlayer

```c
struct Shared_ReactionPlayer
```

Player record as seen by damage and reaction code.

Behavior:

- Damage and kill handling reads and updates health, timers, kill history and messages.

### struct Shared_ReactionFlags

```c
struct Shared_ReactionFlags
```

Attributes of a level model record.

Behavior:

- Sky effects read height, flags and mask; damage code reads flags52.

## Functions

None.

---

## Related

- Uses: [player_settings](player_settings.md), [runtime_declarations](runtime_declarations.md), [vector](vector.md), [shared_reactioninteraction](../Render/shared_reactioninteraction.md), [types](../types.md)
- Used By: [playerai_playerai](../Ai/Playerai/playerai_playerai.md), [playerai](../../Source/Ai/playerai.md)
- Related Blobs: none
