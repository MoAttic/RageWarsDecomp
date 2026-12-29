<!-- cakeunbake:generated, do not edit by hand -->

[Prev](patrol.md) | [Up](../../../Home.md) | [Next](portal.md)

# player

Source: `Source/Ai/Nav/player.c`

## Data

None.

## Functions

### Nav_ResetPlayerState

```c
void Nav_ResetPlayerState(s32 *state);
```

Puts a computer player's controller into its starting state, with no route, goals or targets.

Behavior:

- Sets `currentNode`, `previousNode`, `node`, `recentNodes`, `pickupGoal`, `routeState`, `patrolRoute`, `fireTimer` and `previousPortalLink` to -1; sets `destination` to 11, `searchEnabled` to 1 and `stage` to 0xFFFF; zeroes the goal tables, target, tracking and combat timer words. Installs g_playerDefaultBehaviorTable, selects behavior state 2 (running its enter callback), then calls Nav_ResetWheelProbeState, Scaled_ResetBehaviorState and Scaled_ClearAuxiliaryBehaviorState.

Parameters:

- `state`: Controller to reset, addressed through the Brain layout. state MUST NOT be NULL and its player word MUST already be set.

### Nav_UpdateComputerPlayerStatus

```c
void Nav_UpdateComputerPlayerStatus(Brain *brain);
```

Pointer hazard: brain->behaviour is dereferenced without a NULL check.

Runs the per-frame upkeep of a computer player: aim, behavior update, cooldown, tutorial health meter and stall recovery.

Behavior:

- Does nothing when player->computer is 0. Copies currentNode into previousNode when previousNode is -1, calls Scaled_UpdateTargetPitch and the behavior's update callback, and counts a positive cooldown down. For a displayed player with g_gameSettings.counters.enabled set it updates a health bar: percent of 400 for characters 11 and 12, 300 for 13 and 14, else Player_GetMaxHealth; character 14's percent is folded into thirds by m_nTalsetLives. Character 11 also updates the shield bar and m_nBastilleTimer, clearing its input and fire words while the timer runs, then restores the shield to 100 and sets player state 2. While pose is 18 it increments resetState and calls Scaled_HandlePlayerTimeout.

Parameters:

- `brain`: Controller of the player. brain, its player and its behaviour pointer MUST be valid.

### Nav_SteerAlongRoute

```c
void Nav_SteerAlongRoute(AiController *controller);
```

Original bug: The link index is tested with link > 0, so link 0 is treated as no link.

Pointer hazard: The search node from Portal_FindSearchNode and its platform are used without NULL checks.

Follows the queued route: sets the destination, works through jump and platform links and advances the queue on arrival.

Behavior:

- Sets routeComplete and returns when mode or queue[0] is -1. Otherwise clears the link and hold flags, sets airPitchNode from point attributes 0x300000 and looks up the link into queue[0]. A kind 4 link sets kindFourLinkActive. A kind 8 link sets jumpLinkActive and steps linkTraversalPhase: walk to the current point, turn to the next point, wait, set actionFlags 0x10, and press again on movement flags 0x2000 or 0x1000. A kind 5 link walks to the current point, boards the node's platform (actionFlags 0x10), rides it and leaves when it is near the node endpoint, using holdMovement to wait. Within reach of queue[0] while it is the current point it pops the queue. The destination becomes queue[0]'s position, or home for point flag 2.

Parameters:

- `controller`: Controller to drive. controller and its player MUST be valid.

### navigationTurnLeft

```c
static __inline__ void navigationTurnLeft(CVector3 *direction);
```

Rotates a horizontal direction a quarter turn in place, the counterpart of navigationTurnRight.

Behavior:

- Maps (x, z) to (-z, x) and sets y to 0.

Parameters:

- `direction`: Direction rotated in place.

### navigationTurnRight

```c
static __inline__ void navigationTurnRight(CVector3 *direction);
```

Rotates a horizontal direction a quarter turn in place, the counterpart of navigationTurnLeft.

Behavior:

- Maps (x, z) to (z, -x) and sets y to 0.

Parameters:

- `direction`: Direction rotated in place.

### Nav_UpdatePlayerSteering

```c
void Nav_UpdatePlayerSteering(AiController *controller);
```

Pointer hazard: controller->current indexes the point table without a check against -1.

Turns the player toward the route destination and sets its forward and strafe inputs.

