<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Camera/fade_and_color_blend_views.md) | [Up](../../Home.md) | [Next](actor_definition.md)

# active

Source: `Include/Common/active.h`

## Data

### struct PlayerNameProfileRecord

```c
struct PlayerNameProfileRecord
```

No docblock yet.

Behavior:

- Saved record of one player name together with its five profile bytes.

### struct Active

```c
struct Active
```

No docblock yet.

Behavior:

- Per save slot match settings. Holds whether finishing the level is recorded, plus score, limit, other and time options.

### struct MatchPlayerStatus

```c
struct MatchPlayerStatus
```

No docblock yet.

Behavior:

- Per player match status. Holds the joined flag, profile bytes, name, computer and team assignment, lives and score.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [loadout](loadout.md), [match_settings](match_settings.md), [archivedata](../Frontend/archivedata.md), [Include/Frontend/frontend](../Frontend/frontend.md)
- Related Blobs: none
