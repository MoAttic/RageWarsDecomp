<!-- cakeunbake:generated, do not edit by hand -->

[Prev](lldivresult.md) | [Up](../../Home.md) | [Next](localdecoderange.md)

# loadout

Source: `Include/Common/loadout.h`

## Data

### struct Loadout

```c
struct Loadout
```

No docblock yet.

Behavior:

- Describes a weapon loadout and exposes the per-weapon ammo capacity table at offset 0x108.

### struct PlayerWeaponsGetAmmoCapacity

```c
struct PlayerWeaponsGetAmmoCapacity
```

No docblock yet.

Behavior:

- Player view used when looking up ammo capacity, exposing the loadout pointer, character index and bot flag.

### struct Entry190

```c
struct Entry190
```

No docblock yet.

Behavior:

- Table entry of 0x190 bytes whose first word holds an integer value and whose remainder is opaque.

### struct PlayerViewRenderListNode

```c
struct PlayerViewRenderListNode
```

No docblock yet.

Behavior:

- Linked list node for a player view, carrying the model kind, the view pointer and the next node.

### struct PlayerHealthDefinitionView

```c
struct PlayerHealthDefinitionView
```

No docblock yet.

Behavior:

- Player view exposing the health definition pointer, player index, options pointer and computer controlled flag.

### struct PlayerSequenceFadeView

```c
struct PlayerSequenceFadeView
```

No docblock yet.

Behavior:

- Player view exposing the sequence fade value at offset 0x840 and its override flag.

### struct PlayerViewListNode

```c
struct PlayerViewListNode
```

No docblock yet.

Behavior:

- Linked list node for a player, carrying the view pointer and the next node pointer.

### struct Node_Weapons_EndRound

```c
struct Node_Weapons_EndRound
```

No docblock yet.

Behavior:

- Linked list node of a player used at round end, holding the weapon state pointer and the round end timer.

### struct IntegerStateD4

```c
struct IntegerStateD4
```

No docblock yet.

Behavior:

- State block whose word at offset 0xD0 is cleared to reset an integer value.

### struct PlayerTimeScaleListNode

```c
struct PlayerTimeScaleListNode
```

No docblock yet.

Behavior:

- Linked list node of a player holding its time scale factor at offset 0x670 and the next node pointer.

### struct TrackedRecordValueView

```c
struct TrackedRecordValueView
```

No docblock yet.

Behavior:

- Record view exposing a tracked integer value at offset 0x4 and its repeated copy at offset 0xB4.

### struct GlobalState

```c
struct GlobalState
```

No docblock yet.

Behavior:

- Global weapon state holding the primary and alternate fire modes and the restriction flags.

### struct PlayerPositionListNode

```c
struct PlayerPositionListNode
```

No docblock yet.

Behavior:

- Linked list node of a player holding its X, Y and Z position and the next node pointer.

## Functions

None.

---

## Related

- Uses: [active](active.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md)
- Related Blobs: none
