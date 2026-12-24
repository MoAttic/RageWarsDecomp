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

Read the word from the globally selected record.

Behavior:

- Does nothing unless a sequence is active. It runs the one time initialization and close of the sequence, releases the owner's cached resource and clears the owner, resource, active, pause and fade request fields.

### Cinema_RequestSequenceFade

```c
void Cinema_RequestSequenceFade(void);
```

Requests the fade of the active sequence.

Behavior:

- When a sequence is active, fading is allowed and no fade was requested yet, it sets the fade request flag and stores the fade value.

### Cinema_IsFadeAllowed

```c
int Cinema_IsFadeAllowed(void);
```

Return the constant success result used by callers.

Behavior:

- Always returns 1.

Returns: 1.

### Cinema_HasSequenceResource

```c
int Cinema_HasSequenceResource(void);
```

Tests whether the sequence has a resource.

Behavior:

- Returns whether the resource word is different from -1.

Returns: 1 when a resource is set, otherwise 0.

### Cinema_IsSequenceActive

```c
int Cinema_IsSequenceActive(void);
```

Tests whether a sequence is active.

Behavior:

- Returns the active flag of the sequence state.

Returns: The active flag.

### Cinema_IsSequenceInWindow

```c
int Cinema_IsSequenceInWindow(void);
```

Tests whether the sequence time is inside its start and end window.

Behavior:

- Returns 1 for an active sequence whose time is between its start and end, inclusive.

Returns: 1 or 0.

### Cinema_HasSequenceEnded

```c
s32 Cinema_HasSequenceEnded(void);
```

Tests whether the active sequence ran past its end.

Behavior:

- For an active sequence returns whether its time is beyond the end, and 0 for an inactive one.

Returns: 1 or 0.

### Cinema_IsSequenceIdle

```c
s32 Cinema_IsSequenceIdle(void);
```

Tests whether the sequence system is idle.

Behavior:

- Returns 1 when no sequence is active and no sequence resource is held.

Returns: 1 or 0.

### Cinema_GetPlaybackPauseState

```c
unsigned int Cinema_GetPlaybackPauseState(void);
```

Return the word of the current global object.

Behavior:

- Reads the pause field of the sequence state.

Returns: The pause state.

### Cinema_UpdateSequenceTrack

```c
void Cinema_UpdateSequenceTrack(void *camera);
```

Updates the camera track of the active sequence.

Behavior:

- For an active sequence it forwards the camera to Track_UpdateTrackCamera.

Parameters:

- `camera`: Camera to update.

### Cinema_DrawSequenceOverlay

```c
void Cinema_DrawSequenceOverlay(ScreenRectangle *view);
```

Draws the overlay of the active sequence.

Behavior:

- For an active sequence it draws the track overlay in the view.

Parameters:

- `view`: View rectangle.

### Cinema_SetPlaybackFlag

```c
void Cinema_SetPlaybackFlag(void);
```

Set the global word to one.

Behavior:

- Stores 1 in the playback flag.

### Cinema_ClearPlaybackFlag

```c
void Cinema_ClearPlaybackFlag(void);
```

Clears the playback flag.

Behavior:

- Stores 0 in the playback flag.

### Cinema_GetPlaybackFlag

```c
unsigned int Cinema_GetPlaybackFlag(void);
```

Return the current global object word.

Behavior:

- Reads the playback flag.

Returns: The flag.

### Cinema_ClearPlaybackPauseState

```c
void Cinema_ClearPlaybackPauseState(void);
```

Clears the playback pause state.

Behavior:

- Stores 0 in the pause field of the sequence state.

### Cinema_IsSequenceFlagTwoSet

```c
int Cinema_IsSequenceFlagTwoSet(void);
```

Tests flag 2 of the sequence in its window.

Behavior:

- Returns 0 outside the sequence window, otherwise whether flag 2 of the sequence spec is set.

Returns: 1 or 0.

### Cinema_GetActiveSettingOne

```c
int Cinema_GetActiveSettingOne(void);
```

Returns the second setting of the active sequence.

Behavior:

- Returns settings entry 1 of the sequence spec while a sequence is active, and 0 otherwise.

Returns: The setting.

### Cinema_GetActiveSettingZero

```c
int Cinema_GetActiveSettingZero(void);
```

Returns the first setting of the active sequence.

Behavior:

- Returns settings entry 0 of the sequence spec while a sequence is active, and 0 otherwise.

Returns: The setting.

### Cinema_SetLetterboxState

```c
void Cinema_SetLetterboxState(void *letterboxEnabled);
```

