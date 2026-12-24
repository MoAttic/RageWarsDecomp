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

Now and then changes which combat style the computer player is using.

Behavior:

- With one chance in four, picks state 3, 4 or 5 from the character's weights, stores it as the combat state and switches to it with Scaled_SetBehaviourState.

Parameters:

- `brainAddress`: AI controller to update.

### Reselect_ChooseWeightedAttackBehavior

```c
s32 Reselect_ChooseWeightedAttackBehavior(WeightSource *weights);
```

Draws one of the three combat behavior states according to a character's weights.

Behavior:

- Draws from 1 to the sum of the weights using Graphu64_NextRandom. Writes nothing else.

Parameters:

- `weights`: Three weights, truncated to integers: first for state 5, second for 4, third for 3.

Returns: 3, 4 or 5; 3 when the weights sum to zero.

---

## Related

- Uses: [actorrec](../../../Include/Common/actorrec.md), [self](../../../Include/Common/self.md), [attack_selectweightedattackbehavior](../../../Include/Game/attack_selectweightedattackbehavior.md)
- Used By: none
- Related Blobs: none
