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

Resets the brain's behavior state and rolls a random timer and strafe pattern for a pursuit.

Behavior:

- A new pursuit starts with a random timer and strafe pattern, so each chase moves a little differently.

Parameters:

- `actor`: Actor whose brain is reset.

### Nav_InitRangedCombat

```c
void Nav_InitRangedCombat(CloseAttackActor *actor);
```

Resets the brain's behavior state and rolls a timer, pattern and distance for ranged combat.

Behavior:

- Ranged combat starts with a random timer, pattern and distance, so each fight plays out a little differently.

Parameters:

- `actor`: Actor whose brain is reset.

### Nav_InitCloseCombat

```c
void Nav_InitCloseCombat(CloseAttackActor *actor);
```

Rolls a timer, pattern and distance and resets the behavior state for close combat.

Behavior:

- Close combat starts with a random timer, pattern and distance, so each fight plays out a little differently.

Parameters:

- `actor`: Actor whose brain is reset.

### Nav_InitVisiblePursuit

```c
void Nav_InitVisiblePursuit(CloseAttackActor *actor);
```

Resets the brain's behavior state and rolls a random timer and pattern for a visible pursuit.

Behavior:

- A new pursuit of a visible target starts with a random timer and pattern.

Parameters:

- `actor`: Actor whose brain is reset.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
