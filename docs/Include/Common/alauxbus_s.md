<!-- cakeunbake:generated, do not edit by hand -->

[Prev](aiprofile.md) | [Up](../../Home.md) | [Next](albank_s.md)

# alauxbus_s

Source: `Include/Common/alauxbus_s.h`

## Data

### struct ALParam_s1C

```c
struct ALParam_s1C
```

No docblock yet.

Behavior:

- Audio parameter update node of 0x1C bytes. Holds the next link, delta time, update type and up to four data words.

### struct ALLoadFilter

```c
struct ALLoadFilter
```

No docblock yet.

Behavior:

- Audio filter that loads sample data. Occupies 0x48 bytes whose fields are not accessed by name.

### struct ALFilter_sC

```c
struct ALFilter_sC
```

No docblock yet.

Behavior:

- Base audio filter node of 0xC bytes. Holds the upstream source filter, command handler and parameter setter.

### struct ALSynth4C

```c
struct ALSynth4C
```

No docblock yet.

Behavior:

- Audio synthesizer driver state. Holds the free, allocated and lame voice lists, sample counters, DMA and heap pointers, bus pointers and the output rate.

### struct ALAuxBus_s

```c
struct ALAuxBus_s
```

No docblock yet.

Behavior:

- Auxiliary audio bus. Holds its filter, the count and capacity of source filters, the source array and the effect storage.

### struct ALResampler

```c
struct ALResampler
```

No docblock yet.

Behavior:

- Audio resampler filter. Occupies 0x34 bytes whose fields are not accessed by name.

### struct ALMainBus_s

```c
struct ALMainBus_s
```

No docblock yet.

Behavior:

- Main audio bus. Holds its filter, the count and capacity of source filters and the source array.

### struct AudioStopVoiceUpdate

```c
struct AudioStopVoiceUpdate
```

No docblock yet.

Behavior:

- Parameter update that stops a voice. Holds the next link, the delta time and the update type.

### struct ALSave

```c
struct ALSave
```

No docblock yet.

Behavior:

- Audio save filter that writes mixed output to memory. Holds its filter, the DRAM output address and a first run flag.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [types](../types.md)
- Used By: none
- Related Blobs: none
