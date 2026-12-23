<!-- cakeunbake:generated, do not edit by hand -->

[Prev](albank_s.md) | [Up](../../Home.md) | [Next](alsequenceplayer.md)

# alparam_s

Source: `Include/Common/alparam_s.h`

## Data

### struct ALFilter_s

```c
struct ALFilter_s
```

No docblock yet.

Behavior:

- Base audio filter node. Holds the upstream source, command handler, parameter setter, input and output pointers and the filter type.

### struct ALParam_s

```c
struct ALParam_s
```

No docblock yet.

Behavior:

- Audio parameter update node. Holds the next link, delta time, update type and two data unions of int, float or pointer.

### struct ALStartParam

```c
struct ALStartParam
```

No docblock yet.

Behavior:

- Update for AL_FILTER_START_VOICE. Holds the optional unity pitch and the wavetable to start.

### struct ALFreeParam

```c
struct ALFreeParam
```

No docblock yet.

Behavior:

- Update for AL_FILTER_FREE_VOICE. Holds the physical voice to return to the synth driver.

### struct ALEnvMixer

```c
struct ALEnvMixer
```

No docblock yet.

Behavior:

- Envelope mixer filter. Holds pan, volume, left and right volume ramps, dry and wet amounts and the pending control update list.

### struct AudioLowPassFilter

```c
struct AudioLowPassFilter
```

No docblock yet.

Behavior:

- Low pass filter settings. Holds the cutoff, gain, sixteen coefficient taps and a pointer to the pole filter state.

### struct LogTab

```c
struct LogTab
```

No docblock yet.

Behavior:

- Table of eight double precision values used for logarithm lookups.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [source](../Ai/source.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md)
- Related Blobs: none
