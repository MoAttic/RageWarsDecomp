<!-- cakeunbake:generated, do not edit by hand -->

[Prev](textload.md) | [Up](../../Home.md) | [Next](visdata.md)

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

Runs the handler that a trigger's table and entry select.

Behavior:

- Does nothing without a dispatch table. In world mode 4 it posts the message of a nonzero sound id on a player screen, plays its dialog group and requests the track of an action of 2 or more. It then calls the primary callback when the trigger owner is the active link sequence, else the secondary one.

Parameters:

- `trigger`: Trigger to run; its table and entry MUST index g_actorTriggerDispatchTables.

### Link_DispatchActorLinks

```c
void Link_DispatchActorLinks(struct Shared_Actor *actor, s32 event, void *context);
```

Dispatches an event to the triggers placed on an actor.

Behavior:

- Does nothing for an actor flagged 0x80000. Otherwise it looks up the actor's trigger range in g_world and matches it with enter mask event and 0x3FC1FF, and with bit 0x400000 as a grouped bit the event must also carry.

Parameters:

- `actor`: Actor that owns the triggers.
- `event`: Event mask.
- `context`: Player that caused the event.

### Link_DispatchObjectLinks

```c
void Link_DispatchObjectLinks(s32 actorAddress, s32 event, void *actor);
```

Pointer hazard: The id address and the trigger range travel as 32-bit guest pointers in s32 values; a native 64-bit host MUST pass them through guest handles.

Dispatches an event to the triggers of an alternate trigger group.

Behavior:

- Does nothing for a null address. Otherwise it looks up the group's range in g_world and matches it with enter mask event and 0x7FF, with bits 0x3800 as grouped bits the event must share.

Parameters:

- `actorAddress`: Address of the u16 trigger group id.
- `event`: Event mask.
- `actor`: Player that caused the event.

Note: The 32-bit width of actorAddress and the range is kept to match the ROM.

### Link_ActivateTrigger

```c
void Link_ActivateTrigger(Trigger *trigger);
```

Fires a trigger, now or through the trigger timer.

Behavior:

- Sets trigger state bit 0x10 and the trigger's world state bit. In world mode 4 a trigger with state bit 0x2 is queued on the trigger timer; any other is dispatched at once.

Parameters:

- `trigger`: Trigger to fire.

### Link_DispatchTriggerExit

```c
void Link_DispatchTriggerExit(WorldTrigger *trigger);
```

Marks a trigger entered and runs its enter or exit handler.

Behavior:

- Sets flag 0x20 on the trigger. When its table byte (active) is 1, dispatches a stack copy with entry (mode) 2 and sound byte (state) 0.

Parameters:

- `trigger`: Trigger record, viewed as a WorldTrigger.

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

Advances an actor's root motion and raises two flag bits.

Behavior:

- Advances the actor's animation root motion, then sets flag bits 0x2000 and 0x100.

Parameters:

- `actor`: Actor to change.

### Link_RequestOwnerTrack

```c
void Link_RequestOwnerTrack(s32 owner, s32 triggerEvent, s32 trackId);
```

Trigger callback that requests a track for the triggering platform.

Behavior:

- In world mode 4 it resets the transition viewport and requests the track resources with the platform as owner. Other modes do nothing.

Parameters:

- `owner`: Address of the owning platform.
- `triggerEvent`: Platform motion state, not used.
- `trackId`: Address of the trigger record, read as the track request ids.

### Link_RequestGlobalTrack

```c
void Link_RequestGlobalTrack(s32 trackId);
```

Trigger callback that requests a track with no owner.

Behavior:

- In world mode 4 it resets the transition viewport and requests the track resources with a null owner. Other modes do nothing.

Parameters:

- `trackId`: Address of the trigger record, read as the track request ids.

### Link_CaptureActorTransform

```c
void Link_CaptureActorTransform(LevelActor *actor, ActorMotionState *transform);
```

Records an actor's position and yaw into a motion state.

Behavior:

- Sets actor flag 0x40000000 and stores position0 and the yaw, converted to float, into the transform's position and height.

Parameters:

- `actor`: Actor to read.
- `transform`: Motion state that receives the values.

### Link_DispatchTriggerAudio

```c
void Link_DispatchTriggerAudio(s32 actorAddress, s32 event, Trigger *trigger);
```

Trigger callback that plays the audio a trigger names.

Behavior:

- A track argument of 256 or more plays that dialog group; a smaller one is passed to SoundElement_SetMusicPlaybackEnabled.

Parameters:

- `actorAddress`: Platform address, not used.
- `event`: Platform motion state, not used.
- `trigger`: Trigger record.

### Link_DeactivateActorState

```c
void Link_DeactivateActorState(struct Shared_Actor *actor, s32 *stateFlags);
```

Trigger callback that switches an actor off.

Behavior:

