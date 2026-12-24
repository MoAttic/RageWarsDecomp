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

Runs one step of the handler sequence of the controller's current behavior state.

Behavior:

- Resets a state of 14 or more to 0, calls the handler at handlerIndex (wrapping at the null entry), advances the index when it returns nonzero, and zeroes the index if the handler changed the state.

Parameters:

- `aiController`: AI controller to run.

Note: The US build reads the sequences from k_playerNavDirectionAndHandlerTable, other builds from g_aiCharacterBehaviorTables.

### Nav_ResetWheelProbeState

```c
void Nav_ResetWheelProbeState(struct WheelProbeState *player);
```

Restores the surroundings probe data of a computer player to its initial values.

Behavior:

- When the state is non-null and active, sets all 8 entries of `reach` and `clearance` to g_behaviorInitialPlayerDistance, clears `wheelRay`, sets `wheelReady` to 1 and `wheelLength` to g_behaviorInitialPlayerLevel.

Parameters:

- `player`: AI controller viewed as wheel probe state; may be null.

---

## Related

- Uses: [ai_behaviour_types](../../../Include/Common/ai_behaviour_types.md), [self](../../../Include/Common/self.md)
- Used By: none
- Related Blobs: none
