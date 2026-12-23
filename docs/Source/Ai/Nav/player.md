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

Resets a computer player's AI state: clears its route, node history, goals and targets, installs the default behavior table and sets behavior state 2.

Behavior:

- A computer player forgets its route, goals and targets and starts again with the default behavior set.

Parameters:

- `state`: AI brain state to reset, indexed as a brain record.

### Nav_UpdateComputerPlayerStatus

```c
void Nav_UpdateComputerPlayerStatus(Brain *brain);
```

Updates a computer player's brain each frame: runs its pitch planner and behavior update, counts down its cooldown, drives the health meter and restarts a stalled player.

Behavior:

- Each frame a computer player plans its aim, runs its current behavior, and handles its cooldown, health meter and respawn.

Parameters:

- `brain`: AI brain of the player.

### Nav_SteerAlongRoute

```c
void Nav_SteerAlongRoute(AiController *controller);
```

Walks the controller along its route queue: handles jump and platform links by phase, advances the queue on arrival and sets the destination.

Behavior:

- A computer player follows its queued route, jumps and rides platforms at the right links, and picks the next node on arrival.

Parameters:

- `controller`: AI controller whose destination and link state are set.

### navigationTurnLeft

```c
static __inline__ void navigationTurnLeft(CVector3 *direction);
```

Rotates a horizontal direction a quarter turn left in place.

Parameters:

- `direction`: Direction vector rotated in place, y is cleared.

### navigationTurnRight

```c
static __inline__ void navigationTurnRight(CVector3 *direction);
```

Rotates a horizontal direction a quarter turn right in place.

Parameters:

- `direction`: Direction vector rotated in place, y is cleared.

### Nav_UpdatePlayerSteering

```c
void Nav_UpdatePlayerSteering(AiController *controller);
```

Sets the player's forward and strafe inputs from the route destination, with air pitch handling and a stop while movement is held.

Behavior:

- A computer player walks and strafes toward its route destination, and stands still while movement is held.

Parameters:

- `controller`: AI controller whose player inputs are set.

### Nav_UpdateTargetSteering

```c
void Nav_UpdateTargetSteering(AiController *controller);
```

Steers toward the target or destination, dispatches the actor behavior, and sets forward and strafe inputs from the route destination.

Behavior:

- A computer player heads for its target or destination, runs its attack behavior and steers its walk and strafe.

Parameters:

- `controller`: AI controller whose player inputs are set.

### Nav_SteerTowardPoint

```c
f32 Nav_SteerTowardPoint(PlayerAimBrainView *brain, CVector3 *target, f32 rate, f32 offset);
```

Turns the player toward a point with a steer value chosen by the heading error and sets the aim pitch.

Behavior:

- A computer player turns toward a point, faster when it is far off the heading, and tilts its aim to match.

Parameters:

- `brain`: Aim brain whose player steer and pitch are set.
- `target`: Point to turn toward.
- `rate`: Turn rate threshold in degrees.
- `offset`: Angle offset added to the heading error.

Returns: The signed heading error wrapped to minus pi to pi.

### Scaled_UpdateTargetPitch

```c
void Scaled_UpdateTargetPitch(Brain *object);
```

Computes the aim angle and distance to the brain's target from the view heights, or zero without a target.

Behavior:

- A computer player works out how far up or down its target is and how far away, or nothing without a target.

Parameters:

- `object`: Pitch brain whose angle and distance are set.

### Scaled_InitPlayerState

```c
void Scaled_InitPlayerState(int *state, int player);
```

Stores the player in the state and resets its AI state.

Behavior:

- A computer player state is tied to its player and starts from a clean AI state.

Parameters:

- `state`: AI state that receives the player.
- `player`: Player value to store.

### Scaled_ClearNodeQueue

```c
void Scaled_ClearNodeQueue(AiController *controller);
```

Sets the four node queue entries to -1.

Behavior:

- The computer player has no queued route nodes.

Parameters:

- `controller`: AI controller whose queue is cleared.

### Scaled_AdvanceNodeQueue

```c
s32 Scaled_AdvanceNodeQueue(AiController *queue);
```

Shifts the four entry node queue down by one and marks the last entry empty.

Behavior:

- The route moves up by one node, so the next node becomes the current one.

Parameters:

- `queue`: AI controller whose queue is advanced.

Returns: 1 when an entry remains at the front, otherwise 0.

### Scaled_SetBehaviorTable

```c
void Scaled_SetBehaviorTable(AiController *object, AiBehaviourTable *value);
```

Stores the behavior table in the controller.

Behavior:

- The computer player uses the given table to decide how each behavior state acts.

Parameters:

- `object`: AI controller to change.
- `value`: Behavior table to store.

### Scaled_SetBehaviourState

```c
s32 Scaled_SetBehaviourState(AiController *controller, s32 behaviourId);
```

Sets the behavior state by looking up its entry in the controller's tables and running the entry's enter callback.

Behavior:

- The computer player switches to the requested behavior, and the new behavior runs its start routine.

Parameters:

- `controller`: AI controller to change.
- `behaviourId`: Behavior id to select.

Returns: 1 when the behavior entry was found, otherwise 0.

### Scaled_SetPitchFromAngle

```c
void Scaled_SetPitchFromAngle(AiController *controller, float amount, s32 rate);
```

Sets the player's pitch to the negated angle scaled by the difficulty aim amount.

Behavior:

