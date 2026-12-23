<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cteamselect_layouts.md) | [Up](../../Home.md) | [Next](nav_behavior_callback_rows.md)

# early_movement

Source: `Include/Ai/early_movement.h`

## Data

### struct EarlyMovementTargets

```c
struct EarlyMovementTargets
```

The three code and data targets of an early movement state row.

Behavior:

- A movement state runs its enter and update routines and uses its collision table through these pointers.

### struct EarlyMovementSettings

```c
struct EarlyMovementSettings
```

The flags, animation and mode of an early movement state row.

Behavior:

- A movement state plays its animation and behaves by its flags and mode through these values.

### struct EarlyMovementRow

```c
struct EarlyMovementRow
```

One row of the early player movement state table.

Behavior:

- Each movement state of an early build has one row that names what it runs and how it behaves.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [early_actor_states](../../Source/Ai/early_actor_states.md)
- Related Blobs: none