Behavior:

- Does nothing when routeComplete is set. Without movement flag 0x1000 it calls Nav_SteerTowardPoint, sets forward from the facing against the direction to the destination and strafe from a correction along the perpendicular of the current-point-to-destination line. With flag 0x1000 it steers and sets forward only beyond g_playerSteeringFallDistance and within the fall aim angles. With flag 0x2000 or 0x1000 on an airPitchNode it pitches toward the destination and overrides forward. Pose 15 sets forward by whether the player is above the destination. holdMovement zeroes forward and strafe.

Parameters:

- `controller`: Controller to drive. controller and its player MUST be valid.

### Nav_UpdateTargetSteering

```c
void Nav_UpdateTargetSteering(AiController *controller);
```

Pointer hazard: controller->current indexes the point table without a check against -1.

Moves along the route while facing the target, and runs the attack behavior.

Behavior:

- With a target and no jump link, kind 4 link or link phase active it turns toward the target's player and calls Portal_DispatchActorBehavior; otherwise it turns toward the destination. Unless routeComplete is set, it then sets forward and strafe by projecting the normalized, line-corrected direction to the destination onto the facing axes. Movement flag 0x1000 instead steers toward the destination beyond g_targetSteeringFallDistance. Flags 0x2000 or 0x1000 on an airPitchNode, pose 15 and holdMovement override forward, strafe and pitch as in Nav_UpdatePlayerSteering.

Parameters:

- `controller`: Controller to drive. controller and its player MUST be valid.

### Nav_SteerTowardPoint

```c
f32 Nav_SteerTowardPoint(AiController *brain, CVector3 *target, f32 rate, f32 offset);
```

Turns the player toward a point, steering harder the larger the heading error, and applies the aim pitch.

Behavior:

- Computes the signed angle to the point plus offset, wrapped to -pi..pi. When its magnitude exceeds rate degrees it sets player->steer to the error's sign scaled by 1 above 60 degrees, 0.5 above 30, 0.25 above 10, 0.125 above 4, else 0.1; otherwise steer is left unchanged. It then calls Scaled_SetPitchFromAngle with speed[1] + speed[3] in gear 2, else speed[0] + speed[2], converted from degrees to radians.

Parameters:

- `brain`: Controller whose player is steered. brain and its player MUST be valid.
- `target`: Point to turn toward.
- `rate`: Dead zone in degrees, also passed on truncated to Scaled_SetPitchFromAngle, which ignores it.
- `offset`: Angle in radians added to the heading error.

Returns: The signed heading error in radians, offset included.

### Scaled_UpdateTargetPitch

```c
void Scaled_UpdateTargetPitch(Brain *object);
```

Computes the pitch angle in degrees and the distance from the player to the controller's target.

Behavior:

- With a target, measures from the player position to brain->targetPosition, writes the 3D length to distance, and writes atan2 of the vertical offset (corrected by target minus own view height) over the horizontal distance to initialPitch. The target height is scaled by g_targetPitchHeightScale, and again by g_fragTagTargetHeightScale when m_bFragTagOn and the target profile's bonus byte are set. A zero horizontal distance gives the down or up limit angle. Without a target initialPitch is 0. previousPitch is set to initialPitch.

Parameters:

- `object`: Controller of the computer player, read as an AiController. object and its player MUST be valid.

### Scaled_InitPlayerState

```c
void Scaled_InitPlayerState(int *state, int player);
```

Binds a controller to its player and resets its AI state.

Behavior:

- Stores player in the controller's first word and calls Nav_ResetPlayerState.

Parameters:

- `state`: Controller storage. state MUST NOT be NULL.
- `player`: Address of the player record.

### Scaled_ClearNodeQueue

```c
void Scaled_ClearNodeQueue(AiController *controller);
```

Empties the queued route.

Behavior:

- Sets all four queue entries to -1.

Parameters:

- `controller`: Controller whose queue is cleared. controller MUST NOT be NULL.

### Scaled_AdvanceNodeQueue

```c
s32 Scaled_AdvanceNodeQueue(AiController *queue);
```

Drops the front point of the route queue.

Behavior:

- Shifts queue entries 1 to 3 down by one and sets the last entry to -1.

Parameters:

- `queue`: Controller whose queue is advanced. queue MUST NOT be NULL.

