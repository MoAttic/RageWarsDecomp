<!-- cakeunbake:generated, do not edit by hand -->

[Prev](cache.md) | [Up](../../../Home.md) | [Next](hashtable.md)

# decmprsr

Source: `Source/Engine/Cache/decmprsr.c`

## Data

None.

## Functions

### Cache_StartResourceLoadWorker

```c
void Cache_StartResourceLoadWorker(ResourceLoadWorker *worker, s32 id);
```

Creates and starts the resource load worker thread.

Behavior:

- Creates the worker's 128-slot request queue, fills its 4096-byte stack with the low byte of the thread id, creates the thread at the idle priority and starts it.

Parameters:

- `worker`: Worker record to start; it MUST stay allocated while the thread runs.
- `id`: Thread id, also used as the stack fill pattern.

### Cache_SubmitResourceLoadAndWait

```c
s32 Cache_SubmitResourceLoadAndWait(ResourceLoadWorker *worker, ResourceLoadRequest *message);
```

Pointer hazard: The request keeps a pointer to a reply queue on this stack frame after the call returns.

Runs a resource request on the worker and waits for it.

Behavior:

- Gives the request a private reply queue, sets g_resourceLoadPriorityBoost to 2, raises the worker to the busy priority, puts the request at the front of the worker queue, and blocks until the worker replies.

Parameters:

- `worker`: Worker that runs the request.
- `message`: Request to run; its replyQueue field is overwritten.

Returns: Always 1.

### Cache_TrySubmitResourceLoad

```c
s32 Cache_TrySubmitResourceLoad(ResourceLoadWorker *worker, ResourceRequest *request, void *replyQueue);
```

Queues a resource request without waiting.

Behavior:

- Sets the reply queue of the request and sends it to the worker without blocking.

Parameters:

- `worker`: Worker that takes the request.
- `request`: Request to queue.
- `replyQueue`: Queue that receives the request when it completes.

Returns: 1 when the request was queued, 0 when the worker queue is full.

### Cache_WaitForResourceLoads

```c
s32 Cache_WaitForResourceLoads(ResourceLoadWorker *resourceLoadWorker);
```

Waits until the resource load worker has drained its request queue.

Behavior:

- While requests remain queued it raises the worker to the busy priority, then drops it back to the idle priority.

Parameters:

- `resourceLoadWorker`: Worker to drain.

Returns: No meaningful value. The function ends without a return statement.

Note: Only the queued count is tested, so a request already taken off the queue is not waited for by this test.

### Cache_RunResourceLoadWorkerUs

```c
void Cache_RunResourceLoadWorkerUs(ResourceLoadWorker *worker);
```

Thread body of the resource load worker in the US build.

Behavior:

- Never returns. It waits for a request, stamps the worker with the frame counter, runs the request's dispatch callback, and posts the request on its reply queue.

Parameters:

- `worker`: Worker that owns the request queue.

### Cache_RunResourceLoadWorkerEu

```c
void Cache_RunResourceLoadWorkerEu(ResourceLoadWorker *worker);
```

Thread body of the resource load worker in the EU build.

Behavior:

- Never returns. It waits for a request, stamps the worker with the frame counter, runs the request's dispatch callback, and posts the request on its reply queue.

Parameters:

- `worker`: Worker that owns the request queue.

### Cache_RunResourceLoadWorkerDe

```c
void Cache_RunResourceLoadWorkerDe(ResourceLoadWorker *worker);
```

Thread body of the resource load worker in the DE build.

Behavior:

- Never returns. It waits for a request, stamps the worker with the frame counter, runs the request's dispatch callback, and posts the request on its reply queue.

Parameters:

- `worker`: Worker that owns the request queue.

### Cache_RunResourceLoadWorkerEuX

```c
void Cache_RunResourceLoadWorkerEuX(ResourceLoadWorker *worker);
```

Thread body of the resource load worker in the EU X and US rev 1 builds.

Behavior:

- Never returns. It waits for a request, stamps the worker with the frame counter, runs the request's dispatch callback, and posts the request on its reply queue.

Parameters:

- `worker`: Worker that owns the request queue.

---

## Related

- Uses: [heap_arena](../../../Include/Common/heap_arena.md), [cache_recycleloadrequest](../../../Include/Texture/cache_recycleloadrequest.md), [link](../link.md)
- Used By: none
- Related Blobs: none
