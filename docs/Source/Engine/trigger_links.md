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

No docblock yet.

### Link_DispatchActorLinks

```c
void Link_DispatchActorLinks(struct Shared_Actor *actor, s32 event, void *context);
```

No docblock yet.

### Link_DispatchObjectLinks

```c
void Link_DispatchObjectLinks(s32 actorAddress, s32 event, void *actor);
```

No docblock yet.

### Link_ActivateTrigger

```c
void Link_ActivateTrigger(TriggerActivationView *trigger);
```

No docblock yet.

### Link_DispatchTriggerExit

```c
void Link_DispatchTriggerExit(WorldTrigger *trigger);
```

No docblock yet.

### Link_ClearActorFlagMask

```c
void Link_ClearActorFlagMask(struct LevelActor *object);
```

No docblock yet.

### Link_SetActorFlagMask

```c
void Link_SetActorFlagMask(LevelActor *actor);
```

No docblock yet.

### Link_RequestOwnerTrack

```c
void Link_RequestOwnerTrack(s32 owner, s32 triggerEvent, s32 trackId);
```

No docblock yet.

### Link_RequestGlobalTrack

```c
void Link_RequestGlobalTrack(s32 trackId);
```

No docblock yet.

### Link_CaptureActorTransform

```c
void Link_CaptureActorTransform(TriggerActorTransformView *actor, TriggerTargetTransformView *transform);
```

No docblock yet.

### Link_DispatchTriggerAudio

```c
void Link_DispatchTriggerAudio(s32 actorAddress, s32 event, Trigger *trigger);
```

No docblock yet.

### Link_DeactivateActorState

```c
void Link_DeactivateActorState(struct Shared_Actor *actor, s32 *stateFlags);
```

No docblock yet.

### Link_PlayTriggerSoundCallback

```c
void Link_PlayTriggerSoundCallback(int platform, int triggerEvent, LinkTriggerRecord *trigger);
```

No docblock yet.

### Link_SelectTriggerMusic

```c
void Link_SelectTriggerMusic(struct LinkTriggerRecord *trigger);
```

No docblock yet.

### Link_PlayTriggerSound

```c
void Link_PlayTriggerSound(LinkTriggerRecord *trigger);
```

No docblock yet.

### Link_SetTriggerTrackCallback

```c
void Link_SetTriggerTrackCallback(int platform, int triggerEvent, struct LinkTriggerRecord *trigger);
```

No docblock yet.

### Link_SetTriggerTrack

```c
void Link_SetTriggerTrack(struct LinkTriggerRecord *trigger);
```

No docblock yet.

### Link_ClearActorStateBit

```c
void Link_ClearActorStateBit(struct Shared_Actor *actor);
```

No docblock yet.

### Link_SetActorStateBit

```c
void Link_SetActorStateBit(Shared_Actor *object);
```

Set flag 0x10000 in the word.

### Link_DispatchMatchingTriggers

```c
void Link_DispatchMatchingTriggers(Trigger *triggers, s32 count, s32 require, s32 enter, s32 exclude, s32 group, struct Player *arg);
```

No docblock yet.

### Link_CheckTriggerMessage

```c
s32 Link_CheckTriggerMessage(LinkTriggerMessageView *trigger, struct Player *player);
```

No docblock yet.

---

## Related

- Uses: [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [navigation_node_and_route_views](../../Include/Common/navigation_node_and_route_views.md), [runtime_declarations](../../Include/Common/runtime_declarations.md), [trigger_and_float_value_operations](../../Include/Common/trigger_and_float_value_operations.md), [track_drawtrackoverlay](../../Include/Track/track_drawtrackoverlay.md), [link](link.md)
- Used By: none
- Related Blobs: none