- The computer player looks up or down toward its target, and a harder difficulty aims more exactly.

Parameters:

- `controller`: AI controller whose player pitch is set, ignored when null.
- `amount`: Pitch angle in radians.
- `rate`: Turn rate, unused.

### Scaled_GetControllerPosition

```c
CVector3 *Scaled_GetControllerPosition(AiController *controller);
```

Returns the position of the controller's player.

Behavior:

- Callers read where the computer player stands.

Parameters:

- `controller`: AI controller to read.

Returns: Pointer to the player position.

### Scaled_DistanceToNode

```c
f32 Scaled_DistanceToNode(AiController *controller, s32 nodeId);
```

Returns the distance from the controller's player to a navigation node.

Behavior:

- Callers learn how far a navigation node is from the computer player.

Parameters:

- `controller`: AI controller to read.
- `nodeId`: Navigation node id.

Returns: The distance.

### Scaled_ResetBehaviorState

```c
void Scaled_ResetBehaviorState(void *object);
```

Clears two behavior state words and sets the reset flag.

Behavior:

- The behavior starts over with its scratch values cleared and its reset flag raised.

Parameters:

- `object`: AI controller to reset.

### Scaled_ClearAuxiliaryBehaviorState

```c
void Scaled_ClearAuxiliaryBehaviorState(AiController *controller);
```

Clears the route complete, air pitch, jump link, kind four link and hold movement flags.

Behavior:

- The computer player drops its leftover route, jump, link and hold flags, so the next behavior starts clean.

Parameters:

- `controller`: AI controller to clear.

### Scaled_HasLineOfSight

```c
s32 Scaled_HasLineOfSight(Player **fromRef, Player *target);
```

Checks whether a player has a clear line to a target by sweeping a point between their raised positions.

Behavior:

- A nonzero result means nothing blocks the line from one player's eyes to another's.

Parameters:

- `fromRef`: Pointer to the viewing player.
- `target`: Target player.

Returns: 1 when the sweep is clear or hits the target, otherwise 0.

### Scaled_MatchesBehaviorStateFilter

```c
s32 Scaled_MatchesBehaviorStateFilter(AiController *controller);
```

Reports whether the controller's behavior state is 1, 3 to 7 or 13.

Behavior:

- A nonzero result means the computer player is in one of the fighting or pursuit behaviors.

Parameters:

- `controller`: AI controller to test.

Returns: 1 when the state matches, otherwise 0.

### Scaled_IsSeekingPickup

```c
int Scaled_IsSeekingPickup(AiController *object);
```

Reports whether the controller is in the seek pickup state 8.

Behavior:

- A nonzero result means the computer player is running to a pickup.

Parameters:

- `object`: AI controller to test.

Returns: 1 when seeking a pickup, otherwise 0.

### Scaled_GetDifficultyEngagementAdjustment

```c
f32 Scaled_GetDifficultyEngagementAdjustment(AiController *controller);
```

Returns the character's engagement value scaled by the player's difficulty.

Behavior:

- A character's willingness to engage grows or shrinks with the difficulty setting.

Parameters:

- `controller`: AI controller whose player definition and difficulty are read.

Returns: The scaled engagement adjustment.

### Scaled_GetScaledAggression

```c
f32 Scaled_GetScaledAggression(AiController *controller);
```

Returns the character's aggression scaled by the player's difficulty.

Behavior:

- A character's aggression grows or shrinks with the difficulty setting.

Parameters:

- `controller`: AI controller whose player definition and difficulty are read.

Returns: The scaled aggression.

### Scaled_ScaleCharacterSettingByDifficulty

```c
f32 Scaled_ScaleCharacterSettingByDifficulty(AiController *controller);
```

Returns the character's setting value scaled by the player's difficulty.

Behavior:

- A character setting grows or shrinks with the difficulty setting.

Parameters:

- `controller`: AI controller whose player definition and difficulty are read.

Returns: The scaled setting.

### Scaled_GetScaledAttackRange

```c
f32 Scaled_GetScaledAttackRange(AiController *controller);
```

Returns the character's attack range scaled by the player's difficulty.

Behavior:

- A character's attack range grows or shrinks with the difficulty setting.

Parameters:

- `controller`: AI controller whose player definition and difficulty are read.

Returns: The scaled attack range.

### Scaled_HandlePlayerTimeout

```c
void Scaled_HandlePlayerTimeout(SharedPlayer **brain);
```

Places the player again for the round once its stall timer passes the limit for the game mode.

Behavior:

- A computer player stuck for too long is put back in the round, which frees it from dead ends.

Parameters:

- `brain`: Pointer to the shared player whose stall timer is read.

### Scaled_UpdateDifficultyAimJitter

```c
f32 Scaled_UpdateDifficultyAimJitter(void *aiController);
```

Moves the brain's aim value up or down by a jitter step depending on a random draw within the difficulty's aim limit.

Behavior:

- A computer player's aim wobbles a little each frame, within a limit that depends on the difficulty.

Parameters:

- `aiController`: AI controller whose aim value is updated.

Returns: The updated aim value.

---

## Related

- Uses: [farthest](../../../Include/Ai/Nav/farthest.md), [game_session](../../../Include/Common/game_session.md), [integerstate2c](../../../Include/Common/integerstate2c.md), [output](../../../Include/Common/output.md), [instcol](../../Engine/Unicol/instcol.md), [contpad](../../Engine/contpad.md)
- Used By: none
- Related Blobs: none
