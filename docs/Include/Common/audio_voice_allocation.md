<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audio_loaddecodedsamples.md) | [Up](../../Home.md) | [Next](audio_voice_slots.md)

# audio_voice_allocation

Source: `Include/Common/audio_voice_allocation.h`

## Data

### struct AudioFreeVoiceUpdateView

```c
struct AudioFreeVoiceUpdateView
```

No docblock yet.

Behavior:

- View of a free voice update. Exposes the delta time, update type and the physical voice pointer at offset 0xC.

### struct AudioVoiceAllocationUpdate

```c
struct AudioVoiceAllocationUpdate
```

No docblock yet.

Behavior:

- Queued update used during voice allocation. Holds the next link, delta time, update type and two data unions of float or int.

### struct SoundPlayerEventStateView

```c
struct SoundPlayerEventStateView
```

No docblock yet.

Behavior:

- View of a sound player for event processing. Exposes the event queue at offset 0x14, the frame sample count and the event time.

### struct AudioIntegerControlUpdate

```c
struct AudioIntegerControlUpdate
```

No docblock yet.

Behavior:

- Queued control update that carries an integer value. Holds the next link, delta time, update type and the value at offset 0xC.

### struct AudioPhysicalVoiceStealView

```c
struct AudioPhysicalVoiceStealView
```

No docblock yet.

Behavior:

- View of a physical voice considered for stealing. Exposes the next link, the virtual voice limit pointer and the offset at 0xD4.

### struct AudioPitchControlUpdate

```c
struct AudioPitchControlUpdate
```

No docblock yet.

Behavior:

- Queued control update that carries a pitch. Holds the next link, delta time, update type and the float pitch at offset 0xC.

### struct Limit

```c
struct Limit
```

No docblock yet.

Behavior:

- View of a virtual voice exposing its limit value at offset 0x16.

## Functions

None.

---

## Related

- Uses: [synth_player_and_voice_records](../Audio/synth_player_and_voice_records.md), [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [rangenode](../Render/rangenode.md)
- Related Blobs: none
