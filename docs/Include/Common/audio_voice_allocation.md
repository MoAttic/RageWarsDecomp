<!-- cakeunbake:generated, do not edit by hand -->

[Prev](audio_loaddecodedsamples.md) | [Up](../../Home.md) | [Next](box_contact.md)

# audio_voice_allocation

Source: `Include/Common/audio_voice_allocation.h`

## Data

### struct AudioVoiceAllocationUpdate

```c
struct AudioVoiceAllocationUpdate
```

Queued filter update sent when a voice is stolen or freed: volume ramp, stop or free.

Behavior:

- The voice filter MUST apply it at its delta time.

### struct AudioIntegerControlUpdate

```c
struct AudioIntegerControlUpdate
```

Queued voice update carrying one integer setting.

Behavior:

- The filter MUST apply the value at its delta time.

### struct AudioPitchControlUpdate

```c
struct AudioPitchControlUpdate
```

Queued voice update carrying a pitch ratio.

Behavior:

- The filter MUST apply the ratio at its delta time.

## Functions

None.

---

## Related

- Uses: [synth_player_and_voice_records](../Audio/synth_player_and_voice_records.md), [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [rangenode](../Render/rangenode.md)
- Related Blobs: none
