<!-- cakeunbake:generated, do not edit by hand -->

[Prev](attack.md) | [Up](../../../Home.md) | [Next](behaviour.md)

# attacktarget

Source: `Source/Ai/Nav/attacktarget.c`

## Data

None.

## Functions

### Nav_CollectEnemyTargets

```c
s32 Nav_CollectEnemyTargets(AiController *brain);
```

Fills the brain's candidate list with every other living enemy player, with its distance and attack acceptance.

Behavior:

- A computer player lists every living enemy with its distance and whether it may be attacked.

Parameters:

- `brain`: AI controller whose candidate arrays are filled.

Returns: Always 1.

### Nav_EvaluateAttackTarget

```c
s32 Nav_EvaluateAttackTarget(AiController *brain, s32 index);
```

Scores one attack candidate against distance cutoffs by the angle off the heading and decides whether to accept it.

Behavior:

- A candidate is accepted or rejected by its distance and how far off the heading it lies.

Parameters:

- `brain`: AI controller that owns the candidate list.
- `index`: Index of the candidate to evaluate.

Returns: 1 when the candidate is accepted, otherwise 0.

---

## Related

- Uses: [shared_pickupgoalnode](../../../Include/Ai/shared_pickupgoalnode.md)
- Used By: none
- Related Blobs: none
