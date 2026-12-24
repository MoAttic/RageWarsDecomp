<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Cache/mutex.md) | [Up](../../../Home.md) | [Next](sequence.md)

# cinema

Source: `Source/Engine/Cinema/cinema.c`

## Data

None.

## Functions

### Cinema_EndSequence

```c
void Cinema_EndSequence(void);
```

Ends the active cinema sequence at once and releases its resource.

Behavior:

- Does nothing unless a sequence is active. Otherwise it runs the completion callback once, closes the sequence once (which releases the owner resource and calls the close callback), releases the owner again if one is set and clears the owner, resource, active, pause and fade request fields.

### Cinema_RequestSequenceFade

```c
void Cinema_RequestSequenceFade(void);
```

Starts fading out the active cinema sequence.

Behavior:

- When a sequence is active, fading is allowed and no fade was requested, sets fadeRequested and loads the fade level from k_cinemaFadeRequestValue_de. CCinema_UpdateSequence then lowers the level and closes the sequence.

### Cinema_IsFadeAllowed

```c
int Cinema_IsFadeAllowed(void);
```

Gates fade requests; this build always permits them.

Behavior:

- Returns a constant and touches no state.

Returns: Always 1.

### Cinema_HasSequenceResource

```c
int Cinema_HasSequenceResource(void);
```

Reports whether a track resource is waiting to be loaded.

Behavior:

- Reads resourceDC, which is -1 when no track is pending.

Returns: 1 when resourceDC is not -1, otherwise 0.

### Cinema_IsSequenceActive

```c
int Cinema_IsSequenceActive(void);
```

Reports whether a cinema sequence is running.

Behavior:

- Reads the active field of the sequence state.

Returns: The active field; 0 when no sequence runs.

### Cinema_IsSequenceInWindow

```c
int Cinema_IsSequenceInWindow(void);
```

Reports whether the active sequence has reached its visible time window.

Behavior:

- Compares the sequence time with the start and end times. Changes nothing.

Returns: 1 when a sequence is active and start <= time <= end, otherwise 0.

### Cinema_HasSequenceEnded

```c
s32 Cinema_HasSequenceEnded(void);
```

Reports whether no sequence time is left to play.

Behavior:

- Compares the sequence time with the end time of an active sequence. Changes nothing.

Returns: 1 when no sequence is active or its time is greater than end, otherwise 0.

### Cinema_IsSequenceIdle

```c
s32 Cinema_IsSequenceIdle(void);
```

Reports whether the cinema system has neither a running sequence nor a pending track.

Behavior:

- Reads the active and pending resource fields.

Returns: 1 when no sequence is active and resourceDC is -1, otherwise 0.

### Cinema_GetPlaybackPauseState

```c
unsigned int Cinema_GetPlaybackPauseState(void);
```

Reports whether the sequence is held paused.

Behavior:

- Reads the state3C pause field of the sequence state.

Returns: 0 while running; non-zero when paused (1 is set at the clip end after an end request).

### Cinema_UpdateSequenceTrack

```c
void Cinema_UpdateSequenceTrack(void *camera);
```

Lets the active sequence drive the camera from its track.

Behavior:

- For an active sequence calls Track_UpdateTrackCamera, which moves the camera while the time is inside the window.

Parameters:

- `camera`: Camera to update.

### Cinema_DrawSequenceOverlay

```c
void Cinema_DrawSequenceOverlay(ScreenRectangle *view);
```

Draws the screen overlay of the active sequence.

Behavior:

- For an active sequence calls Track_DrawTrackOverlay, which appends display list commands.

Parameters:

- `view`: Screen rectangle of the view being drawn.

### Cinema_SetPlaybackFlag

```c
void Cinema_SetPlaybackFlag(void);
```

Raises the global cinema playback flag.

Behavior:

- Writes 1 to g_cinemaPlaybackFlag.

### Cinema_ClearPlaybackFlag

```c
void Cinema_ClearPlaybackFlag(void);
```

Lowers the global cinema playback flag.

Behavior:

- Writes 0 to g_cinemaPlaybackFlag.

### Cinema_GetPlaybackFlag

```c
unsigned int Cinema_GetPlaybackFlag(void);
```

Reads the global cinema playback flag.

Behavior:

- Returns g_cinemaPlaybackFlag without changing it.

Returns: The flag, 1 when set and 0 when clear.

### Cinema_ClearPlaybackPauseState

```c
void Cinema_ClearPlaybackPauseState(void);
```

Releases the pause of the sequence.

Behavior:

- Writes 0 to the state3C pause field.

### Cinema_IsSequenceFlagTwoSet

```c
int Cinema_IsSequenceFlagTwoSet(void);
```

Tests option bit 2 of the sequence while it is in its time window.

Behavior:

- Reads the flags word of the sequence's track entry. Changes nothing.

Returns: 1 when the sequence is inside its window and flag 2 is set, otherwise 0.

### Cinema_GetActiveSettingOne

```c
int Cinema_GetActiveSettingOne(void);
```

Reads the second setting word of the active sequence.

Behavior:

- Returns spec.settings[1] of the sequence state while a sequence is active. Changes nothing.

Returns: The setting word, or 0 when no sequence is active.

### Cinema_GetActiveSettingZero

```c
int Cinema_GetActiveSettingZero(void);
```

Reads the first setting word of the active sequence.

Behavior:

- Returns spec.settings[0] of the sequence state while a sequence is active. Changes nothing.

Returns: The setting word, or 0 when no sequence is active.

### Cinema_SetLetterboxState

```c
void Cinema_SetLetterboxState(void *letterboxEnabled);
```

Turns the letterbox bands of the sequence overlay on or off.

Behavior:

