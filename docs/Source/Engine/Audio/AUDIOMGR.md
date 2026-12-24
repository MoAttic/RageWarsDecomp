<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Anim/compressed_motion.md) | [Up](../../../Home.md) | [Next](RAXPlayer.md)

# AUDIOMGR

Source: `Include/Engine/Audio/AUDIOMGR.h`, `Source/Engine/Audio/AUDIOMGR.c`

## Data

### struct AudioFrameTask

```c
struct AudioFrameTask
```

Audio task queued for one frame.

Behavior:

- Holds an owner, a task id, a 64 byte payload, and a base pointer with an offset.

## Functions

### Audiomgr_InitHeap

```c
void Audiomgr_InitHeap(void);
```

Sets up the runtime heap and the loaders that sit on it.

Behavior:

- Sizes the runtime heap region against the detected RAM size and clears it. It then creates the heap arena, starts the resource load worker and the cartridge read worker, initializes the pager and the resource cache.

### Audiomgr_InitializeAudioWorker

```c
void Audiomgr_InitializeAudioWorker(ALSynConfig *config, s32 priority, AudioInitializeTiming *timing);
```

Prepares the audio synthesizer and starts the audio worker thread.

Behavior:

- Resets the DMA state, sets the output rate and the frame sample count rounded up to a multiple of 16, initializes the synthesizer, and allocates 60 DMA cache buffers, 2 command buffers and 3 audio frame tasks. It creates the task, event and DMA queues, binds the audio interface event, and starts the worker thread with the first event queued.

Parameters:

- `config`: Synthesizer configuration, updated with the DMA callback and output rate.
- `priority`: Priority of the worker thread.
- `timing`: Output frequency, frame time and sample count.

### Audiomgr_RunAudioWorker

```c
void Audiomgr_RunAudioWorker(void);
```

Thread body of the audio worker.

Behavior:

- Registers with the scheduler and loops on its event queue. Message 7, or every 21st retrace message, renders audio frames until the audio interface reports its queue full, and counts down every cache entry that has a nonzero state. It closes the synthesizer when the loop ends.

### Audiomgr_InitializeDmaState

```c
s32 *Audiomgr_InitializeDmaState(s32 **dmaStateOutput);
```

Hands the synthesizer its sample DMA state.

Behavior:

- On first use, it sets the free list to the DMA cache entries, empties the used list and marks the state initialized. It stores the state address in the output and returns the sample DMA window callback address.

Parameters:

- `dmaStateOutput`: Receives the address of the DMA state.

Returns: Address of the sample DMA window callback entry.

### Audiomgr_RenderAudioFrame

```c
s32 Audiomgr_RenderAudioFrame(AudioFrameTask *audioTask, u32 workerArgument);
```

Renders one audio frame and queues it for the RSP.

Behavior:

- Retires finished sample windows, then builds the frame's command list under the sound context lock. When a list was produced it writes back the data cache, sends the audio task to the scheduler, flips the command buffer, updates the sound context, waits for the task completion and hands the samples to the audio interface. Otherwise it returns 0.

Parameters:

- `audioTask`: Audio frame task that receives the command list.
- `workerArgument`: Worker argument, not used.

Returns: 1 when a frame was queued, otherwise 0.

---

## Related

- Uses: [cartridgereadworker](../../../Include/Common/cartridgereadworker.md), [types](../../../Include/types.md), [heap](../Cache/heap.md), [loader](../Cache/loader.md)
- Used By: none
- Related Blobs: none
