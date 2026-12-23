<!-- cakeunbake:generated, do not edit by hand -->

[Prev](combatinit.md) | [Up](../../../Home.md) | [Next](player.md)

# patrol

Source: `Source/Ai/Nav/patrol.c`

## Data

None.

## Functions

### Nav_UpdatePatrolRoute

```c
void Nav_UpdatePatrolRoute(PatrolActor *actor);
```

Follows the bot's patrol route: advances the route position on arrival, picks the next goal node and runs steering and the behavior handler.

Behavior:

- A patrolling bot walks its route, picks the next goal node on arrival and keeps steering and acting along the way.

Parameters:

- `actor`: Patrol actor whose bot state is updated.

### Nav_ResetPatrolRouteSelection

```c
void Nav_ResetPatrolRouteSelection(RouteChaseActor *actor);
```

Clears the bot's close attack state and resets its patrol route selection.

Behavior:

- The bot forgets its close attack and its patrol route choice, so it picks fresh ones.

Parameters:

- `actor`: Route chase actor whose bot is reset.

---

## Related

- Uses: [Include/Ai/Nav/Patrol/patrol](../../../Include/Ai/Nav/Patrol/patrol.md), [shared_pickupgoalnode](../../../Include/Ai/shared_pickupgoalnode.md), [route_chase_records](../../../Include/Common/route_chase_records.md), [self](../../../Include/Common/self.md)
- Used By: none
- Related Blobs: none
