#ifndef TEXTURE_CACHE_RECYCLELOADREQUEST_H
#define TEXTURE_CACHE_RECYCLELOADREQUEST_H
#include "types.h"
#include "Common/runtime_declarations.h"
typedef struct ResourceRequest ResourceRequest;
typedef struct EntryList EntryList;
struct ResourceRequest;
/**
 * List of cache eviction entries.
 * @behavior The cache reads the first eviction entry through this layout.
 */
struct EntryList {
    s32 pad0;
    struct CacheEvictionEntry *first;
};
/**
 * Resource-loader thread, its request queue, message slots and stack.
 * @behavior The resource loader thread keeps its request queue, messages, stack and last request frame in this record.
 */
typedef struct ResourceLoadWorker {
    u8 thread[560];
    OSMesgQueue requests;
    s32 messages[128];
    u8 stack[4096];
    s32 timestamp; /* 0x1448: frame of last dispatched request */
} ResourceLoadWorker;
/**
 * Request to the resource loader.
 * @behavior The loader calls the dispatch function with its argument and answers on the reply queue.
 */
struct ResourceRequest {
    u8 reserved[0x14];
    void (*dispatch)(s32 argument, struct ResourceRequest *request);
    s32 argument;
    u8 padBeforeReplyQueue[4];
    void *replyQueue;
};
extern void Cache_RecycleLoadRequest(s32 cacheContext, void *request);
#endif