Returns: 1 when the new front entry is not -1, otherwise 0.

### Scaled_SetBehaviorTable

```c
void Scaled_SetBehaviorTable(AiController *object, AiBehaviourTable *value);
```

Chooses the behavior table that behavior state lookups use.

Behavior:

- Stores value in controller->table. The current behaviour entry is not changed.

Parameters:

- `object`: Controller to change. object MUST NOT be NULL.
- `value`: First table of the chain.

### Scaled_SetBehaviourState

```c
s32 Scaled_SetBehaviourState(AiController *controller, s32 behaviourId);
```

Switches the controller to a behavior state and runs that behavior's enter callback.

Behavior:

- Stores behaviourId in controller->state, then searches the table chain for the first entry with that id; each entry list ends at id -1. On a match it stores the entry in controller->behaviour and calls its enter callback, when nonzero, with the player and 0. Without a match state keeps the new id and behaviour keeps the old entry.

Parameters:

- `controller`: Controller to change. controller MUST NOT be NULL.
- `behaviourId`: Behavior id to select.

Returns: 1 when an entry was found, otherwise 0.

### Scaled_SetPitchFromAngle

```c
void Scaled_SetPitchFromAngle(AiController *controller, float amount, s32 rate);
```

Sets the player's pitch input from an aim angle.

Behavior:

- Writes the negated product of amount and g_difficultyAimAmountScale to player->pitch.

Parameters:

- `controller`: Controller whose player is pitched; NULL does nothing.
- `amount`: Pitch angle in radians.
- `rate`: Unused.

### Scaled_GetControllerPosition

```c
CVector3 *Scaled_GetControllerPosition(AiController *controller);
```

Gives access to the position of the controlled player.

Behavior:

- Returns the address of player->pos without copying it.

Parameters:

- `controller`: Controller to read. controller and its player MUST be valid.

Returns: Pointer to the live player position.

### Scaled_DistanceToNode

```c
f32 Scaled_DistanceToNode(AiController *controller, s32 nodeId);
```

Pointer hazard: nodeId is not range checked.

Measures how far the player is from a navigation point.

Behavior:

- Passes the player position and the point nodeId of g_navigationGraph to Graphu64_GetPointDistance.

Parameters:

- `controller`: Controller to read. controller and its player MUST be valid.
- `nodeId`: Navigation point index.

Returns: The distance in world units.

### Scaled_ResetBehaviorState

```c
void Scaled_ResetBehaviorState(void *object);
```

Clears the per-behavior scratch words so a newly entered behavior starts fresh.

Behavior:

- Sets behaviorStateWordA and behaviorStateWordB to 0 and behaviorResetFlag to 1.

Parameters:

- `object`: Controller to reset. object MUST NOT be NULL.

### Scaled_ClearAuxiliaryBehaviorState

```c
void Scaled_ClearAuxiliaryBehaviorState(AiController *controller);
```

Clears the movement flags that route following leaves behind.

Behavior:

- Zeroes routeComplete, airPitchNode, jumpLinkActive, kindFourLinkActive and holdMovement. linkTraversalPhase is not changed.

Parameters:

- `controller`: Controller to clear. controller MUST NOT be NULL.

### Scaled_HasLineOfSight

```c
s32 Scaled_HasLineOfSight(Player **fromRef, Player *target);
```

Tests whether one player has an unobstructed line to another.

Behavior:

- Raises both positions by g_difficultyAimHeightOffset and calls CCollision_SweepPoint between them, writing g_particleCollisionProbeResult.

Parameters:

- `fromRef`: Address of the viewing player pointer, such as a controller.
- `target`: Target player.

Returns: 0 when fromRef or target is NULL or something other than target is hit; 1 when the sweep is clear or hits target.

### Scaled_MatchesBehaviorStateFilter

```c
s32 Scaled_MatchesBehaviorStateFilter(AiController *controller);
```

Classifies the current behavior state for target-dependent transitions.

Behavior:

- Compares controller->state against 1, 3 through 7 and 13.

Parameters:

- `controller`: Controller to test. controller MUST NOT be NULL.

Returns: 1 for those states, otherwise 0.

### Scaled_IsSeekingPickup

```c
int Scaled_IsSeekingPickup(AiController *object);
```

Tests whether the computer player is in the pickup-seeking behavior.

Behavior:

- Compares controller->state with 8.

