<!-- cakeunbake:generated, do not edit by hand -->

[Prev](compressed_sequence_and_event_views.md) | [Up](../../Home.md) | [Next](ctx.md)

# contreadformat

Source: `Include/Common/contreadformat.h`

## Data

### struct ALSynthalSndpNew

```c
struct ALSynthalSndpNew
```

No docblock yet.

Behavior:

- Holds the synthesizer driver state used by the sound player, reduced to the head of its player list.

### struct ALSndPlayeralSndpNew

```c
struct ALSndPlayeralSndpNew
```

No docblock yet.

Behavior:

- Holds a sound player with its player node, event queue, next event, synthesizer driver, sound state table and timing counters.

### struct ALGlobalsalSndpNew

```c
struct ALGlobalsalSndpNew
```

No docblock yet.

Behavior:

- Holds the global audio state, reduced to the synthesizer driver that the sound player uses.

### struct ContReadFormat

```c
struct ContReadFormat
```

No docblock yet.

Behavior:

- Lays out the 8-byte controller read command and reply in PIF RAM, one record per channel.

Invariants:

- __osPackReadData writes the record and osContGetReadData copies the reply back out of the same layout.

### struct ContPad

```c
struct ContPad
```

No docblock yet.

Behavior:

- Holds one decoded controller reading with its button bits, stick axes and an error byte.

### struct ALSoundState

```c
struct ALSoundState
```

No docblock yet.

Behavior:

- Tracks one playing sound with its voice, sound pointer, priority, pitch, state, volume, pan and effects mix.

## Functions

None.

---

## Related

- Uses: [synth_player_and_voice_records](../Audio/synth_player_and_voice_records.md), [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: [control](../../Source/Engine/control.md)
- Related Blobs: none
