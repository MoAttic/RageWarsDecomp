<!-- cakeunbake:generated, do not edit by hand -->

[Prev](smp_flicker.md) | [Up](../../../../Home.md) | [Next](smp_list.md)

# smp_frameanim

Source: `Source/Ui/Tsmos/Smp/smp_frameanim.c`

## Data

None.

## Functions

### SmpFrameAnim_UpdateFrameSequence

```c
s32 SmpFrameAnim_UpdateFrameSequence(struct FrameSequence *sequence, s32 eventId, s32 elapsed);
```

No docblock yet.

### SmpFrameAnim_RegisterFrameAnimClass

```c
void SmpFrameAnim_RegisterFrameAnimClass(void);
```

No docblock yet.

### SmpFrameAnim_CreateFrameSequence

```c
Animation *SmpFrameAnim_CreateFrameSequence(s32 id, s32 *frames);
```

No docblock yet.

### SmpFrameAnim_SetSequenceFrame

```c
void SmpFrameAnim_SetSequenceFrame(struct FrameSequence *sequence, s32 frame);
```

No docblock yet.

### SmpFrameAnim_SetSequenceDuration

```c
void SmpFrameAnim_SetSequenceDuration(struct FrameSequence *sequence, s32 duration);
```

No docblock yet.

### SmpFrameAnim_GetSequenceFrame

```c
s32 SmpFrameAnim_GetSequenceFrame(struct FrameSequence *sequence);
```

No docblock yet.

### SmpFrameAnim_GetFrameCount

```c
s32 SmpFrameAnim_GetFrameCount(struct FrameSequence *sequence);
```

No docblock yet.

### SmpFrameAnim_SetLoopCount

```c
void SmpFrameAnim_SetLoopCount(struct FrameSequence *sequence, s32 loops);
```

No docblock yet.

### SmpFrameAnim_GetLoopCount

```c
s32 SmpFrameAnim_GetLoopCount(struct FrameSequence *sequence);
```

No docblock yet.

### SmpFrameAnim_AddSequenceFlags

```c
void SmpFrameAnim_AddSequenceFlags(struct FrameSequence *sequence, s32 bits);
```

No docblock yet.

### SmpFrameAnim_ClearSequenceFlags

```c
void SmpFrameAnim_ClearSequenceFlags(struct FrameSequence *sequence, s32 bits);
```

No docblock yet.

### SmpFrameAnim_HasSequenceFlags

```c
s32 SmpFrameAnim_HasSequenceFlags(struct FrameSequence *sequence, s32 bits);
```

No docblock yet.

### SmpFrameAnim_DispatchEvent

```c
s32 SmpFrameAnim_DispatchEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

No docblock yet.

### SmpFrameAnim_IgnoreEvent

```c
void SmpFrameAnim_IgnoreEvent(s32 widget, struct Triple eventData);
```

No docblock yet.

### SmpFrameAnim_DestroyController

```c
s32 SmpFrameAnim_DestroyController(void *allocation);
```

No docblock yet.

---

## Related

- Uses: [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [resmgr_string_memory](../../../../Include/Resmgr/resmgr_string_memory.md)
- Used By: none
- Related Blobs: none
