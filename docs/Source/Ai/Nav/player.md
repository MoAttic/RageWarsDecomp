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

No docblock yet.

### Nav_UpdateComputerPlayerStatus

```c
void Nav_UpdateComputerPlayerStatus(Brain *brain);
```

No docblock yet.

### Nav_SteerAlongRoute

```c
void Nav_SteerAlongRoute(AiController *controller);
```

No docblock yet.

### navigationTurnLeft

```c
static __inline__ void navigationTurnLeft(CVector3 *direction);
```

No docblock yet.

### navigationTurnRight

```c
static __inline__ void navigationTurnRight(CVector3 *direction);
```

No docblock yet.

### Nav_UpdatePlayerSteering

```c
void Nav_UpdatePlayerSteering(AiController *controller);
```

No docblock yet.

### Nav_UpdateTargetSteering

```c
void Nav_UpdateTargetSteering(AiController *controller);
```

No docblock yet.

### Nav_SteerTowardPoint

```c
f32 Nav_SteerTowardPoint(PlayerAimBrainView *brain, CVector3 *target, f32 rate, f32 offset);
```

No docblock yet.

### Scaled_UpdateTargetPitch

```c
void Scaled_UpdateTargetPitch(Brain *object);
```

No docblock yet.

### Scaled_InitPlayerState

```c
void Scaled_InitPlayerState(int *state, int player);
```

No docblock yet.

### Scaled_ClearNodeQueue

```c
void Scaled_ClearNodeQueue(AiController *controller);
```

No docblock yet.

### Scaled_AdvanceNodeQueue

```c
s32 Scaled_AdvanceNodeQueue(AiController *queue);
```

No docblock yet.

### Scaled_SetBehaviorTable

```c
void Scaled_SetBehaviorTable(AiController *object, AiBehaviourTable *value);
```

Store the second argument in the first argument.

### Scaled_SetBehaviourState

```c
s32 Scaled_SetBehaviourState(AiController *controller, s32 behaviourId);
```

No docblock yet.

### Scaled_SetPitchFromAngle

```c
void Scaled_SetPitchFromAngle(AiController *controller, float amount, s32 rate);
```

No docblock yet.

### Scaled_GetControllerPosition

```c
CVector3 *Scaled_GetControllerPosition(AiController *controller);
```

No docblock yet.

### Scaled_DistanceToNode

```c
f32 Scaled_DistanceToNode(AiController *controller, s32 nodeId);
```

No docblock yet.

### Scaled_ResetBehaviorState

```c
void Scaled_ResetBehaviorState(void *object);
```

Reset three state words and set the final state to one.

### Scaled_ClearAuxiliaryBehaviorState

```c
void Scaled_ClearAuxiliaryBehaviorState(AiController *controller);
```

Clear five consecutive object words beginning.

### Scaled_HasLineOfSight

```c
s32 Scaled_HasLineOfSight(Player **fromRef, Player *target);
```

No docblock yet.

### Scaled_MatchesBehaviorStateFilter

```c
s32 Scaled_MatchesBehaviorStateFilter(AiController *controller);
```

No docblock yet.

### Scaled_IsSeekingPickup

```c
int Scaled_IsSeekingPickup(AiController *object);
```

Report whether the controller is in the seek-pickup state (8), which nav enters for health or ammo pickups.

### Scaled_GetDifficultyEngagementAdjustment

```c
f32 Scaled_GetDifficultyEngagementAdjustment(AiController *controller);
```

No docblock yet.

### Scaled_GetScaledAggression

```c
f32 Scaled_GetScaledAggression(AiController *controller);
```

No docblock yet.

### Scaled_ScaleCharacterSettingByDifficulty

```c
f32 Scaled_ScaleCharacterSettingByDifficulty(AiController *controller);
```

No docblock yet.

### Scaled_GetScaledAttackRange

```c
f32 Scaled_GetScaledAttackRange(AiController *controller);
```

No docblock yet.

### Scaled_HandlePlayerTimeout

```c
void Scaled_HandlePlayerTimeout(SharedPlayer **brain);
```

No docblock yet.

### Scaled_UpdateDifficultyAimJitter

```c
f32 Scaled_UpdateDifficultyAimJitter(void *aiController);
```

No docblock yet.

---

## Related

- Uses: [farthest](../../../Include/Ai/Nav/farthest.md), [game_session](../../../Include/Common/game_session.md), [integerstate2c](../../../Include/Common/integerstate2c.md), [output](../../../Include/Common/output.md), [instcol](../../Engine/Unicol/instcol.md), [contpad](../../Engine/contpad.md)
- Used By: none
- Related Blobs: none
