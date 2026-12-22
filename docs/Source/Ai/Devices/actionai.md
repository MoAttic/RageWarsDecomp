<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../weaponshake.md) | [Up](../../../Home.md) | [Next](actionhit.md)

# actionai

Source: `Source/Ai/Devices/actionai.c`

## Data

### struct ActionFadeInput

```c
struct ActionFadeInput
```

No docblock yet.

## Functions

### Action_UpdateBreakableProximity

```c
void Action_UpdateBreakableProximity(u8 *self, u8 *hit);
```

No docblock yet.

### Action_ShowTriggerMessage

```c
s32 Action_ShowTriggerMessage(struct NavigationPlatform *object, ActorMotionState *guard, struct Player *player);
```

No docblock yet.

### Actionai_CopyTrackBytes

```c
void Actionai_CopyTrackBytes(char *ownerRecord, char *eventRecord);
```

Run the object's optional update hook, then copy one of two byte pairs into the record header.

### Actionai_InitBreakableMotion

```c
void Actionai_InitBreakableMotion(LevelActor *actor, ActorMotionState *motionState);
```

No docblock yet.

### Action_ActivateBreakableState

```c
void Action_ActivateBreakableState(SharedPlayer *actor, void *state);
```

Update actor state and clear flags for the relevant actor classes.

### Actionai_UpdateTriggerFlag

```c
s32 Actionai_UpdateTriggerFlag(LevelActor *actor);
```

No docblock yet.

### Action_ClearBreakableState

```c
void Action_ClearBreakableState(void *actor, void *actorMotionState);
```

No docblock yet.

### Actionai_UpdateHealthFlag

```c
s32 Actionai_UpdateHealthFlag(LevelActor *actor);
```

No docblock yet.

### Action_SetBreakableState

```c
void Action_SetBreakableState(void *actor);
```

No docblock yet.

### Actionai_SetDrawHandler

```c
void Actionai_SetDrawHandler(void *ownerActor, void *motionState);
```

No docblock yet.

### Actionai_ClearMotionFlags

```c
void Actionai_ClearMotionFlags(LevelActor *object);
```

Clear two flag groups when the object's tracked value exceeds a tunable.

### Action_RequestStateOn

```c
void Action_RequestStateOn(void *actor, void *eventSource);
```

No docblock yet.

### Actionai_EnableTrigger

```c
void Actionai_EnableTrigger(Trigger *trigger);
```

No docblock yet.

### Action_RequestStateOff

```c
void Action_RequestStateOff(void *actor, void *eventSource);
```

No docblock yet.

### Actionai_DisableTrigger

```c
void Actionai_DisableTrigger(Trigger *trigger);
```

No docblock yet.

### Actionai_DrawFadedActor

```c
void Actionai_DrawFadedActor(LevelActor *actor, struct ActionFadeInput *input, Lookup *lookup);
```

No docblock yet.

---

## Related

- Uses: [playerai_findtransientplayer](../../../Include/Ai/Player/playerai_findtransientplayer.md), [breakable_hits](../../../Include/Common/breakable_hits.md), [game_session](../../../Include/Common/game_session.md), [gameplay_sound_table](../../../Include/Common/gameplay_sound_table.md), [listheader](../../../Include/Common/listheader.md), [navigation_node_and_route_views](../../../Include/Common/navigation_node_and_route_views.md), [obj](../../../Include/Common/obj.md), [material_color_and_fog_views](../../../Include/Render/material_color_and_fog_views.md)
- Used By: none
- Related Blobs: none