- Writes g_cinemaLetterboxEnabled, which the track overlay tests before drawing the bands.

Parameters:

- `letterboxEnabled`: Zero hides the bands, any other value shows them.

### Cinema_GetSequenceResponse

```c
f32 Cinema_GetSequenceResponse(void);
```

Supplies the camera field of view while a sequence may override it.

Behavior:

- Returns k_cinemaInactiveResponse_de when no sequence is active. Otherwise returns the stored response when it is above k_cinemaResponseThreshold_de, else the value Track_EvaluateTrackScalar reads from the track at the sequence time.

Returns: The vertical field of view used by the camera.

### Cinema_SetResponse

```c
void Cinema_SetResponse(float responseValue);
```

Overrides the field of view of the sequence.

Behavior:

- Writes the response field of the sequence state.

Parameters:

- `responseValue`: Field of view; a value not above k_cinemaResponseThreshold_de leaves the track in control.

### Cinema_ClearResponse

```c
void Cinema_ClearResponse(void);
```

Removes the field of view override.

Behavior:

- Writes 0.0 to the response field.

### Cinema_SetLoopMode

```c
void Cinema_SetLoopMode(int loopMode);
```

Selects whether the sequence loops at its clip end.

Behavior:

- Writes loopBounds[0] of the sequence state.

Parameters:

- `loopMode`: 1 loops the sequence, 0 plays it once.

### Cinema_ResetViewport

```c
void Cinema_ResetViewport(void);
```

Restores the sequence view rectangle to the full HUD reference screen.

Behavior:

- Sets the stored width and height from the HUD reference viewport and the left and top offsets to 0. The camera takes them when the sequence scene starts.

### Cinema_SetViewport

```c
void Cinema_SetViewport(int viewportWidth, int viewportHeight, int viewportLeft, int viewportTop);
```

Sets the view rectangle the next sequence scene gives the camera.

Behavior:

- Stores the four values in loopBounds[1] to loopBounds[4] of the sequence state.

Parameters:

- `viewportWidth`: View width in screen units.
- `viewportHeight`: View height in screen units.
- `viewportLeft`: Left offset of the view.
- `viewportTop`: Top offset of the view.

### Cinema_AddMessage

```c
void Cinema_AddMessage(int goal);
```

Pointer hazard: Neither the slot count nor the string length is checked; a sixth message or a long string overwrites the following state.

Queues a text line on the sequence.

Behavior:

- Copies the string into the next of the five 0x28-byte message slots and raises the message count.

Parameters:

- `goal`: Address of a zero-terminated string; MUST fit in 0x28 bytes including the terminator.

### Cinema_ClearMessageCount

```c
void Cinema_ClearMessageCount(void);
```

Empties the sequence message queue.

Behavior:

- Writes 0 to the message count; the slot text is left in place.

### Cinema_GetScaledSequenceValue

```c
float Cinema_GetScaledSequenceValue(void);
```

Supplies the camera far plane distance of the sequence.

Behavior:

- Multiplies the track entry's scaleA0 by g_cinemaTrackScalarScale. Changes nothing and does not test whether a sequence is active.

Returns: The scaled distance.

### Cinema_GetSequenceProperty

```c
unsigned int Cinema_GetSequenceProperty(void);
```

Supplies the color word of the sequence's track entry to the camera.

Behavior:

- Reads the last word of the track entry. Does not test whether a sequence is active.

Returns: The word.

### Cinema_GetSequenceRequest

```c
s32 Cinema_GetSequenceRequest(void);
```

Identifies which track request the sequence state last accepted.

Behavior:

- Reads the requestE0 field.

Returns: The request id, or -1 after initialization with none requested.

### Cinema_NoOperation

```c
static void Cinema_NoOperation(void);
```

Placeholder for an empty function of the original that has no symbol of its own.

Behavior:

- Returns at once and touches no state.

### Cinema_ReleaseSequenceContext

```c
void Cinema_ReleaseSequenceContext(void);
```

Drops the sequence without running any of its callbacks.

Behavior:

- Releases the owner resource when one is held and clears the owner, resource, active, pause and fade request fields.

### Cinema_InitializeSequenceOnce

```c
void Cinema_InitializeSequenceOnce(s32 sequenceMode);
```

Runs the sequence completion callback if it has not yet run.

Behavior:

- When initialized44 is 0, takes callback10 out of the state and calls it if set, then sets initialized44 to 1.

Parameters:

- `sequenceMode`: Not read.

### Cinema_CloseSequenceOnce

```c
void Cinema_CloseSequenceOnce(void);
```

Pointer hazard: A stored onClose may expect the context as an argument but is called with none; every requester passes 0, so the slot is never set.

Releases the sequence and fires its close callback exactly once.

Behavior:

- Does nothing when closed is set. Otherwise it releases the owner resource, clears the owner, resource, active, pause and fade request fields, takes onClose out of the state and calls it if set, and sets closed to 1.

### Cinema_AdvanceSequenceTime

```c
void Cinema_AdvanceSequenceTime(void);
```

Steps the active sequence clock by one frame.

Behavior:

- Does nothing when no sequence is active; a paused sequence only copies time to time20. Otherwise it saves the previous time, adds g_frameElapsedTime * g_cinemaTimeScale and enters the sequence scene once start is reached. At clipEnd a looping sequence wraps by the clip end; otherwise the time is held there and a pending end request turns into a pause.

### Cinema_GetSequenceActiveState

```c
int Cinema_GetSequenceActiveState(void);
```

Reads the active field of the sequence state.

Behavior:

- Returns the same value as Cinema_IsSequenceActive. Changes nothing.

Returns: The active field; 0 when no sequence runs.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
