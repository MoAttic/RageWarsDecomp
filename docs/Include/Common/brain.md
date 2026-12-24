<!-- cakeunbake:generated, do not edit by hand -->

[Prev](box_contact.md) | [Up](../../Home.md) | [Next](breakable_hits.md)

# brain

Source: `Include/Common/brain.h`

## Data

### struct NavigationStage

```c
struct NavigationStage
```

One leg of a navigation route: its two nodes and the score computed for it.

Behavior:

- Route splicing MUST read a stage only after it has been scored.

### struct Brain

```c
struct Brain
```

Pointer hazard: Several words hold a different meaning per update; a reader MUST use the member of its own phase.

State of one computer player: route, goals, target, wheel probe, combat timers and ballistic solver.

Behavior:

- Frame, pursuit, combat and aiming updates MUST share this one record per computer player.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [types](../types.md)
- Used By: [actorrec](actorrec.md), [ai_behaviour_types](ai_behaviour_types.md), [route_chase_records](route_chase_records.md), [self](self.md), [weaponselect](../Game/weaponselect.md)
- Related Blobs: none
