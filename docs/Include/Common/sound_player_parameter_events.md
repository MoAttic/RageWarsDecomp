<!-- cakeunbake:generated, do not edit by hand -->

[Prev](snapshot_actor.md) | [Up](../../Home.md) | [Next](soundvoicepool.md)

# sound_player_parameter_events

Source: `Include/Common/sound_player_parameter_events.h`

## Data

### struct SoundPlayerWordParameterEvent

```c
struct SoundPlayerWordParameterEvent
```

No docblock yet.

Behavior:

- Sound player event that sets a parameter to a float value at a given event time.

### struct ALSndpEvent

```c
struct ALSndpEvent
```

No docblock yet.

Behavior:

- Sound player event union read either as a full audio library event message or as a type and state pointer pair.

### struct SoundPlayerByteParameterEvent

```c
struct SoundPlayerByteParameterEvent
```

No docblock yet.

Behavior:

- Sound player event that sets a parameter to a signed byte value at a given event time.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [audio_context](audio_context.md), [cartridgereadworker](cartridgereadworker.md)
- Related Blobs: none
