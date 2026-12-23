<!-- cakeunbake:generated, do not edit by hand -->

[Prev](actor.md) | [Up](../../../Home.md) | [Next](attacktarget.md)

# attack

Source: `Source/Ai/Nav/attack.c`

## Data

None.

## Functions

### UpdateCloseAttack

```c
s32 UpdateCloseAttack(void *brainAddress);
```

Reselects the close attack while in states 3 to 5, otherwise selects a weighted attack behavior, when the brain has a target.

Behavior:

- A computer player with a target rethinks its close attack while fighting up close, and otherwise picks one.

Parameters:

- `brainAddress`: AI controller to update.

Returns: Always 1.

### Attack_SelectWeightedAttackBehavior

```c
void Attack_SelectWeightedAttackBehavior(void *brainAddress);
```

Chooses a weighted attack behavior from the actor's attack definition and sets it as the brain's behavior.

Behavior:

- A computer player picks a random attack style, favoring the styles its character weights higher.

Parameters:

- `brainAddress`: AI controller whose actor definition holds the weights.

---

## Related

- Uses: [ai_behaviour_types](../../../Include/Common/ai_behaviour_types.md), [attack_selectweightedattackbehavior](../../../Include/Game/attack_selectweightedattackbehavior.md)
- Used By: none
- Related Blobs: none
