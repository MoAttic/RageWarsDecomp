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

Runs the pickup and capture rules of the flag and frag tag action objects, then applies the pending state change.

Behavior:

- Switches on `self->objectId`. 1614: if the marker carrier (profile `bonus` 1) is alive, `hit->ownerTeam` differs from `hit->mode`, `m_FragTagFlipTimer` is 0 and `hit->reservedWord12C` is 0, clears the carrier's `bonus`, sets `state90`, `m_FragTagMode` and `reservedWord12C` to 1 and plays sound 3597. 1619 to 1622: returns at once when `ownerTeam` equals `mode`, there is no carrier or the carrier is 122.88 units away or more (distance truncated to an integer). Otherwise clears `bonus`, sets `state90`, increments `roundTotals` entry 4, calls Playerai_UpdateTeamScore with mode 3, clears `m_CTFMode` and `m_CTFPlayerWithFlag`, plays sound 742, 740, 744, 748 or 746 for team 0 to 4 and posts a message to every listed player that has a camera. Then, when `hit->actionPending` is nonzero: clears actor flags 0x2000 and 0x100 if definition flag 2 is set, requests state 0 if `hit->remainingCount` is nonzero, and requests state 2 for type 1612. EU and EU X post the message in the current language; other builds post entry 0.

Parameters:

- `self`: Actor being updated (a level actor).
- `hit`: The actor's state record.

### Action_ShowTriggerMessage

```c
s32 Action_ShowTriggerMessage(struct NavigationPlatform *object, ActorMotionState *guard, struct Player *player);
```

Pointer hazard: `soundIndex` is not range checked against the gameplay table, and the linked player pointer is not NULL checked.

Posts a trigger's targeted screen message and plays its dialog group for a qualifying player.

Behavior:

- Requires a nonzero definition `soundEnabled`, `guard->mode` 0, `player->kind` 1 and player weapon flags sharing a bit with 0x300000. With a nonzero `soundIndex`, posts that gameplay table entry's text through Gsky_PostTargetedScreenMessage to the camera of the player linked at `actorParts[0].controller` (the fallback emitter when it has none), targeting `object`, then plays the entry's hook as a dialog group when nonzero. EU and EU X take the text for the current language and the size from their sound table; other builds use a constant size.

Parameters:

- `object`: Trigger object whose definition holds the enable flag and the message index.
- `guard`: State record of `object`.
- `player`: Actor that touched the trigger.

Returns: 0 when all the conditions hold (even when `soundIndex` is 0 and nothing is posted), otherwise 1.

### Actionai_CopyTrackBytes

```c
void Actionai_CopyTrackBytes(char *ownerRecord, char *eventRecord);
```

Pointer hazard: The actor's definition pointer is not NULL checked.

Runs the current state's update callback, then loads the actor's team and render pass bytes from its definition.

Behavior:

- Calls `hooks->onStep(ownerRecord, eventRecord)` when both are set. Then writes `ownerRecord[1]` and `ownerRecord[3]` from bytes 14 and 15 of the definition's track segment when the state record's `mode` is 0, and from bytes 26 and 27 otherwise.

Parameters:

- `ownerRecord`: Actor; its definition pointer supplies the bytes.
- `eventRecord`: The actor's state record.

### Actionai_InitBreakableMotion

```c
void Actionai_InitBreakableMotion(LevelActor *actor, ActorMotionState *motionState);
```

Initializes the state record of an action object.

Behavior:

- Installs `g_actionMotionDispatchTable` and `g_actionUpdateRomEntry`, zeroes `animation`, `remainingCount` and `reservedWord12C`, and sets actor flag 0x10000 when definition flag 1 is set, else clears it.

Parameters:

- `actor`: Actor being initialized.
- `motionState`: The actor's state record.

### Action_ActivateBreakableState

```c
void Action_ActivateBreakableState(Player *actor, void *state);
```

Restores an action object to the state saved in its world state bit.

Behavior:

- When the bit is set, requests state 1 and then clears actor flags 0x2000 and 0x100 for type 1612, or flag 0x08000000 for types 1611 and 1614. Otherwise requests state 0 with `g_actionStateTransitionPending` set to 1 for the duration, which keeps Action_SetBreakableState from dispatching links, then resets it to 0.

Parameters:

- `actor`: Actor to restore.
- `state`: The actor's state record.

### Actionai_UpdateTriggerFlag

```c
s32 Actionai_UpdateTriggerFlag(LevelActor *actor);
```

Makes actor flag 0x2000 follow the definition's idle animation.

Behavior:

- Sets flag 0x2000 when `idleAnimation` is nonzero and clears it when it is 0.

Parameters:

- `actor`: Actor whose definition is read and whose flags are written.

Returns: The sign-extended 16-bit `idleAnimation`.

