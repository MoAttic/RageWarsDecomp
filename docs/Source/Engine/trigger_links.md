<!-- cakeunbake:generated, do not edit by hand -->

[Prev](textload.md) | [Up](../../Home.md) | [Next](virtual.md)

# trigger_links

Source: `Source/Engine/trigger_links.c`

## Data

### struct NavCallbackPair

```c
struct NavCallbackPair
```

No docblock yet.

## Functions

### Link_DispatchTrigger

```c
void Link_DispatchTrigger(Trigger *trigger);
```

Runs the actions of a trigger.

Behavior:

- Looks up the dispatch table of the trigger. In world mode 4 it posts the trigger's message and plays its dialog group when its sound is set, and requests its track when the action is 2 or more. It then runs the primary callback of the table entry with the navigation platform when the trigger belongs to the active link sequence, and the secondary callback otherwise.

Parameters:

- `trigger`: Trigger to run.

### Link_DispatchActorLinks

```c
void Link_DispatchActorLinks(struct Shared_Actor *actor, s32 event, void *context);
```

Dispatches the triggers placed on an actor.

Behavior:

- Does nothing for an actor flagged 0x80000. Otherwise it finds the actor's trigger range and, when it holds triggers, dispatches them with the event masked by 0x3FC1FF as enter mask and bit 0x400000 as exclude mask.

Parameters:

- `actor`: Actor that owns the triggers.
- `event`: Event mask.
- `context`: Player or actor that caused the event.

### Link_DispatchObjectLinks

```c
void Link_DispatchObjectLinks(s32 actorAddress, s32 event, void *actor);
```

Pointer hazard: The actor address and the trigger range carry 32-bit guest pointers in s32 values, so native pointers on a 64-bit host lose their upper 32 bits unless converted through a 32-bit guest handle. The width is kept to match the ROM.

Dispatches the triggers placed on an object.

Behavior:

- Does nothing for a null actor address. Otherwise it finds the alternate trigger range of the object and, when it holds triggers, dispatches them with the low event bits as enter mask and bits 0x3800 as exclude mask.

Parameters:

- `actorAddress`: Address of the object.
- `event`: Event mask.
- `actor`: Player or actor that caused the event.

### Link_ActivateTrigger

```c
void Link_ActivateTrigger(Trigger *trigger);
```

Fires a trigger.

Behavior:

- Flags the trigger enabled with 0x10 and records its state bit. In world mode 4 a trigger flagged 2 is queued on the trigger timer. Any other trigger is dispatched at once.

Parameters:

- `trigger`: Trigger to fire.

### Link_DispatchTriggerExit

```c
void Link_DispatchTriggerExit(WorldTrigger *trigger);
```

Runs the exit action of a trigger.

Behavior:

- Sets flag 0x20 on the trigger. An active trigger is copied with mode 2 and state 0 and the copy is dispatched.

Parameters:

- `trigger`: Trigger that was left.

### Link_ClearActorFlagMask

```c
void Link_ClearActorFlagMask(struct LevelActor *object);
```

Clears two flag bits of an actor.

Behavior:

- Clears flag bits 0x2000 and 0x100 of the actor flag word.

Parameters:

- `object`: Actor to change.

### Link_SetActorFlagMask

```c
void Link_SetActorFlagMask(LevelActor *actor);
```

Advances an actor's root motion and sets its flags.

Behavior:

- Advances the actor's root motion, then sets flag bits 0x2000 and 0x100.

Parameters:

- `actor`: Actor to change.

### Link_RequestOwnerTrack

```c
void Link_RequestOwnerTrack(s32 owner, s32 triggerEvent, s32 trackId);
```

Requests a track for an owner.

Behavior:

- In world mode 4 it resets the transition viewport and requests the track for the owner. Other modes do nothing.

Parameters:

- `owner`: Owner id.
- `triggerEvent`: Event code, not used.
- `trackId`: Track id.

### Link_RequestGlobalTrack

```c
void Link_RequestGlobalTrack(s32 trackId);
```

Requests a track with no owner.

Behavior:

- In world mode 4 it resets the transition viewport and requests the track with owner 0. Other modes do nothing.

Parameters:

- `trackId`: Track id.

### Link_CaptureActorTransform

```c
void Link_CaptureActorTransform(LevelActor *actor, ActorMotionState *transform);
```

Records an actor's position and yaw into a target transform.

Behavior:

- Sets flag 0x40000000 on the actor and copies its position and yaw into the transform as floats.

Parameters:

- `actor`: Actor to read.
- `transform`: Target that receives the captured values.

### Link_DispatchTriggerAudio

```c
void Link_DispatchTriggerAudio(s32 actorAddress, s32 event, Trigger *trigger);
```

Plays the audio a trigger names.

Behavior:

- A track argument of 256 or more plays that dialog group. A smaller argument sets music playback.

Parameters:

