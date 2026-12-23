<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../weaponshake.md) | [Up](../../../Home.md) | [Next](actionhit.md)

# actionai

Source: `Source/Ai/Devices/actionai.c`

## Data

None.

## Functions

### Action_UpdateBreakableProximity

```c
void Action_UpdateBreakableProximity(u8 *self, u8 *hit);
```

Handles proximity pickups for flag actors, then clears the actor flags and requests state changes when its action is pending.

Behavior:

- A flag actor picks up nearby items, and its flags clear and its state changes when its action is pending.

Parameters:

- `self`: Breakable actor being updated.
- `hit`: Motion state with the owner team, mode and pending action.

### Action_ShowTriggerMessage

```c
s32 Action_ShowTriggerMessage(struct NavigationPlatform *object, ActorMotionState *guard, struct Player *player);
```

Posts the trigger's message and plays its dialog sound when the player's weapon flags allow it.

Behavior:

- A trigger shows its message to the player who walked into it and plays its dialog sound.

Parameters:

- `object`: Navigation platform whose motion record holds the sound index.
- `guard`: Motion state, its mode must be zero.
- `player`: Player that must be kind 1 with weapon flags 0x300000.

Returns: 0 when the message was posted, otherwise 1.

Note: The early exits use gotos to one label because that shape builds the ROM word in all versions.

### Actionai_CopyTrackBytes

```c
void Actionai_CopyTrackBytes(char *ownerRecord, char *eventRecord);
```

Runs the motion state's step hook, then copies one of two byte pairs of the track segment into the record header by mode.

Behavior:

- The record header takes the track bytes of the current segment, chosen by mode, after the motion step runs.

Parameters:

- `ownerRecord`: Owner record that receives the bytes.
- `eventRecord`: Motion state with the hooks and mode.

### Actionai_InitBreakableMotion

```c
void Actionai_InitBreakableMotion(LevelActor *actor, ActorMotionState *motionState);
```

Installs the motion dispatch table and update entry, clears the counters and sets flag 0x10000 from the definition.

Behavior:

- A breakable gets its motion handlers and starts with cleared counters.

Parameters:

- `actor`: Level actor whose flags are set.
- `motionState`: Motion state to initialize.

### Action_ActivateBreakableState

```c
void Action_ActivateBreakableState(Player *actor, void *state);
```

Requests state 1 and clears actor flags by its kind when its world state bit is set, otherwise requests state 0.

Behavior:

- A breakable that is on starts its active state and loses the flags of its kind, and one that is off goes idle.

Parameters:

- `actor`: Actor to change.
- `state`: State controller passed to the state request.

### Actionai_UpdateTriggerFlag

```c
s32 Actionai_UpdateTriggerFlag(LevelActor *actor);
```

Sets or clears flag 0x2000 from the definition's trigger value.

Behavior:

- The actor is solid or not according to the trigger value of its definition.

Parameters:

- `actor`: Level actor whose definition is read.

Returns: The trigger value.

### Action_ClearBreakableState

```c
void Action_ClearBreakableState(void *actor, void *actorMotionState);
```

Clears the actor's world state bit, dispatches its links and clears the reserved word of the motion state.

Behavior:

- A breakable switches off and tells its links.

Parameters:

- `actor`: Actor to change.
- `actorMotionState`: Motion state whose reserved word is cleared.

### Actionai_UpdateHealthFlag

```c
s32 Actionai_UpdateHealthFlag(LevelActor *actor);
```

Sets flag 0x2000 when the definition has health, otherwise clears flags 0x2000 and 0x100.

Behavior:

- An actor with health is solid, and one without is not solid and not visible.

Parameters:

- `actor`: Level actor whose definition is read.

Returns: The definition's health.

### Action_SetBreakableState

```c
void Action_SetBreakableState(void *actor);
```

Sets the actor's world state bit, dispatches its links, recycles its particles and updates its flags outside play mode.

Behavior:

- A breakable switches on, tells its links and releases its particles, and outside play it also updates its flags.

Parameters:

- `actor`: Breakable actor to change.

### Actionai_SetDrawHandler

```c
void Actionai_SetDrawHandler(void *ownerActor, void *motionState);
```

Installs the action draw entry in the state.

Behavior:

- An action actor gets its draw routine.

Parameters:

- `ownerActor`: Owner actor, unused.
- `motionState`: State that receives the draw handler.

### Actionai_ClearMotionFlags

```c
void Actionai_ClearMotionFlags(LevelActor *object);
```

Clears flags 0x2000 and 0x100 when the object's motion threshold exceeds the tunable.

Behavior:

- An object that moves fast enough stops colliding and is hidden.

Parameters:

- `object`: Level actor to change.

### Action_RequestStateOn

```c
void Action_RequestStateOn(void *actor, void *eventSource);
```

Requests actor state 1.

Behavior:

- The actor is asked to switch on.

Parameters:

- `actor`: Actor to change.
- `eventSource`: State controller passed to the state request.

### Actionai_EnableTrigger

```c
void Actionai_EnableTrigger(Trigger *trigger);
```

Sets the world state bit of the trigger's actor.

Behavior:

- The actor the trigger controls is switched on.

Parameters:

- `trigger`: Trigger with the owner and actor.

### Action_RequestStateOff

```c
void Action_RequestStateOff(void *actor, void *eventSource);
```

Requests actor state 0.

Behavior:

- The actor is asked to switch off.

Parameters:

- `actor`: Actor to change.
- `eventSource`: State controller passed to the state request.

### Actionai_DisableTrigger

```c
void Actionai_DisableTrigger(Trigger *trigger);
```

Clears the world state bit of the trigger's actor.

Behavior:

- The actor the trigger controls is switched off.

Parameters:

- `trigger`: Trigger with the owner and actor.

### Actionai_DrawFadedActor

```c
void Actionai_DrawFadedActor(LevelActor *actor, struct ActionFadeInput *input, Lookup *lookup);
```

Draws the actor with a fill alpha that fades with the input strength.

Behavior:

- The actor looks more or less see through depending on the strength of its input.

Parameters:

- `actor`: Actor to draw.
- `input`: Fade input with the strength.
- `lookup`: Animation lookup passed to the draw.

---

## Related

- Uses: [actionai_layouts](../../../Include/Ai/Devices/actionai_layouts.md), [playerai_findtransientplayer](../../../Include/Ai/Player/playerai_findtransientplayer.md), [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [game_session](../../../Include/Common/game_session.md), [gameplay_sound_table](../../../Include/Common/gameplay_sound_table.md), [listheader](../../../Include/Common/listheader.md), [navigation_node_and_route_views](../../../Include/Common/navigation_node_and_route_views.md), [obj](../../../Include/Common/obj.md), [world](../../../Include/Common/world.md), [material_color_and_fog_views](../../../Include/Render/material_color_and_fog_views.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