Parameters:

- `object`: Controller to test. object MUST NOT be NULL.

Returns: 1 when the state is 8, otherwise 0.

### Scaled_GetDifficultyEngagementAdjustment

```c
f32 Scaled_GetDifficultyEngagementAdjustment(AiController *controller);
```

Gives the character's engagement value adjusted for the player's difficulty.

Behavior:

- Multiplies definition->accuracy by g_difficultyEngagementScale, then by g_difficultyEngagementDefaultMultiplier at difficulty 0 or g_difficultyEngagementOtherMultiplier at 2; difficulty 1 is unscaled. Any other difficulty is rewritten to 0 in the player profile and treated as 0.

Parameters:

- `controller`: Controller to read. Its player, definition and profile MUST be valid.

Returns: The scaled engagement value.

### Scaled_GetScaledAggression

```c
f32 Scaled_GetScaledAggression(AiController *controller);
```

Gives the character's aggression adjusted for the player's difficulty.

Behavior:

- Multiplies definition->aggressiveness by g_aiAggressionBaseScale, then by the easy scale at difficulty 0 or the hard scale at 2; difficulty 1 is unscaled. Any other difficulty is rewritten to 0 in the player profile and treated as 0.

Parameters:

- `controller`: Controller to read. Its player, definition and profile MUST be valid.

Returns: The scaled aggression.

### Scaled_ScaleCharacterSettingByDifficulty

```c
f32 Scaled_ScaleCharacterSettingByDifficulty(AiController *controller);
```

Gives the character's characterSetting value adjusted for the player's difficulty.

Behavior:

- Multiplies definition->evasiveness by g_aiCharacterSettingBaseScale, then by the easy scale at difficulty 0 or the hard scale at 2; difficulty 1 is unscaled. Any other difficulty is rewritten to 0 in the player profile and treated as 0.

Parameters:

- `controller`: Controller to read. Its player, definition and profile MUST be valid.

Returns: The scaled setting.

### Scaled_GetScaledAttackRange

```c
f32 Scaled_GetScaledAttackRange(AiController *controller);
```

Gives the character's attack range value adjusted for the player's difficulty.

Behavior:

- Multiplies definition->awareness by g_aiAttackRangeBaseScale, then by the easy scale at difficulty 0 or the hard scale at 2; difficulty 1 is unscaled. Any other difficulty is rewritten to 0 in the player profile and treated as 0.

Parameters:

- `controller`: Controller to read. Its player, definition and profile MUST be valid.

Returns: The scaled attack range.

### Scaled_HandlePlayerTimeout

```c
void Scaled_HandlePlayerTimeout(Player **brain);
```

Places a stalled computer player again for the round once its stall counter passes the limit.

Behavior:

- The limit on resetState is 30, or 900 when g_gameSettings.counters.enabled is set and the profile's character is 12 or 15. Past it, resetState is zeroed and Player_PlacePlayerForRound is called. With counters enabled the call happens for a profile with enabled clear only when its active byte is 0 or m_nTalsetLives is 3, and for any other profile only when its character is 12 or 15.

Parameters:

- `brain`: Address of the player pointer, such as a controller. brain and the player MUST be valid.

### Scaled_UpdateDifficultyAimJitter

```c
f32 Scaled_UpdateDifficultyAimJitter(void *aiController);
```

Advances the random aim error of a computer player, bounded more tightly at higher difficulty.

Behavior:

- Draws a value between plus and minus 70, 50 or 30 degrees (difficulty 0, 1, 2) and moves controller->aim up by g_difficultyAimPositiveJitter when aim is below it, else down by g_difficultyAimNegativeJitter. Any other difficulty is rewritten to 0 in the player profile.

Parameters:

- `aiController`: Controller whose aim is updated; MUST have a valid player and profile.

Returns: The new aim offset in radians.

---

## Related

- Uses: [farthest](../../../Include/Ai/Nav/farthest.md), [game_session](../../../Include/Common/game_session.md), [integerstate2c](../../../Include/Common/integerstate2c.md), [navigation_node_and_route_views](../../../Include/Common/navigation_node_and_route_views.md), [output](../../../Include/Common/output.md), [types](../../../Include/types.md), [instcol](../../Engine/Unicol/instcol.md), [contpad](../../Engine/contpad.md)
- Used By: none
- Related Blobs: none
