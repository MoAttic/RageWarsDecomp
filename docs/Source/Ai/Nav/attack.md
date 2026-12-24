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

Rethinks the combat style of a computer player that has a target.

Behavior:

- In states 3 to 5 calls ReselectCloseAttack (changes one time in four); in other states calls Attack_SelectWeightedAttackBehavior. Does nothing without a target.

Parameters:

- `brainAddress`: AI controller to update.

Returns: Always 1.

### Attack_SelectWeightedAttackBehavior

```c
void Attack_SelectWeightedAttackBehavior(void *brainAddress);
```

Switches the computer player into a combat state drawn from its character's weights.

Behavior:

- Calls Reselect_ChooseWeightedAttackBehavior on the definition weights, stores the result as the combat state and applies it with Scaled_SetBehaviourState.

Parameters:

- `brainAddress`: AI controller to update.

---

## Related

- Uses: [ai_behaviour_types](../../../Include/Common/ai_behaviour_types.md), [attack_selectweightedattackbehavior](../../../Include/Game/attack_selectweightedattackbehavior.md)
- Used By: none
- Related Blobs: none
