<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sequencer.md) | [Up](../../../Home.md) | [Next](../Cache/cache.md)

# soundinfo

Source: `Source/Engine/Audio/soundinfo.c`

## Data

None.

## Functions

### SoundInfo_GetGroup

```c
short SoundInfo_GetGroup(void *soundDescriptor);
```

No docblock yet.

### SoundInfo_GetSample

```c
short SoundInfo_GetSample(void *desc);
```

No docblock yet.

### SoundInfo_GetPriority

```c
int SoundInfo_GetPriority(void *object);
```

Return the sound's playback priority.

### SoundInfo_GetMode

```c
int SoundInfo_GetMode(SoundDescriptor *note);
```

Return the sound's playback mode.

### SoundInfo_GetPitchPresetId

```c
int SoundInfo_GetPitchPresetId(char *object);
```

Return the pitch preset id of the sound.

### SoundInfo_GetPreset

```c
short SoundInfo_GetPreset(void *soundDescriptor);
```

No docblock yet.

### SoundInfo_GetPan

```c
unsigned int SoundInfo_GetPan(void *soundDescriptor);
```

Return the stereo pan, stored in the top two bits of the flags halfword.

### SoundInfo_GetPitch

```c
signed char SoundInfo_GetPitch(void *desc);
```

No docblock yet.

### SoundInfo_GetEnvelopeFlag

```c
signed char SoundInfo_GetEnvelopeFlag(void *object);
```

Return the envelope flag byte of the sound.

### SoundInfo_GetYaw

```c
int SoundInfo_GetYaw(void *object);
```

Return the sound's yaw.

### SoundInfo_GetFlags

```c
unsigned short SoundInfo_GetFlags(void *soundDescriptor);
```

No docblock yet.

### SoundInfo_GetX

```c
short SoundInfo_GetX(SoundDescriptor *controller);
```

No docblock yet.

### SoundInfo_GetY

```c
int SoundInfo_GetY(SoundDescriptor *object);
```

Return the sound's Y position.

### SoundInfo_GetReservedHalf

```c
int SoundInfo_GetReservedHalf(void *soundDescriptor);
```

Return the reserved halfword of the sound descriptor.

---

## Related

- Uses: [Include/Game/soundinfo](../../../Include/Game/soundinfo.md)
- Used By: none
- Related Blobs: none
