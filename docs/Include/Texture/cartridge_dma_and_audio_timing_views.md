<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cache_recycleloadrequest.md) | [Up](../../Home.md) | [Next](textload_loadtextureframe.md)

# cartridge_dma_and_audio_timing_views

Source: `Include/Texture/cartridge_dma_and_audio_timing_views.h`

## Data

### struct AudioInitializeTiming

```c
struct AudioInitializeTiming
```

Timing of the audio initialization.

Behavior:

- Audio setup reads the frequency, frame time and sample count from this record.

### struct Chunk

```c
struct Chunk
```

One cartridge read chunk.

Behavior:

- The loader reads the source address, destination, length, queue and value of a chunk from this record.

### struct CartridgeReadRequest

```c
struct CartridgeReadRequest
```

Queued cartridge read.

Behavior:

- The cartridge reader reads the device address, buffer, size, reply and links of a request from this record.

### struct SoundVoiceGroupRecord

```c
struct SoundVoiceGroupRecord
```

Voice group of a sound.

Behavior:

- The voice allocator reads the exclusive key, priority and flags of a group from this record.

### struct AudioDmaState

```c
struct AudioDmaState
```

The audio DMA state (libultra dmaNew pattern): the in-use and free cartridge read windows.

Behavior:

- The audio DMA code keeps the lists of used and free read windows in this record.

### struct CacheCountdownEntry

```c
struct CacheCountdownEntry
```

Cache entry with a countdown.

Behavior:

- The cache walks the entries by their next link and reads their state.

## Functions

None.

---

## Related

- Uses: [cartridgereadworker](../Common/cartridgereadworker.md), [runtime_declarations](../Common/runtime_declarations.md), [sky_layers](../Common/sky_layers.md), [types](../types.md)
- Used By: [sky](../../Source/Camera/sky.md), [audioworld](../../Source/Engine/Audio/audioworld.md), [loader](../../Source/Engine/Cache/loader.md), [geometry](../../Source/Engine/geometry.md), [particle](../../Source/Engine/particle.md), [Source/Engine/session](../../Source/Engine/session.md), [linked](../../Source/Ui/Tsmos/Smp/linked.md)
- Related Blobs: none
