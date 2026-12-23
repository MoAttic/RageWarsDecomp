<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cinema.md) | [Up](../../../Home.md) | [Next](../Instance/gobjinst.md)

# sequence

Source: `Source/Engine/Cinema/sequence.c`

## Data

None.

## Functions

### CCinema_ResetSequenceContext

```c
void CCinema_ResetSequenceContext(void);
```

Clears the cinema sequence state.

Behavior:

- Zeroes every field of the sequence state, sets its target, resource and request ids and two reserved slots to -1, then resets the cinema viewport and the message count.

### CCinema_EnterSequenceScene

```c
void CCinema_EnterSequenceScene(void);
```

Starts the cinema scene of the current sequence once.

Behavior:

- Does nothing when the sequence already started. When a track is pending it resets the lead player's controller motion and weapon spin and the message pools and the rumble pool. When a new target id is set it finds the nearest placed object and loads the level resources for it. It then records whether any track request is pending, marks the sequence started with no target left, and copies the stored view rectangle into the active camera.

### CCinema_ProcessPendingTrack

```c
s32 CCinema_ProcessPendingTrack(void);
```

Loads the track the sequence state has pending.

Behavior:

- Returns 0 when no track is pending. Otherwise it loads the track sequence and clears the pending id. An active sequence steps its time by the frame time unless it is paused, enters the scene once the start time is reached, and loops or holds at the clip end. The track item events then run.

Returns: 1 when a pending track was processed, otherwise 0.

### CCinema_UpdateSequence

```c
void CCinema_UpdateSequence(void);
```

Advances the current cinema sequence once per new frame.

Behavior:

- Runs once per frame. When CCinema_ProcessPendingTrack has no track to load, an active unpaused sequence steps its time by the frame time, starts the scene past its start time, and loops or holds at its end, then the track item events run. A fading sequence loses twice the fade step and, once below -0.5, stops fading and, if active, runs its initialize and close steps and releases its resource. Otherwise an active, unpaused, non-looping sequence with the game not busy or paused fires its completion callback past its end time and, past its clip end, releases its resource and fires its close callback. An active sequence finally marks channel 10 active.

### CCinema_DrawMessages

```c
void CCinema_DrawMessages(void);
```

Draws the queued cinema messages as centered lines of text.

Behavior:

- Draws nothing when no message is queued. Otherwise it scales the text to the screen size, starting at y 180 on tall screens and y 110 on short ones. The first line uses the lead scale and the following lines use the following scale, each 26 pixels apart, with a one pixel text shadow.

### CCinema_RequestTrackWithCallbacks

```c
s32 CCinema_RequestTrackWithCallbacks(s32 requestId, ContextCallback requestContextCallback, VoidCallback completionCallback);
```

Requests a track and registers what to run when it is reached.

Behavior:

- Requests the track by key. When the sequence state already holds that request id, it stores the two callbacks to run later. Otherwise it runs the context callback with the sequence state and then the completion callback at once, each when given.

Parameters:

- `requestId`: Track request key.
- `requestContextCallback`: Callback that takes the sequence state, or 0.
- `completionCallback`: Callback with no arguments, or 0.

Returns: Result of the track request.

---

## Related

- Uses: [collision_sweep_views](../../../Include/Camera/collision_sweep_views.md), [game_session](../../../Include/Common/game_session.md), [teammenu](../../../Include/Menu/teammenu.md)
- Used By: none
- Related Blobs: none
