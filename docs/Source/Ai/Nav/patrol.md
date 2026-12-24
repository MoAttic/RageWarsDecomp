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

Per frame update that patrols a level route, or wanders random nodes when the level has none.

Behavior:

- Starts on route 0 (or -2 for random). Within g_patrolGoalArrivalDistance of the goal node advances the route position, wrapping, then takes the node nearest the next route point or a random node. Follows the route, runs a handler step and steers.

Parameters:

- `actor`: Actor whose player holds the patrol bot.

### Nav_ResetPatrolRouteSelection

```c
void Nav_ResetPatrolRouteSelection(RouteChaseActor *actor);
```

Enter routine of the patrol state.

Behavior:

- Zeroes the handler index (0x220) and sets the patrol route (0x224) to -1, so the next update chooses a route again.

Parameters:

- `actor`: Actor whose player holds the patrol bot.

---

## Related

- Uses: [Include/Ai/Nav/Patrol/patrol](../../../Include/Ai/Nav/Patrol/patrol.md), [shared_pickupgoalnode](../../../Include/Ai/shared_pickupgoalnode.md), [route_chase_records](../../../Include/Common/route_chase_records.md), [self](../../../Include/Common/self.md)
- Used By: none
- Related Blobs: none
