<!-- cakeunbake:generated, do not edit by hand -->

[Prev](behaviour.md) | [Up](../../../Home.md) | [Next](patrol.md)

# combatinit

Source: `Source/Ai/Nav/combatinit.c`

## Data

None.

## Functions

### Nav_InitPursuitStrafe

```c
void Nav_InitPursuitStrafe(CloseAttackActor *actor);
```

Enter routine of the pursuit state (DE build).

Behavior:

- Zeroes the handler index, calls Scaled_ResetBehaviorState, then rolls timer (12 to 15) and strafe pattern (0 or 1).

Parameters:

- `actor`: Player whose AI controller is reset.

### Nav_InitRangedCombat

```c
void Nav_InitRangedCombat(CloseAttackActor *actor);
```

Enter routine of ranged combat (DE build).

Behavior:

- Zeroes the handler index, calls Scaled_ResetBehaviorState, rolls timer (12 to 15), pattern (0 or 1) and squared preferred distance (360000 to 609999), sets fireTimer to -1 and clears frames and visible.

Parameters:

- `actor`: Player whose AI controller is reset.

### Nav_InitCloseCombat

```c
void Nav_InitCloseCombat(CloseAttackActor *actor);
```

Enter routine of close combat (DE build).

Behavior:

- Zeroes the handler index, rolls timer (2 to 5), pattern (0 or 1) and squared preferred distance (10000 to 42399), calls Scaled_ResetBehaviorState, clears frames and visible and sets fireTimer to -1.

Parameters:

- `actor`: Player whose AI controller is reset.

### Nav_InitVisiblePursuit

```c
void Nav_InitVisiblePursuit(CloseAttackActor *actor);
```

Enter routine of the visible target pursuit state (DE build).

Behavior:

- Zeroes the handler index, calls Scaled_ResetBehaviorState, then rolls timer (12 to 15) and strafe pattern (0 or 1).

Parameters:

- `actor`: Player whose AI controller is reset.

---

## Related

- Uses: [self](../../../Include/Common/self.md)
- Used By: none
- Related Blobs: none