Sets the letterbox state.

Behavior:

- Stores the value in the letterbox flag.

Parameters:

- `letterboxEnabled`: Letterbox value.

### Cinema_GetSequenceResponse

```c
f32 Cinema_GetSequenceResponse(void);
```

Returns the response value of the sequence.

Behavior:

- Returns the inactive default while no sequence is active. When the stored response is not above the threshold it returns the track scalar at the sequence time, otherwise the stored response.

Returns: The response.

### Cinema_SetResponse

```c
void Cinema_SetResponse(float responseValue);
```

Sets the response value.

Behavior:

- Stores the value in the sequence state.

Parameters:

- `responseValue`: Response value.

### Cinema_ClearResponse

```c
void Cinema_ClearResponse(void);
```

Clears the response value.

Behavior:

- Stores 0.0 in the response field.

### Cinema_SetLoopMode

```c
void Cinema_SetLoopMode(int loopMode);
```

Sets the loop mode of the sequence.

Behavior:

- Stores the mode in the first loop bound entry.

Parameters:

- `loopMode`: Loop mode, 1 to loop.

### Cinema_ResetViewport

```c
void Cinema_ResetViewport(void);
```

Copy a two-word record into the global record and clear two trailing fields.

Behavior:

- Sets the width and height from the HUD reference viewport and the left and top to 0.

### Cinema_SetViewport

```c
void Cinema_SetViewport(int viewportWidth, int viewportHeight, int viewportLeft, int viewportTop);
```

Store four incoming words into the global record's tail fields.

Behavior:

- Stores the width, height, left and top in the loop bound entries.

Parameters:

- `viewportWidth`: Width.
- `viewportHeight`: Height.
- `viewportLeft`: Left edge.
- `viewportTop`: Top edge.

### Cinema_AddMessage

```c
void Cinema_AddMessage(int goal);
```

Adds a message to the sequence.

Behavior:

- Copies the string into the next message slot and raises the message count.

Parameters:

- `goal`: Message string address.

### Cinema_ClearMessageCount

```c
void Cinema_ClearMessageCount(void);
```

Clears the message count.

Behavior:

- Stores 0 in the message count.

### Cinema_GetScaledSequenceValue

```c
float Cinema_GetScaledSequenceValue(void);
```

Returns a scaled value of the sequence spec.

Behavior:

- Returns the spec's scale value times the track scale constant.

Returns: The scaled value.

### Cinema_GetSequenceProperty

```c
unsigned int Cinema_GetSequenceProperty(void);
```

Return the word of the current global object.

Behavior:

- Reads the spec's property word.

Returns: The property.

### Cinema_GetSequenceRequest

```c
s32 Cinema_GetSequenceRequest(void);
```

Returns the request word of the sequence.

Behavior:

- Reads the request field of the sequence state.

Returns: The request.

### Cinema_NoOperation

```c
static void Cinema_NoOperation(void);
```

Does nothing. It stands for a function of the original that has an empty body.

### Cinema_ReleaseSequenceContext

```c
void Cinema_ReleaseSequenceContext(void);
```

Releases the owner of the sequence.

Behavior:

- Releases the owner's cached resource when one is held and clears the owner, resource, active, pause and fade request fields.

### Cinema_InitializeSequenceOnce

```c
void Cinema_InitializeSequenceOnce(s32 sequenceMode);
```

Runs the sequence completion callback once.

Behavior:

- When the sequence is not yet marked initialized, it clears and calls the stored callback if there is one, and marks the sequence initialized.

Parameters:

- `sequenceMode`: Unused.

### Cinema_CloseSequenceOnce

```c
void Cinema_CloseSequenceOnce(void);
```

Closes the sequence once.

Behavior:

- Does nothing when already closed. Otherwise it releases the owner's resource, clears the owner, resource, active, pause and fade request fields, calls the close callback when one is stored and marks the sequence closed.

### Cinema_AdvanceSequenceTime

```c
void Cinema_AdvanceSequenceTime(void);
```

Read the word from the globally selected record.

Behavior:

- For an active sequence that is not paused it saves the previous time, adds the frame time scaled and enters the sequence scene once the start is reached. At the clip end it wraps the time for a looping sequence, otherwise clamps it and raises the pause state when an end was requested. A paused sequence keeps its time.

### Cinema_GetSequenceActiveState

```c
int Cinema_GetSequenceActiveState(void);
```

Returns the active state of the sequence.

Behavior:

- Returns the active flag of the sequence state.

Returns: The active flag.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
