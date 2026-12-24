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

Enter routine of the target following state (builds other than DE and EU).

Behavior:

- Zeroes handlerIndex, calls Scaled_ResetBehaviorState and then clears behaviorResetFlag.

Parameters:

- `actor`: Level actor view of the player whose AI controller is reset.

### Nav_ResetTargetFollowStateDe

```c
void Nav_ResetTargetFollowStateDe(void *object);
```

DE build of the enter routine of the target following state.

Behavior:

- Zeroes the handler index (0x220), calls Scaled_ResetBehaviorState and clears behaviorResetFlag (0x2FC).

Parameters:

- `object`: Player whose AI controller is reset.

### Nav_UpdateTargetRouteFollow

```c
void Nav_UpdateTargetRouteFollow(void *actorObject);
```

Per frame update that follows the target through the navigation graph (all versions except EU).

Behavior:

- Without a target only runs a handler step. Else records the target's current node as the destination (fallback), follows the route, runs a handler step and steers.

Parameters:

- `actorObject`: Player view whose AI controller is updated.

### Nav_ResetTargetFollowStateEu

```c
void Nav_ResetTargetFollowStateEu(AiTarget *pThis);
```

EU build of the enter routine of the target following state.

Behavior:

- Zeroes handlerIndex, calls Scaled_ResetBehaviorState and then clears behaviorResetFlag.

Parameters:

- `pThis`: Player view whose AI controller is reset.

### Nav_UpdateTargetRouteFollowEu

```c
void Nav_UpdateTargetRouteFollowEu(AiTarget *pThis);
```

EU build of the per frame update that follows the target through the navigation graph.

Behavior:

- Without a target only runs a handler step. Else records the target's current node as the destination (fallback), follows the route, runs a handler step and steers.

Parameters:

- `pThis`: Player view whose AI controller is updated.

---

## Related

- Uses: [ai_behaviour_types](../../../Include/Common/ai_behaviour_types.md), [self](../../../Include/Common/self.md)
- Used By: none
- Related Blobs: none
