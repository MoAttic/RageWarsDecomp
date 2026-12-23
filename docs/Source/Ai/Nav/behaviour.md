<!-- cakeunbake:generated, do not edit by hand -->

[Prev](attacktarget.md) | [Up](../../../Home.md) | [Next](combatinit.md)

# behaviour

Source: `Source/Ai/Nav/behaviour.c`

## Data

None.

## Functions

### Nav_RunBehaviorHandler

```c
void Nav_RunBehaviorHandler(void *aiController);
```

Runs the current behavior handler of the brain's state table and advances its handler index when it finishes.

Behavior:

- The computer player runs the current step of its behavior and moves on to the next step when that one finishes.

Parameters:

- `aiController`: AI controller whose state selects the handler table.

### Nav_ResetWheelProbeState

```c
void Nav_ResetWheelProbeState(struct WheelProbeState *player);
```

Resets the probe distance pairs, timer and level of an active wheel probe state.

Behavior:

- The ground probe of a computer player starts over with cleared distances and timer.

Parameters:

- `player`: Wheel probe state, ignored when null or inactive.

---

## Related

- Uses: [ai_behaviour_types](../../../Include/Common/ai_behaviour_types.md), [self](../../../Include/Common/self.md)
- Used By: none
- Related Blobs: none
