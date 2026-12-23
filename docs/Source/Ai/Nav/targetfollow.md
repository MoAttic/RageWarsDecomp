<!-- cakeunbake:generated, do not edit by hand -->

[Prev](route.md) | [Up](../../../Home.md) | [Next](wheel.md)

# targetfollow

Source: `Source/Ai/Nav/targetfollow.c`

## Data

None.

## Functions

### Nav_InitTargetFollowing

```c
void Nav_InitTargetFollowing(struct LevelActor *actor);
```

Resets the brain's handler index, behavior state and reset flag for target following.

Behavior:

- Following a target starts from a clean behavior state.

Parameters:

- `actor`: Level actor whose controller owns the brain.

### Nav_ResetTargetFollowStateDe

```c
void Nav_ResetTargetFollowStateDe(void *object);
```

Resets the brain's state and behavior and clears its reset word.

Behavior:

- Following a target starts over from a clean behavior state.

Parameters:

- `object`: Actor whose brain is reset.

### Nav_UpdateTargetRouteFollow

```c
void Nav_UpdateTargetRouteFollow(void *actorObject);
```

Follows the target's route node, steering along the route and running the behavior handler, or only the handler without a target.

Behavior:

- A computer player walks the route to its target and acts as it goes, and without a target it only acts.

Parameters:

- `actorObject`: Actor whose controller follows its target.

### Nav_ResetTargetFollowStateEu

```c
void Nav_ResetTargetFollowStateEu(AiTarget *pThis);
```

Resets the controller's handler index, behavior state and reset flag.

Behavior:

- Following a target starts over from a clean behavior state.

Parameters:

- `pThis`: Target whose controller is reset.

### Nav_UpdateTargetRouteFollowEu

```c
void Nav_UpdateTargetRouteFollowEu(AiTarget *pThis);
```

Follows the target's route node, steering along the route and running the behavior handler, or only the handler without a target.

Behavior:

- A computer player walks the route to its target and acts as it goes, and without a target it only acts.

Parameters:

- `pThis`: Target whose controller follows its target.

---

## Related

- Uses: [ai_behaviour_types](../../../Include/Common/ai_behaviour_types.md), [self](../../../Include/Common/self.md)
- Used By: none
- Related Blobs: none