- `actorAddress`: Actor address, not used.
- `event`: Event code, not used.
- `trigger`: Trigger record.

### Link_DeactivateActorState

```c
void Link_DeactivateActorState(struct Shared_Actor *actor, s32 *stateFlags);
```

Shuts down the link state of an actor.

Behavior:

- Stops the actor's looping sound, flags the state word with 0x20, clears the actor weapon flag bits 0x10000, 0x2000 and 0x100, and releases the actor's scene effect when flag 0x80000 is set.

Parameters:

- `actor`: Actor to shut down.
- `stateFlags`: State word that receives flag 0x20.

### Link_PlayTriggerSoundCallback

```c
void Link_PlayTriggerSoundCallback(int platform, int triggerEvent, LinkTriggerRecord *trigger);
```

Trigger callback that plays the trigger's flat sound.

Behavior:

- Plays the trigger's sound id as a flat sound.

Parameters:

- `platform`: Navigation platform, not used.
- `triggerEvent`: Event code, not used.
- `trigger`: Trigger record.

### Link_SelectTriggerMusic

```c
void Link_SelectTriggerMusic(struct LinkTriggerRecord *trigger);
```

Selects the music a trigger names.

Behavior:

- Sets music playback from the trigger's track argument.

Parameters:

- `trigger`: Trigger record.

### Link_PlayTriggerSound

```c
void Link_PlayTriggerSound(LinkTriggerRecord *trigger);
```

Plays the flat sound of a trigger.

Behavior:

- Plays the trigger's sound id as a flat sound.

Parameters:

- `trigger`: Trigger record.

### Link_SetTriggerTrackCallback

```c
void Link_SetTriggerTrackCallback(int platform, int triggerEvent, struct LinkTriggerRecord *trigger);
```

Trigger callback that starts a track with periodic playback.

Behavior:

- Sets the sound track and periodic playback from the trigger's track argument.

Parameters:

- `platform`: Navigation platform, not used.
- `triggerEvent`: Event code, not used.
- `trigger`: Trigger record.

### Link_SetTriggerTrack

```c
void Link_SetTriggerTrack(struct LinkTriggerRecord *trigger);
```

Starts the track a trigger names, with periodic playback.

Behavior:

- Sets the sound track and periodic playback from the trigger's track argument.

Parameters:

- `trigger`: Trigger record.

### Link_ClearActorStateBit

```c
void Link_ClearActorStateBit(struct Shared_Actor *actor);
```

Clears the state bit of an actor.

Behavior:

- Clears flag 0x10000 in the actor's weapon flags.

Parameters:

- `actor`: Actor to change.

### Link_SetActorStateBit

```c
void Link_SetActorStateBit(Shared_Actor *object);
```

Sets the state bit of an actor.

Behavior:

- Sets flag 0x10000 in the actor's weapon flags.

Parameters:

- `object`: Actor to change.

### Link_DispatchMatchingTriggers

```c
void Link_DispatchMatchingTriggers(Trigger *triggers, s32 count, s32 require, s32 enter, s32 exclude, s32 group, struct Player *arg);
```

Updates a table of triggers against event masks.

Behavior:

- Skips a trigger the world refuses (outside mode 4 when its state bit is set). A trigger not yet entered whose mask meets the enter mask is marked entered and runs its enter action. It then counts as active when its mask meets the require mask and the enter mask, passes the paired exclude masks, is not flagged 0x1000 without 0x100, and passes Link_CheckTriggerMessage. An active trigger runs its fire action once: a trigger with an id sets its state bit, lowers the counter of its kind and activates the kind when the counter reaches zero, and a trigger without an id activates through Link_ActivateTrigger.

Parameters:

- `triggers`: First trigger.
- `count`: Number of triggers.
- `require`: Mask a trigger must meet, or 0.
- `enter`: Mask that marks a trigger entered, or 0.
- `exclude`: Mask of excluded bits within the group.
- `group`: Mask of the grouped bits.
- `arg`: Player that caused the event, or 0.

### Link_CheckTriggerMessage

```c
s32 Link_CheckTriggerMessage(Trigger *trigger, struct Player *player);
```

Checks whether a trigger's message condition allows it to fire.

Behavior:

- A trigger of the active link sequence with a player present and message kind 10 in state 1 asks the navigation platform to show its trigger message and returns that answer. Every other trigger passes.

Parameters:

- `trigger`: Trigger with its message fields.
- `player`: Player that caused the event, or 0.

Returns: Nonzero when the trigger may fire.

---

## Related

- Uses: [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [navigation_node_and_route_views](../../Include/Common/navigation_node_and_route_views.md), [osviscale](../../Include/Common/osviscale.md), [rec](../../Include/Common/rec.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [trigger_and_float_value_operations](../../Include/Common/trigger_and_float_value_operations.md), [track_drawtrackoverlay](../../Include/Track/track_drawtrackoverlay.md), [link](link.md)
- Used By: none
- Related Blobs: none
