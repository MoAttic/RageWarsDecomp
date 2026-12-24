<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Anim/compressed_motion.md) | [Up](../../../Home.md) | [Next](RAXPlayer.md)

# AUDIOMGR

Source: `Include/Engine/Audio/AUDIOMGR.h`, `Source/Engine/Audio/AUDIOMGR.c`

## Data

### struct AudioFrameTask

```c
struct AudioFrameTask
```

Audio work of one frame, as the frame renderer fills it.

Behavior:

- Holds the sample buffer, its sample count and the scheduler task that runs the frame's command list.

## Functions

### Audiomgr_InitHeap

```c
void Audiomgr_InitHeap(void);
```

Sets up the runtime heap and starts the loaders that sit on it.

Behavior:

- Sizes the heap from g_runtimeHeapStart to the end of RAM (0x80400000 with 4 MB) and zero fills it. It creates the g_runtimeHeap arena, starts the resource load worker (priority 3) and the cartridge read worker (priority 4), and initialises the pager and the resource cache.

### Audiomgr_InitializeAudioWorker

```c
void Audiomgr_InitializeAudioWorker(ALSynConfig *config, s32 priority, AudioInitializeTiming *timing);
```

Prepares the audio synthesizer and starts the audio worker thread.

Behavior:

- Sets the AI output rate and the frame sample count (rounded up to a multiple of 16), initialises the synthesizer, and allocates from config->heap 60 DMA cache buffers, 2 command buffers and 3 audio frame tasks. It creates the completion, event and DMA queues, binds the AI event to message 7, clears the worker stack, starts the thread and sends it message 7.

Parameters:

- `config`: Synthesizer configuration; its heap MUST be set. Receives the DMA callback and output rate.
- `priority`: Thread priority of the audio worker.
- `timing`: Output frequency in Hz, frame time in sixtieths of a second and command buffer length in 8 byte commands.

### Audiomgr_RunAudioWorker

```c
void Audiomgr_RunAudioWorker(void);
```

Thread body of the audio worker.

Behavior:

- Registers with the system scheduler and loops on g_audioWorkerEventQueue. Message 7, or every 21st message 1, renders frames until the AI reports it is full, then decrements every nonzero cache countdown once. Each pass stores the previous pass's run time in microseconds in g_audioWorkerElapsedTicks.

Note: The stop flag is never set, so the loop does not end and alClose is never reached.

### Audiomgr_InitializeDmaState

```c
s32 *Audiomgr_InitializeDmaState(s32 **dmaStateOutput);
```

Hands the synthesizer its sample DMA state and window callback.

Behavior:

- On first use it makes the DMA cache entries the free list, empties the used list and sets the initialized flag of g_audioDmaState. Every call writes the state address through the argument.

Parameters:

- `dmaStateOutput`: Receives the address of g_audioDmaState; MUST be non-null.

Returns: Address of the sample DMA window callback entry.

### Audiomgr_RenderAudioFrame

```c
s32 Audiomgr_RenderAudioFrame(AudioFrameTask *audioTask, u32 workerArgument);
```

Renders one audio frame and runs its command list on the RSP.

Behavior:

- Retires finished sample windows and builds the command list under the sound context lock. If commands were produced it writes back the data cache, sends the task to the scheduler, flips the command buffer, updates the sound context, blocks until the task completes and hands the samples to the audio interface.

Parameters:

- `audioTask`: Audio frame task that receives the command list and sample count.
- `workerArgument`: Not used.

Returns: 1 when a task was run and its samples queued, 0 when the synthesizer produced no commands.

---

## Related

- Uses: [cartridgereadworker](../../../Include/Common/cartridgereadworker.md), [types](../../../Include/types.md), [heap](../Cache/heap.md)
- Used By: none
- Related Blobs: none
