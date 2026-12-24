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

Returns the cinema sequence state to idle.

Behavior:

- Zeroes the resource, callback, timing, fade, request and position fields of the sequence state, sets targetD8, resourceDC, requestE0 and the first two reserved elements to -1, then resets the view rectangle to the whole HUD viewport and the message count to 0. The loaded track record and the message text are not cleared.

### CCinema_EnterSequenceScene

```c
void CCinema_EnterSequenceScene(void);
```

Starts the scene of the current cinema sequence once.

Behavior:

- Returns when the sequence already started. For a pending track it resets the lead player's controller motion and weapon spin, gathers the cameras' screen messages and frees the rumble nodes. A new target id other than the active one loads that target's level resources. It then records the track request state, marks the sequence started, clears the target id and copies the stored view rectangle into the first gameplay camera.

### CCinema_ProcessPendingTrack

```c
s32 CCinema_ProcessPendingTrack(void);
```

Loads the track the sequence state has pending and advances it one step.

Behavior:

- With resourceDC at -1 it does nothing. Otherwise it loads that track sequence and clears the id. An active unpaused sequence adds the scaled frame time, enters the scene past its start time and, past its clip end, wraps when looping or holds there. The track item events then run.

Returns: 1 when a pending track was processed, otherwise 0.

### CCinema_UpdateSequence

```c
void CCinema_UpdateSequence(void);
```

Advances the current cinema sequence once per new frame.

Behavior:

- Returns when this frame was already updated. With no track to load it steps an active unpaused sequence and runs the track item events. A fade that drops below -0.5 closes the sequence and releases its resource. Otherwise a non-looping sequence with the game not busy or paused fires its completion callback past the end time and, past the clip end, releases its resource and fires its close callback. An active sequence sets the resource activity state to 10.

Note: CCinema_ProcessPendingTrack is called again between the steps, so a track requested by a callback loads in the same frame.

### CCinema_DrawMessages

```c
void CCinema_DrawMessages(void);
```

Draws the queued cinema messages as centered lines of text.

Behavior:

- Draws nothing when no message is queued. Otherwise it sets up text rendering, sets the HUD text shadow offset to one pixel and draws the lines from y 180 on screens taller than 222 lines and y 110 otherwise, 26 scaled pixels apart. The first line and the later lines use different text scales. It changes the HUD text scale.

### CCinema_RequestTrackWithCallbacks

```c
s32 CCinema_RequestTrackWithCallbacks(s32 requestId, ContextCallback requestContextCallback, VoidCallback completionCallback);
```

Pointer hazard: A stored context callback becomes the close callback, which CCinema_UpdateSequence calls with no argument.

Requests a track and registers what to run when it is reached.

Behavior:

- Requests the track by key. When the sequence state then holds that key, it stores both callbacks for the track load to pick up. Otherwise it at once calls the context callback with the sequence state and then the completion callback, each when given.

Parameters:

- `requestId`: Track request key.
- `requestContextCallback`: Callback that takes the sequence state, or 0.
- `completionCallback`: Callback with no arguments, or 0.

Returns: The result of Track_RequestTrackByKey: the state's target id, or 0 when cinema playback is off.

---

## Related

- Uses: [collision_sweep_views](../../../Include/Camera/collision_sweep_views.md), [game_session](../../../Include/Common/game_session.md), [teammenu](../../../Include/Menu/teammenu.md)
- Used By: none
- Related Blobs: none
