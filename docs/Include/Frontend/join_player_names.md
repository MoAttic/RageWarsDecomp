<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game_options_labels.md) | [Up](../../Home.md) | [Next](layout.md)

# join_player_names

Source: `Include/Frontend/join_player_names.h`

## Data

### struct JoinNameEntry

```c
struct JoinNameEntry
```

One join screen name entry pointing at the list of name strings for a team.

Behavior:

- Lets the join screen pick the team name text for a slot, one string per language in the PAL builds.

## Functions

### joinName15

```c
static inline u8 *joinName15(void);
```

Returns the name text of join slot 15, localized by language in the PAL builds.

Returns: The name text.

### joinName16

```c
static inline u8 *joinName16(void);
```

Returns the name text of join slot 16, localized by language in the PAL builds.

Returns: The name text.

### joinTeamName

```c
static inline u8 *joinTeamName(s32 index);
```

Returns the name of a join team entry, picked by language in the PAL builds.

Parameters:

- `index`: Join team entry index.

Returns: The team name text.

---

## Related

- Uses: [character_preview](../Data/CharacterPreview/character_preview.md), [types](../types.md)
- Used By: [frontend_address_symbols](frontend_address_symbols.md)
- Related Blobs: none
