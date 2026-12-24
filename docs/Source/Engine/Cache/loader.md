<!-- cakeunbake:generated, do not edit by hand -->

[Prev](list.md) | [Up](../../../Home.md) | [Next](mutex.md)

# loader

Source: `Include/Engine/Cache/loader.h`, `Source/Engine/Cache/loader.c`

## Data

### struct Queue

```c
struct Queue
```

Message storage view for a cartridge read queue.

Behavior:

- Skips the 0x14 byte queue header and exposes four word slots holding the queued items.

## Functions

### Cartridge_StartReadWorker

```c
void Cartridge_StartReadWorker(CartridgeReadWorker *worker, s32 count);
```

Creates and starts the cartridge read worker.

Behavior:

- Creates the 512-entry request queue and the completion queue bound to the PI event, empties the available and pending lists and puts all 528 request slots on the available list. Fills 0x400 stack bytes with the low byte of count, then creates and starts the worker thread.

Parameters:

- `worker`: Read worker record; MUST stay valid while the thread runs.
- `count`: Thread id, also used as the stack fill byte.

### Cartridge_ReadChunksAndWait

```c
void Cartridge_ReadChunksAndWait(struct CartridgeReadWorker *cartridgeReadWorker, u32 sourceAddress, s32 byteCount, void *extra);
```

Pointer hazard: When no request slot is free it returns early, without error, with the rest of the range unread.

Reads a cartridge range into memory and waits until it is done.

Behavior:

- Cuts the range into chunks of at most 0x2000 bytes. Each chunk is jammed at the front of the worker queue and awaited on a private reply queue before the next one. A zero byteCount still queues one empty chunk.

Parameters:

- `cartridgeReadWorker`: Read worker.
- `sourceAddress`: Device address to read from.
- `byteCount`: Number of bytes.
- `extra`: Memory destination of at least byteCount bytes.

### Cartridge_SubmitReadChunks

```c
void Cartridge_SubmitReadChunks(struct CartridgeReadWorker *worker, u32 source, s32 length, void *destination, Queue *queue, s32 value, s32 direct);
```

Pointer hazard: When no request slot is free the rest is dropped without error, and the reply is never sent.

Queues a cartridge read for the worker without waiting for it.

Behavior:

- A direct read jams one request for the whole length at the front of the worker queue. Otherwise the read is cut into chunks of at most 0x2000 bytes, sent in order, and only the last chunk carries the reply queue and value. Sends block while the worker queue is full.

Parameters:

- `worker`: Read worker.
- `source`: Device address to read from.
- `length`: Number of bytes.
- `destination`: Memory destination; MUST stay valid until the read completes.
- `queue`: Reply queue given to the last chunk, or 0 for no reply.
- `value`: Reply message given to the last chunk.
- `direct`: Nonzero queues one request instead of chunks.

### Cartridge_RunReadWorkerRev1

```c
void Cartridge_RunReadWorkerRev1(s32 cartridgeReadWorker);
```

Thread body of the cartridge read worker in the US rev 1 build.

Behavior:

- Never returns. It waits on the request queue. The debug timer start message arms a periodic timer that posts the debug tick, and a debug tick runs the debug link commands when the texture preview is enabled. Any other message is a read request: the buffer is written back, read from the device through a PI DMA, awaited on the completion queue and invalidated, acknowledged to its reply queue when one is given, and finally retired.

Parameters:

- `cartridgeReadWorker`: Address of the read worker.

Note: Thread entry: callers MUST start it through Cartridge_StartReadWorker.

### Cartridge_RunReadWorker

```c
void Cartridge_RunReadWorker(CartridgeReadWorker *worker);
```

Thread body of the cartridge read worker.

Behavior:

- Never returns. For each request it writes back the buffer, starts a PI DMA from the device address, waits on the completion queue, invalidates the buffer, acknowledges the reply queue when one is given, and retires the request. The US rev 1 routine alone handles timer messages.

Parameters:

- `worker`: Read worker.

Note: Thread entry: callers MUST start it through Cartridge_StartReadWorker.

### Cartridge_AcquireReadRequest

```c
void *Cartridge_AcquireReadRequest(CartridgeReadWorker *cartridgeReadWorker);
```

Takes a free read request slot from the worker.

Behavior:

- With interrupts disabled, it moves the first available request to the front of the pending list and marks it active.

Parameters:

- `cartridgeReadWorker`: Read worker that owns the slots.

Returns: The request, or 0 when every slot is in use.

Note: The caller MUST send the request to the worker, which returns the slot.

### Cartridge_ReleaseReadRequest

```c
void Cartridge_ReleaseReadRequest(s32 worker, CartridgeReadRequest *request);
```

Returns a finished read request to the available list.

Behavior:

- With interrupts disabled, it removes the request from the pending list, marks it inactive and puts it at the front of the available list.

Parameters:

- `worker`: Address of the read worker.
- `request`: Request on the pending list.

---

## Related

- Uses: [cartridge_dma_and_audio_timing_views](../../../Include/Texture/cartridge_dma_and_audio_timing_views.md), [types](../../../Include/types.md), [textload](../textload.md)
- Used By: [AUDIOMGR](../Audio/AUDIOMGR.md), [audioworld](../Audio/audioworld.md), [vhandler](../Virtual/vhandler.md)
- Related Blobs: none