### Action_ClearBreakableState

```c
void Action_ClearBreakableState(void *actor, void *actorMotionState);
```

Switches an action object off and fires its off links.

Behavior:

- Clears the actor's world state bit, dispatches its links with event 0x200000 and the actor as context, and zeroes `reservedWord12C` of the state record.

Parameters:

- `actor`: Actor to switch off.
- `actorMotionState`: The actor's state record.

### Actionai_UpdateHealthFlag

```c
s32 Actionai_UpdateHealthFlag(LevelActor *actor);
```

Makes actor flags 0x2000 and 0x100 follow the definition's go animation.

Behavior:

- With a nonzero go animation, sets flag 0x2000. With zero, clears flags 0x2000 and 0x100.

Parameters:

- `actor`: Actor whose definition is read and whose flags are written.

Returns: The definition's sign-extended 16-bit `goAnimation`.

### Action_SetBreakableState

```c
void Action_SetBreakableState(void *actor);
```

Switches an action object on: saves the state bit, fires its on links and releases its particles.

Behavior:

- Sets the actor's world state bit, dispatches links with event 0x80000 unless `g_actionStateTransitionPending` is set, and recycles the particles the actor owns. When `g_world.mode` is not 4 it also sets actor flag 0x08000000, clears flags 0x2000 and 0x100 if definition flag 2 is set, and clears flag 0x100 if the definition's go animation is 0.

Parameters:

- `actor`: Level actor to switch on.

### Actionai_SetDrawHandler

```c
void Actionai_SetDrawHandler(void *ownerActor, void *motionState);
```

Installs the draw handler of an action object.

Behavior:

- Stores `g_actionDrawRomEntry` in the state record's `draw` slot.

Parameters:

- `ownerActor`: Unused.
- `motionState`: State record that receives the handler.

### Actionai_ClearMotionFlags

```c
void Actionai_ClearMotionFlags(LevelActor *object);
```

Removes an action object once its current state has lasted long enough.

Behavior:

- When `motionThreshold` (actor offset 0x1B0, the state record's timer) exceeds `k_actionMotionThreshold`, clears actor flags 0x2000 and 0x100.

Parameters:

- `object`: Actor to test and change.

### Action_RequestStateOn

```c
void Action_RequestStateOn(void *actor, void *eventSource);
```

Requests the on state of an action object.

Behavior:

- Calls Actor_RequestActorState with state 1.

Parameters:

- `actor`: Actor to change.
- `eventSource`: The actor's state record.

### Actionai_EnableTrigger

```c
void Actionai_EnableTrigger(Trigger *trigger);
```

Pointer hazard: The level and actor indices are not range checked here.

Sets the saved state bit of the actor a trigger targets.

Behavior:

- Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 1.

Parameters:

- `trigger`: Trigger naming the target level and actor.

### Action_RequestStateOff

```c
void Action_RequestStateOff(void *actor, void *eventSource);
```

Requests the off state of an action object.

Behavior:

- Calls Actor_RequestActorState with state 0.

Parameters:

- `actor`: Actor to change.
- `eventSource`: The actor's state record.

### Actionai_DisableTrigger

```c
void Actionai_DisableTrigger(Trigger *trigger);
```

Pointer hazard: The level and actor indices are not range checked here.

Clears the saved state bit of the actor a trigger targets.

Behavior:

- Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 0.

Parameters:

- `trigger`: Trigger naming the target level and actor.

### Actionai_DrawFadedActor

```c
void Actionai_DrawFadedActor(LevelActor *actor, struct ActionFadeInput *input, Lookup *lookup);
```

Draws an action object fading out as its current state ages.

Behavior:

- Computes `k_actionFadeMaximum - input->motion.timer * k_actionFadeStrengthScale`, clamped below at 0, stores it as the model fill alpha, sets `g_menuModelFillEnabled` to 1 and draws the actor through Gobjinst_DrawActorModelWithViewEffects.

Parameters:

- `actor`: Actor to draw.
- `input`: The actor's state record; `motion.timer` (offset 0x40) drives the fade.
- `lookup`: Draw settings passed to the model draw.

---

## Related

- Uses: [actionai_layouts](../../../Include/Ai/Devices/actionai_layouts.md), [animationtriggerdefinition](../../../Include/Common/animationtriggerdefinition.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [game_session](../../../Include/Common/game_session.md), [gameplay_sound_table](../../../Include/Common/gameplay_sound_table.md), [listheader](../../../Include/Common/listheader.md), [navigation_node_and_route_views](../../../Include/Common/navigation_node_and_route_views.md), [obj](../../../Include/Common/obj.md), [world](../../../Include/Common/world.md), [material_color_and_fog_views](../../../Include/Render/material_color_and_fog_views.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
