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

Returns the sound group of a descriptor.

Behavior:

- Reads the group field.

Parameters:

- `soundDescriptor`: Sound descriptor.

Returns: The group.

### SoundInfo_GetSample

```c
short SoundInfo_GetSample(void *desc);
```

Returns the sample id of a descriptor.

Behavior:

- Reads the sample field.

Parameters:

- `desc`: Sound descriptor.

Returns: The sample id.

### SoundInfo_GetPriority

```c
int SoundInfo_GetPriority(void *object);
```

Return the sound's playback priority.

Behavior:

- Reads the priority field.

Parameters:

- `object`: Sound descriptor.

Returns: The priority.

### SoundInfo_GetMode

```c
int SoundInfo_GetMode(SoundDescriptor *note);
```

Return the sound's playback mode.

Behavior:

- Reads the mode field.

Parameters:

- `note`: Sound descriptor.

Returns: The mode.

### SoundInfo_GetPitchPresetId

```c
int SoundInfo_GetPitchPresetId(char *object);
```

Return the pitch preset id of the sound.

Behavior:

- Reads the pitch preset field.

Parameters:

- `object`: Sound descriptor.

Returns: The preset id.

### SoundInfo_GetPreset

```c
short SoundInfo_GetPreset(void *soundDescriptor);
```

Returns the preset of a descriptor.

Behavior:

- Reads the preset field.

Parameters:

- `soundDescriptor`: Sound descriptor.

Returns: The preset.

### SoundInfo_GetPan

```c
unsigned int SoundInfo_GetPan(void *soundDescriptor);
```

Return the stereo pan, stored in the top two bits of the flags halfword.

Behavior:

- Returns the flag word shifted right by 14 bits.

Parameters:

- `soundDescriptor`: Sound descriptor.

Returns: The pan mode.

### SoundInfo_GetPitch

```c
signed char SoundInfo_GetPitch(void *desc);
```

Returns the pitch of a descriptor.

Behavior:

- Reads the pitch field.

Parameters:

- `desc`: Sound descriptor.

Returns: The pitch.

### SoundInfo_GetEnvelopeFlag

```c
signed char SoundInfo_GetEnvelopeFlag(void *object);
```

Return the envelope flag byte of the sound.

Behavior:

- Reads the envelope flag field.

Parameters:

- `object`: Sound descriptor.

Returns: The envelope flag.

### SoundInfo_GetYaw

```c
int SoundInfo_GetYaw(void *object);
```

Return the sound's yaw.

Behavior:

- Reads the yaw field.

Parameters:

- `object`: Sound descriptor.

Returns: The yaw.

### SoundInfo_GetFlags

```c
unsigned short SoundInfo_GetFlags(void *soundDescriptor);
```

Returns the flags of a descriptor.

Behavior:

- Returns the flag word masked to its low 14 bits.

Parameters:

- `soundDescriptor`: Sound descriptor.

Returns: The flags.

### SoundInfo_GetX

```c
short SoundInfo_GetX(SoundDescriptor *controller);
```

Returns the x field of a descriptor.

Behavior:

- Reads the x field.

Parameters:

- `controller`: Sound descriptor.

Returns: The x value.

### SoundInfo_GetY

```c
int SoundInfo_GetY(SoundDescriptor *object);
```

Return the sound's Y position.

Behavior:

- Reads the y field.

Parameters:

- `object`: Sound descriptor.

Returns: The y value.

### SoundInfo_GetReservedHalf

```c
int SoundInfo_GetReservedHalf(void *soundDescriptor);
```

Return the reserved halfword of the sound descriptor.

Behavior:

- Reads the reserved half word field.

Parameters:

- `soundDescriptor`: Sound descriptor.

Returns: The reserved value.

---

## Related

- Uses: [Include/Game/soundinfo](../../../Include/Game/soundinfo.md)
- Used By: none
- Related Blobs: none
