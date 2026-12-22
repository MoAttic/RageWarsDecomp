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

### Cinema_RequestSequenceFade

```c
void Cinema_RequestSequenceFade(void);
```

No docblock yet.

### Cinema_IsFadeAllowed

```c
int Cinema_IsFadeAllowed(void);
```

Return the constant success result used by callers.

### Cinema_HasSequenceResource

```c
int Cinema_HasSequenceResource(void);
```

No docblock yet.

### Cinema_IsSequenceActive

```c
int Cinema_IsSequenceActive(void);
```

No docblock yet.

### Cinema_IsSequenceInWindow

```c
int Cinema_IsSequenceInWindow(void);
```

No docblock yet.

### Cinema_HasSequenceEnded

```c
s32 Cinema_HasSequenceEnded(void);
```

No docblock yet.

### Cinema_IsSequenceIdle

```c
s32 Cinema_IsSequenceIdle(void);
```

No docblock yet.

### Cinema_GetPlaybackPauseState

```c
unsigned int Cinema_GetPlaybackPauseState(void);
```

Return the word of the current global object.

### Cinema_UpdateSequenceTrack

```c
void Cinema_UpdateSequenceTrack(void *camera);
```

No docblock yet.

### Cinema_DrawSequenceOverlay

```c
void Cinema_DrawSequenceOverlay(ScreenRectangle *view);
```

No docblock yet.

### Cinema_SetPlaybackFlag

```c
void Cinema_SetPlaybackFlag(void);
```

Set the global word to one.

### Cinema_ClearPlaybackFlag

```c
void Cinema_ClearPlaybackFlag(void);
```

No docblock yet.

### Cinema_GetPlaybackFlag

```c
unsigned int Cinema_GetPlaybackFlag(void);
```

Return the current global object word.

### Cinema_ClearPlaybackPauseState

```c
void Cinema_ClearPlaybackPauseState(void);
```

No docblock yet.

### Cinema_IsSequenceFlagTwoSet

```c
int Cinema_IsSequenceFlagTwoSet(void);
```

No docblock yet.

### Cinema_GetActiveSettingOne

```c
int Cinema_GetActiveSettingOne(void);
```

No docblock yet.

### Cinema_GetActiveSettingZero

```c
int Cinema_GetActiveSettingZero(void);
```

No docblock yet.

### Cinema_SetLetterboxState

```c
void Cinema_SetLetterboxState(void *letterboxEnabled);
```

No docblock yet.

### Cinema_GetSequenceResponse

```c
f32 Cinema_GetSequenceResponse(void);
```

No docblock yet.

### Cinema_SetResponse

```c
void Cinema_SetResponse(float responseValue);
```

No docblock yet.

### Cinema_ClearResponse

```c
void Cinema_ClearResponse(void);
```

No docblock yet.

### Cinema_SetLoopMode

```c
void Cinema_SetLoopMode(int loopMode);
```

No docblock yet.

### Cinema_ResetViewport

```c
void Cinema_ResetViewport(void);
```

Copy a two-word record into the global record and clear two trailing fields.

### Cinema_SetViewport

```c
void Cinema_SetViewport(int viewportWidth, int viewportHeight, int viewportLeft, int viewportTop);
```

Store four incoming words into the global record's tail fields.

### Cinema_AddMessage

```c
void Cinema_AddMessage(int goal);
```

No docblock yet.

### Cinema_ClearMessageCount

```c
void Cinema_ClearMessageCount(void);
```

No docblock yet.

### Cinema_GetScaledSequenceValue

```c
float Cinema_GetScaledSequenceValue(void);
```

No docblock yet.

### Cinema_GetSequenceProperty

```c
unsigned int Cinema_GetSequenceProperty(void);
```

Return the word of the current global object.

### Cinema_GetSequenceRequest

```c
s32 Cinema_GetSequenceRequest(void);
```

No docblock yet.

### Cinema_NoOperation

```c
static void Cinema_NoOperation(void);
```

No docblock yet.

### Cinema_ReleaseSequenceContext

```c
void Cinema_ReleaseSequenceContext(void);
```

No docblock yet.

### Cinema_InitializeSequenceOnce

```c
void Cinema_InitializeSequenceOnce(s32 sequenceMode);
```

No docblock yet.

### Cinema_CloseSequenceOnce

```c
void Cinema_CloseSequenceOnce(void);
```

No docblock yet.

### Cinema_AdvanceSequenceTime

```c
void Cinema_AdvanceSequenceTime(void);
```

Read the word from the globally selected record.

### Cinema_GetSequenceActiveState

```c
int Cinema_GetSequenceActiveState(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
