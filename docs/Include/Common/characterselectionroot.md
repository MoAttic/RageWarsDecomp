<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ccollisionsetup_t.md) | [Up](../../Home.md) | [Next](cheatcode.md)

# characterselectionroot

Source: `Include/Common/characterselectionroot.h`

## Data

### struct CharacterScreenCell

```c
struct CharacterScreenCell
```

No docblock yet.

Behavior:

- Holds the id of one cell on the character selection screen, padded to a word.

### struct CharacterSelectionRoot

```c
struct CharacterSelectionRoot
```

No docblock yet.

Behavior:

- Holds the root state of the character selection menu, with its screen pointer, the active panel, the current choice and the phase.

### struct PanelRecord

```c
struct PanelRecord
```

No docblock yet.

Behavior:

- Views one 0x4C8-byte menu panel record, exposing its mode and its target flag.

### struct CharacterVariantSelectionEntry

```c
struct CharacterVariantSelectionEntry
```

No docblock yet.

Behavior:

- Views one 0x4C8-byte character variant selection entry, exposing its target and active fields.

### struct CharacterData_t

```c
struct CharacterData_t
```

No docblock yet.

Behavior:

- Holds the preview data of one character slot, with its id, a second value word and per player scale, Y rotation, position and flags.

### struct RosterSlot

```c
struct RosterSlot
```

No docblock yet.

Behavior:

- Views one match roster slot, exposing whether it is active, its player, kind and variant, and whether a bot fills it.

### struct StateMenuCancelCharacterConfirmation

```c
struct StateMenuCancelCharacterConfirmation
```

No docblock yet.

Behavior:

- Views the menu state used while the cancel character confirmation prompt is open, exposing its confirmation state word.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [types](../types.md)
- Used By: [achieve_match_setup](../Achieve/achieve_match_setup.md), [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [shared_particleinstance](shared_particleinstance.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md)
- Related Blobs: none
