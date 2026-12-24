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

Returns the sound index that the descriptor plays.

Behavior:

- Reads the group field. Reads the descriptor only; no side effects.

Parameters:

- `soundDescriptor`: SoundDescriptor to read; MUST be non-null.

Returns: The signed 16 bit group value, used by the voice player as the index into the sound bank's first instrument.

### SoundInfo_GetSample

```c
short SoundInfo_GetSample(void *desc);
```

Returns the descriptor's sample field.

Behavior:

- Reads the sample field. Reads the descriptor only; no side effects.

Parameters:

- `desc`: SoundDescriptor to read; MUST be non-null.

Returns: The signed 16 bit sample value.

### SoundInfo_GetPriority

```c
int SoundInfo_GetPriority(void *object);
```

Returns the descriptor's playback priority.

Behavior:

- Reads the priority field. Reads the descriptor only; no side effects.

Parameters:

- `object`: SoundDescriptor to read; MUST be non-null.

Returns: The priority, a signed byte sign-extended.

### SoundInfo_GetMode

```c
int SoundInfo_GetMode(SoundDescriptor *note);
```

Returns the descriptor's play chance in percent.

Behavior:

- Reads the mode field. Reads the descriptor only; no side effects.

Parameters:

- `note`: SoundDescriptor to read; MUST be non-null.

Returns: The mode byte sign-extended. The voice player always plays the sound at 100 and otherwise plays it only when a random roll of 0 to 99 is below this value.

### SoundInfo_GetPitchPresetId

```c
int SoundInfo_GetPitchPresetId(char *object);
```

Returns the descriptor's pitch preset id.

Behavior:

- Reads the pitchPresetId field. Reads the descriptor only; no side effects.

Parameters:

- `object`: SoundDescriptor to read; MUST be non-null.

Returns: The signed 16 bit preset id, sign-extended.

### SoundInfo_GetPreset

```c
short SoundInfo_GetPreset(void *soundDescriptor);
```

Returns the descriptor's preset index.

Behavior:

- Reads the preset field. Reads the descriptor only; no side effects.

Parameters:

- `soundDescriptor`: SoundDescriptor to read; MUST be non-null.

Returns: The index of the audio metadata section four entry that seeds the voice pitch angles, or -1 for none.

### SoundInfo_GetPan

```c
unsigned int SoundInfo_GetPan(void *soundDescriptor);
```

Returns the pan mode held in the top two bits of the descriptor flags.

Behavior:

- Reads the flags halfword and shifts it right by 14 bits. Reads the descriptor only; no side effects.

Parameters:

- `soundDescriptor`: SoundDescriptor to read; MUST be non-null.

Returns: The pan mode, 0 to 3.

### SoundInfo_GetPitch

```c
signed char SoundInfo_GetPitch(void *desc);
```

Returns the descriptor's pitch offset.

Behavior:

- Reads the pitch field. Reads the descriptor only; no side effects.

Parameters:

- `desc`: SoundDescriptor to read; MUST be non-null.

Returns: The signed byte pitch offset.

### SoundInfo_GetEnvelopeFlag

```c
signed char SoundInfo_GetEnvelopeFlag(void *object);
```

Returns the descriptor's envelope flag byte.

Behavior:

- Reads the envelopeFlag field. Reads the descriptor only; no side effects.

Parameters:

- `object`: SoundDescriptor to read; MUST be non-null.

Returns: The signed envelope flag byte.

### SoundInfo_GetYaw

```c
int SoundInfo_GetYaw(void *object);
```

Returns the descriptor's base value for the voice pitch heading.

Behavior:

- Reads the yaw field. Reads the descriptor only; no side effects.

Parameters:

- `object`: SoundDescriptor to read; MUST be non-null.

Returns: The signed 16 bit yaw value, sign-extended.

### SoundInfo_GetFlags

```c
unsigned short SoundInfo_GetFlags(void *soundDescriptor);
```

Returns the descriptor's sound flags without the pan bits.

Behavior:

- Reads the flags halfword and masks it to its low 14 bits. Reads the descriptor only; no side effects.

Parameters:

- `soundDescriptor`: SoundDescriptor to read; MUST be non-null.

Returns: The flag bits, 0 to 0x3FFF.

### SoundInfo_GetX

```c
short SoundInfo_GetX(SoundDescriptor *controller);
```

Returns the first bound of the descriptor's random pitch offset.

Behavior:

- Reads the x field. Reads the descriptor only; no side effects.

Parameters:

- `controller`: SoundDescriptor to read; MUST be non-null.

Returns: The signed 16 bit x value.

### SoundInfo_GetY

```c
int SoundInfo_GetY(SoundDescriptor *object);
```

Returns the second bound of the descriptor's random pitch offset.

Behavior:

- Reads the y field. Reads the descriptor only; no side effects.

Parameters:

- `object`: SoundDescriptor to read; MUST be non-null.

Returns: The signed 16 bit y value, sign-extended.

### SoundInfo_GetReservedHalf

```c
int SoundInfo_GetReservedHalf(void *soundDescriptor);
```

Returns the descriptor's reserved halfword.

Behavior:

- Reads the reservedHalf field. Reads the descriptor only; no side effects.

Parameters:

- `soundDescriptor`: SoundDescriptor to read; MUST be non-null.

Returns: The signed 16 bit value, sign-extended.

---

## Related

- Uses: [Include/Game/soundinfo](../../../Include/Game/soundinfo.md)
- Used By: none
- Related Blobs: none
