<!-- cakeunbake:generated, do not edit by hand -->

[Prev](aiprofile.md) | [Up](../../Home.md) | [Next](alparam_s.md)

# alauxbus_s

Source: `Include/Common/alauxbus_s.h`

## Data

### struct ALParam_s1C

```c
struct ALParam_s1C
```

Audio parameter update node of 0x1C bytes.

Behavior:

- The synthesizer MUST recycle nodes through its free list.

### struct ALFilter_sC

```c
struct ALFilter_sC
```

Start of an audio filter node: its source and callbacks.

Behavior:

- A filter MUST pull samples through its handler.

### struct ALSynth4C

```c
struct ALSynth4C
```

State of the audio synthesizer driver.

Behavior:

- The synthesizer MUST build each audio frame from this state.

### struct ALAuxBus_s

```c
struct ALAuxBus_s
```

An effect send bus mixing the voices routed to it.

Behavior:

- The bus MUST mix every source added to it.

### struct ALMainBus_s

```c
struct ALMainBus_s
```

The main output bus.

Behavior:

- The bus MUST mix every source added to it.

### struct AudioStopVoiceUpdate

```c
struct AudioStopVoiceUpdate
```

Parameter update that stops a voice.

Behavior:

- The voice filter MUST stop at the delta time.

### struct ALSave

```c
struct ALSave
```

Filter that writes the mixed output to memory.

Behavior:

- The synthesizer MUST set the output address before pulling it.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: none
- Related Blobs: none
