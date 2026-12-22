<!-- cakeunbake:generated, do not edit by hand -->

[Prev](list.md) | [Up](../../../Home.md) | [Next](mutex.md)

# loader

Source: `Include/Engine/Cache/loader.h`, `Source/Engine/Cache/loader.c`

## Data

### struct Queue

```c
struct Queue
```

No docblock yet.

## Functions

### Cartridge_StartReadWorker

```c
void Cartridge_StartReadWorker(CartridgeReadWorker *worker, s32 count);
```

No docblock yet.

### Cartridge_ReadChunksAndWait

```c
void Cartridge_ReadChunksAndWait(struct CartridgeReadWorker *cartridgeReadWorker, u32 sourceAddress, s32 byteCount, void *extra);
```

No docblock yet.

### Cartridge_SubmitReadChunks

```c
void Cartridge_SubmitReadChunks(struct CartridgeReadWorker *worker, u32 source, s32 length, void *destination, Queue *queue, s32 value, s32 direct);
```

No docblock yet.

### Cartridge_RunReadWorkerRev1

```c
void Cartridge_RunReadWorkerRev1(s32 cartridgeReadWorker);
```

No docblock yet.

### Cartridge_RunReadWorker

```c
void Cartridge_RunReadWorker(CartridgeReadWorker *worker);
```

No docblock yet.

### Cartridge_AcquireReadRequest

```c
void *Cartridge_AcquireReadRequest(CartridgeReadWorker *cartridgeReadWorker);
```

No docblock yet.

### Cartridge_ReleaseReadRequest

```c
void Cartridge_ReleaseReadRequest(s32 worker, CartridgeReadRequest *request);
```

No docblock yet.

---

## Related

- Uses: [cartridge_dma_and_audio_timing_views](../../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [types](../../../Include/types.md), [textload](../textload.md)
- Used By: [AUDIOMGR](../Audio/AUDIOMGR.md), [audioworld](../Audio/audioworld.md), [vhandler](../Virtual/vhandler.md)
- Related Blobs: none