- Stops the actor's looping sound, sets bit 0x20 in the state word, clears actor weapon flags 0x10000, 0x2000 and 0x100 and releases the scene effect when flag 0x80000 is set.

Parameters:

- `actor`: Actor to shut down.
- `stateFlags`: Actor state word, also the looping sound state.

### Link_PlayTriggerSoundCallback

```c
void Link_PlayTriggerSoundCallback(int platform, int triggerEvent, LinkTriggerRecord *trigger);
```

Trigger callback that plays the trigger's flat sound.

Behavior:

- Plays the trigger's sound id as a non-positional sound.

Parameters:

- `platform`: Navigation platform, not used.
- `triggerEvent`: Platform motion state, not used.
- `trigger`: Trigger record.

### Link_SelectTriggerMusic

```c
void Link_SelectTriggerMusic(struct LinkTriggerRecord *trigger);
```

Secondary trigger callback that toggles music from the trigger.

Behavior:

- Passes the trigger's track argument to SoundElement_SetMusicPlaybackEnabled; 0 fades the music out.

Parameters:

- `trigger`: Trigger record.

### Link_PlayTriggerSound

```c
void Link_PlayTriggerSound(LinkTriggerRecord *trigger);
```

Secondary trigger callback that plays the trigger's flat sound.

Behavior:

- Plays the trigger's sound id as a non-positional sound.

Parameters:

- `trigger`: Trigger record.

### Link_SetTriggerTrackCallback

```c
void Link_SetTriggerTrackCallback(int platform, int triggerEvent, struct LinkTriggerRecord *trigger);
```

Trigger callback that starts a sound track with periodic playback.

Behavior:

- Passes the trigger's track argument to SoundElement_SetTrackAndPeriodicPlayback.

Parameters:

- `platform`: Navigation platform, not used.
- `triggerEvent`: Platform motion state, not used.
- `trigger`: Trigger record.

### Link_SetTriggerTrack

```c
void Link_SetTriggerTrack(struct LinkTriggerRecord *trigger);
```

Secondary trigger callback that starts a sound track with periodic playback.

Behavior:

- Passes the trigger's track argument to SoundElement_SetTrackAndPeriodicPlayback.

Parameters:

- `trigger`: Trigger record.

### Link_ClearActorStateBit

```c
void Link_ClearActorStateBit(struct Shared_Actor *actor);
```

Clears the 0x10000 state bit of an actor.

Behavior:

- Clears bit 0x10000 of the actor's weapon flags.

Parameters:

- `actor`: Actor to change.

### Link_SetActorStateBit

```c
void Link_SetActorStateBit(Shared_Actor *object);
```

Sets the 0x10000 state bit of an actor.

Behavior:

- Sets bit 0x10000 of the actor's weapon flags.

Parameters:

- `object`: Actor to change.

### Link_DispatchMatchingTriggers

```c
void Link_DispatchMatchingTriggers(Trigger *triggers, s32 count, s32 require, s32 enter, s32 exclude, s32 group, struct Player *arg);
```

Matches triggers against event masks and fires those that qualify.

Behavior:

- Outside mode 4 it skips triggers whose world state bit is set. An enter-mask hit without state 0x20 sets 0x40 and runs exit handlers (all of its kind for a nonzero id). Qualifying triggers activate: with an id, once (0x80), lowering the kind counter and activating the kind at zero.

Parameters:

- `triggers`: First trigger of the range.
- `count`: Number of triggers.
- `require`: Mask of which a trigger MUST share a bit, or 0.
- `enter`: Event mask a trigger MUST share a bit with, or 0 to skip.
- `exclude`: Grouped bits present in the event.
- `group`: Grouped bits; a trigger carrying any MUST share one with exclude.
- `arg`: Player that caused the event, or null.

Note: A trigger with state bit 0x10 but not 0x01 never qualifies, and Link_CheckTriggerMessage can veto one.

### Link_CheckTriggerMessage

```c
s32 Link_CheckTriggerMessage(Trigger *trigger, struct Player *player);
```

Tests whether a trigger's message handling lets it fire.

Behavior:

- For a trigger of the active link sequence with a player, table 10 and entry 1, calls Action_ShowTriggerMessage, which may post a message and dialog sound. Every other case passes.

Parameters:

- `trigger`: Trigger to test.
- `player`: Player that caused the event, or null.

Returns: 0 when the message path took the trigger, otherwise 1.

---

## Related

- Uses: [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [navigation_node_and_route_views](../../Include/Common/navigation_node_and_route_views.md), [osviscale](../../Include/Common/osviscale.md), [rec](../../Include/Common/rec.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [trigger_and_float_value_operations](../../Include/Common/trigger_and_float_value_operations.md), [track_drawtrackoverlay](../../Include/Track/track_drawtrackoverlay.md), [link](link.md)
- Used By: none
- Related Blobs: none
