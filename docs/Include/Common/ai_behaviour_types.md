<!-- cakeunbake:generated, do not edit by hand -->

[Prev](actorresourceheader.md) | [Up](../../Home.md) | [Next](aiprofile.md)

# ai_behaviour_types

Source: `Include/Common/ai_behaviour_types.h`

## Data

### struct Behaviour

```c
struct Behaviour
```

Behaviour a computer player is running: the leading words of its behaviour table entry.

Behavior:

- Brain.behaviour points here; the frame update calls update when its address is nonzero.

### struct AiTarget

```c
struct AiTarget
```

Candidate target of a computer player, laid over the record of a player.

Behavior:

- Target selection reads record.pos, tests record.actorParts[0].flags (0x300000 marks a player that may be targeted) and follows record.linkedPlayer to the player record.

### struct AiBehaviourEntry

```c
struct AiBehaviourEntry
```

One entry of an AI behaviour table.

Behavior:

- Scaled_SetBehaviourState selects the entry whose id matches; an id of -1 ends the entry list.

### struct AiBehaviourTable

```c
struct AiBehaviourTable
```

Linked table of AI behaviours or weapon animations.

Behavior:

- Behaviour lookup walks entries and then next; weapon model changes read defaultAnimation.

### struct AiController

```c
struct AiController
```

State of one computer controlled player: route, targets, wheel rays, aim solver and action timers.

Behavior:

- Navigation, targeting and aiming updates share this record; it is the storage that Brain names.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [brain](brain.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [rom_callback_word](../Data/rom_callback_word.md), [types](../types.md)
- Used By: [farthest](../Ai/Nav/farthest.md), [integerstate2c](integerstate2c.md), [route_chase_records](route_chase_records.md), [attack](../../Source/Ai/Nav/attack.md), [behaviour](../../Source/Ai/Nav/behaviour.md), [targetfollow](../../Source/Ai/Nav/targetfollow.md), [Source/Ai/player](../../Source/Ai/player.md), [Source/Ai/weapon](../../Source/Ai/weapon.md), [weaponai](../../Source/Ai/weaponai.md)
- Related Blobs: none
