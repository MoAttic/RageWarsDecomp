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

Rebuilds the computer player's list of living enemies.

Behavior:

- Clears the ten candidate slots, then for each of 8 player indices adds every other player with health above 0 (and another team in team play), with its distance and Nav_EvaluateAttackTarget verdict, and sets candidateCount.

Parameters:

- `brain`: AI controller whose candidate arrays are written.

Returns: Always 1.

### Nav_EvaluateAttackTarget

```c
s32 Nav_EvaluateAttackTarget(AiController *brain, s32 index);
```

Decides whether a candidate enemy may be attacked and weights its distance.

Behavior:

- Rejects reaction flag 0x20. Range limit depends on bearing (1536, 921.6 or 512 times attack range), and needs a route relation. A recent attacker (attackedTimer over 450) may be accepted at twice the front limit. Scales candidateDistances[index] by angle, frag tag bonus, human target and aggression.

Parameters:

- `brain`: AI controller owning the candidate list.
- `index`: Candidate slot, 0 to 9, holding a player.

Returns: 1 when accepted, otherwise 0.

---

## Related

- Uses: [shared_pickupgoalnode](../../../Include/Ai/shared_pickupgoalnode.md)
- Used By: none
- Related Blobs: none
