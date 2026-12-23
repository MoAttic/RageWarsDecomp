<!-- cakeunbake:generated, do not edit by hand -->

[Prev](portal.md) | [Up](../../../Home.md) | [Next](route.md)

# reselect

Source: `Source/Ai/Nav/reselect.c`

## Data

None.

## Functions

### ReselectCloseAttack

```c
void ReselectCloseAttack(void *brainAddress);
```

Reconsiders the close attack on one in four calls by choosing a new weighted behavior.

Behavior:

- About one call in four switches the computer player to a new close attack style.

Parameters:

- `brainAddress`: AI controller whose attack behavior may change.

### Reselect_ChooseWeightedAttackBehavior

```c
s32 Reselect_ChooseWeightedAttackBehavior(WeightSource *weights);
```

Picks behavior 3, 4 or 5 at random by the three attack weights.

Behavior:

- The caller gets one of three attack styles, chosen at random with odds that follow the weights.

Parameters:

- `weights`: Weight source holding the three weights.

Returns: The chosen behavior, 3 when the weights sum to zero.

---

## Related

- Uses: [actorrec](../../../Include/Common/actorrec.md), [self](../../../Include/Common/self.md), [attack_selectweightedattackbehavior](../../../Include/Game/attack_selectweightedattackbehavior.md)
- Used By: none
- Related Blobs: none
