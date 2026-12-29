<!-- cakeunbake:generated, do not edit by hand -->

[Prev](channel_set.md) | [Up](../../Home.md) | [Next](cheatcode.md)

# characterselectionroot

Source: `Include/Common/characterselectionroot.h`

## Data

### struct CharacterScreenCell

```c
struct CharacterScreenCell
```

The id of one cell on the character selection screen, padded to a word.

Behavior:

- Holds the widget id that the selection screen looks up for one cell.

### struct CharacterVariantSelectionEntry

```c
struct CharacterVariantSelectionEntry
```

The character selection screen state viewed at one player stride of 0x4C8 bytes.

Behavior:

- Lets handlers indexed by player read that player's preview model kind, state and model.

### struct CharacterData_t

```c
struct CharacterData_t
```

Preview data of one character slot, with its id, a second value word and per player scale, Y rotation, position and flags.

Behavior:

- Describes how the preview of one character is placed for each player.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [shared_particleinstance](shared_particleinstance.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [match_qualifies](../../Source/Achieve/match_qualifies.md), [Source/Achieve/results](../../Source/Achieve/results.md), [playerai](../../Source/Ai/playerai.md), [Source/Engine/scene](../../Source/Engine/scene.md), [achievement](../../Source/Frontend/achievement.md)
- Related Blobs: none
