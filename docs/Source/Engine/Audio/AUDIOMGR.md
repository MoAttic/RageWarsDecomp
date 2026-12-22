<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Anim/compressed_motion.md) | [Up](../../../Home.md) | [Next](RAXPlayer.md)

# AUDIOMGR

Source: `Include/Engine/Audio/AUDIOMGR.h`, `Source/Engine/Audio/AUDIOMGR.c`

## Data

### struct AudioFrameTask

```c
struct AudioFrameTask
```

No docblock yet.

## Functions

### Audiomgr_InitHeap

```c
void Audiomgr_InitHeap(void);
```

No docblock yet.

### Audiomgr_InitializeAudioWorker

```c
void Audiomgr_InitializeAudioWorker(ALSynConfig *config, s32 priority, AudioInitializeTiming *timing);
```

No docblock yet.

### Audiomgr_RunAudioWorker

```c
void Audiomgr_RunAudioWorker(void);
```

No docblock yet.

### Audiomgr_InitializeDmaState

```c
s32 *Audiomgr_InitializeDmaState(s32 **dmaStateOutput);
```

No docblock yet.

### Audiomgr_RenderAudioFrame

```c
s32 Audiomgr_RenderAudioFrame(AudioFrameTask *audioTask, u32 workerArgument);
```

No docblock yet.

---

## Related

- Uses: [cartridgereadworker](../../../Include/Common/cartridgereadworker.md), [heap](../Cache/heap.md), [loader](../Cache/loader.md)
- Used By: none
- Related Blobs: none
