#ifndef TEXTURE_CACHE_RECYCLELOADREQUEST_H
#define TEXTURE_CACHE_RECYCLELOADREQUEST_H
#include "types.h"
#include "Common/runtime_declarations.h"
typedef struct ResourceRequest ResourceRequest;
typedef struct EntryList EntryList;
struct ResourceRequest;
/**
 * Ends of the resource recency list.
 * @behavior Views the head and tail of g_resourceRecencyList; eviction walks from the tail toward the head.
 */
struct EntryList {
    /** Most recently used node. */
    struct CacheEvictionEntry *head;
    /** Least recently used node, where an eviction search starts. */
    struct CacheEvictionEntry *first;
};
/**
 * Resource loader thread with its request queue, message slots and stack.
 * @behavior The loader thread takes requests from the queue and stamps the frame of the one it dispatches.
 */
typedef struct ResourceLoadWorker {
    /** Loader thread; the record's address is also the thread's address. */
    OSThread thread;
    /** Queue of requests to run. */
    OSMesgQueue requests;
    /** Backing store of the request queue. */
    s32 messages[128];
    /** Stack of the loader thread, growing down. */
    u8 stack[4096];
    /** Frame counter of the last dispatched request. */
    s32 timestamp;
} ResourceLoadWorker;
/**
 * A load request as the resource loader thread sees it.
 * @behavior The loader calls dispatch with argument and the request, then posts the request on replyQueue.
 */
struct ResourceRequest {
    /** Resource the request fills. */
    struct CachedResource *node;
    /** Second input resource of a paired build, or NULL. */
    struct CachedResource *extra;
    /** Resource key. */
    s32 key;
    /** Size of the resource in bytes. */
    s32 byteCount;
    /** Request state bits. */
    s32 flags;
    /** Step the loader thread runs; MUST NOT be NULL on a queued request. */
    void (*dispatch)(s32 argument, struct ResourceRequest *request);
    /** First argument of dispatch: the owner word of the request. */
    s32 argument;
    /** Allocation flags of the request. */
    s32 mode;
    /** Queue that receives the request once it has run. */
    void *replyQueue;
};
extern void Cache_RecycleLoadRequest(s32 cacheContext, void *request);
#endif
