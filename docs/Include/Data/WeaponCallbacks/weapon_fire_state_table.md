<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Ui/type_text_event_table.md) | [Up](../../../Home.md) | [Next](../../Engine/cache.md)

# weapon_fire_state_table

Source: `Include/Data/WeaponCallbacks/weapon_fire_state_table.h`

## Data

### struct WeaponAnimationChoice

```c
struct WeaponAnimationChoice
```

One candidate of an animation choice list: Gobjinst_ChooseAvailableAnimationKind walks pairs of (animation, weight) until the animation is -1 and picks one by weight.

Behavior:

- A weapon animation choice is made among the candidates by their weights.

### struct WeaponStateEntry

```c
struct WeaponStateEntry
```

One state of a weapon fire state table. Actor_RequestActorState searches the tables for id and calls enter (offset 4); Actor_UpdateActorStateAnimation reads animation, scale, threshold and flags (offsets 16 to 28) as StateEntry callback, scale, threshold and flags. animation is an animation id or the address of a WeaponAnimationChoice list; update (offset 8) holds the per-frame callback and offset 0xC is unused.

Behavior:

- A weapon state is entered and updated through its callbacks and drives its animation, scale, threshold and flags.

### struct WeaponStateTableHeader

```c
struct WeaponStateTableHeader
```

The head of a state table: the next table to search when a state is not found, then seven words that Actor_RequestActorState and the state walkers never read (zero in every table).

Behavior:

- A weapon state that is missing from a table is searched in the next one.

### struct WeaponStateTable

```c
struct WeaponStateTable
```

A state table: its head, then the entries, which end with id -1.

Behavior:

- A weapon state is searched in the table and then in the next table when the id is not found.

## Functions

None.

---

## Related

- Uses: [types](../../types.md)
- Used By: [runtime_declarations](../../Common/runtime_declarations.md), [weapon_state_tables](../../WeaponStateTables/weapon_state_tables.md), [earlier_weapon_requirements](../../../Source/Ai/earlier_weapon_requirements.md)
- Related Blobs: none
