<!-- cakeunbake:generated, do not edit by hand -->

[Prev](EngineCacheCache) | [Up](Home) | [Next](Hashtable)

# Decmprsr

Source: `Source/Engine/Cache/decmprsr.c`

## Data

None.

## Functions

### Cache_StartResourceLoadWorker

```c
void Cache_StartResourceLoadWorker(ResourceLoadWorker *worker, s32 id);
```

No docblock yet.

### Cache_SubmitResourceLoadAndWait

```c
s32 Cache_SubmitResourceLoadAndWait(ResourceLoadWorker *worker, ResourceLoadRequest *message);
```

No docblock yet.

### Cache_TrySubmitResourceLoad

```c
s32 Cache_TrySubmitResourceLoad(ResourceLoadWorker *worker, ResourceRequest *request, void *replyQueue);
```

No docblock yet.

### Cache_WaitForResourceLoads

```c
s32 Cache_WaitForResourceLoads(ResourceLoadWorker *resourceLoadWorker);
```

No docblock yet.

### Cache_RunResourceLoadWorkerUs

```c
void Cache_RunResourceLoadWorkerUs(ResourceLoadWorker *worker);
```

No docblock yet.

### Cache_RunResourceLoadWorkerEu

```c
void Cache_RunResourceLoadWorkerEu(ResourceLoadWorker *worker);
```

No docblock yet.

### Cache_RunResourceLoadWorkerDe

```c
void Cache_RunResourceLoadWorkerDe(ResourceLoadWorker *worker);
```

No docblock yet.

### Cache_RunResourceLoadWorkerEuX

```c
void Cache_RunResourceLoadWorkerEuX(ResourceLoadWorker *worker);
```

No docblock yet.

---

## Related

- Uses: [CacheRecycleloadrequest](CacheRecycleloadrequest), [HeapArena](HeapArena)
- Used By: none
- Related Blobs: none
