#ifndef COMMON_MANAGER_H
#define COMMON_MANAGER_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"

struct Manager;

extern int g_resourceSlotOwners[];

struct CachedResource;
typedef struct CachedResource CachedResource;

struct Manager;

struct NodeCacheRunResourceCompletionWorker;
typedef struct NodeCacheRunResourceCompletionWorker NodeCacheRunResourceCompletionWorker;





struct CMemEntry;
/**
 * Node of a managed resource.
 * @behavior Records the data, size, reference count, state, last use, owning request and list link of a resource.
 */
struct CMemEntry {
    /** Heap data address of the resource. */
    s32 resource;
    /** Size of the data in bytes. */
    s32 size;
    /** Number of references held. */
    s32 references;
    /** Node state bits. */
    s32 flags;
    /** Frame of the last use. */
    s32 lastUsed;
    /** Load request registered for the node, or zero. */
    s32 owner;
    /** Next node of the recency list. */
    struct CMemEntry *next;
    /** Resource key. */
    s32 key;
    /** Cleared when the node is taken from the pool. */
    s32 pending;
    /** Cleared when the node is taken from the pool. */
    s32 callback;
};

struct CachedResource;
struct ResourceLoadRequest;
/**
 * Cached resource node.
 * @behavior Callers MUST hold a reference while they use the data.
 */
struct CachedResource {
    /** Heap data of the resource. */
    void *data;
    /** Size of the data in bytes. */
    s32 dataSize;
    /** Number of references held. */
    s32 count;
    /** Node state bits. */
    s32 flags;
    /** Frame of the last use. */
    s32 stamp;
    /** Load request registered for the node, or NULL. */
    struct ResourceLoadRequest *owner;
};

/**
 * Request to load or build a resource.
 * @behavior A request is on the free list, the allocated list or the in-flight list of the resource manager.
 */
struct ResourceLoadRequest {
    /** Resource the request fills. */
    struct CachedResource *node;
    /** Second input resource of a paired build, or NULL. */
    struct CachedResource *extra;
    /** Resource key. */
    s32 key;
    /** Size in bytes; a request of no more than this size is a hit. */
    s32 priority;
    /** Request state bits. */
    s32 flags;
    /** Step run after the load, or NULL. */
    void *tag;
    /** Caller's word, the bank or variation id. */
    s32 owner;
    /** Allocation flags. */
    s32 mode;
    /** Queue that receives the request once it has run. */
    void *replyQueue;
    /** Next link of the list holding the request. */
    struct ResourceLoadRequest *next;
    /** Previous link of the list holding the request. */
    struct ResourceLoadRequest *prev;
};

struct ResourceHashEntry;
struct ResourceLoadRequest;
/**
 * Chained hash table entry of the resource cache.
 * @behavior Maps a resource key to its load request.
 */
struct ResourceHashEntry {
    /** Resource key. */
    s32 key;
    /** Load request registered under the key. */
    struct ResourceLoadRequest *value;
    /** Index of the entry. */
    s32 index;
    /** Next entry of the collision chain, or NULL. */
    struct ResourceHashEntry *next;
};

struct Manager;






struct RequestCacheRunResourceCompletionWorker;
typedef struct RequestCacheRunResourceCompletionWorker RequestCacheRunResourceCompletionWorker;

struct Manager;

struct NodeCacheRunResourceCompletionWorker;
/**
 * A resource node as the completion worker reads it.
 * @behavior Exposes the fields the worker changes when a load cannot be finished.
 */
struct NodeCacheRunResourceCompletionWorker {
    /** Heap data of the resource. */
    void *data;
    /** Size of the data in bytes. */
    s32 dataSize;
    /** Number of references held. */
    s32 count;
    /** Node state bits. */
    s32 flags;
};

struct NodeCacheRunResourceCompletionWorker;
struct RequestCacheRunResourceCompletionWorker;
/**
 * A load request as the completion worker reads it.
 * @behavior Exposes the node and the state bits of a finished load.
 */
struct RequestCacheRunResourceCompletionWorker {
    /** Resource the request fills. */
    struct NodeCacheRunResourceCompletionWorker *node;
    /** Second input resource of a paired build, or NULL. */
    struct NodeCacheRunResourceCompletionWorker *extra;
    /** Resource key. */
    s32 key;
    /** Size of the resource in bytes. */
    s32 byteCount;
    /** Request state bits. */
    s32 flags;
};

struct OwnerStaticInstanceDrawGeometryVariant;

struct CMemEntry;
typedef struct CMemEntry CMemEntry;


struct CachedResource;






extern int Statinst_AdvanceResourceKey(void);





struct LevelActor;




struct ResourceHashEntry;
typedef struct ResourceHashEntry ResourceHashEntry;



struct OwnerStaticInstanceDrawGeometryVariant;

struct ResourceHashEntry;

struct ResourceLoadRequest;
typedef struct ResourceLoadRequest ResourceLoadRequest;

struct FrontendVideoModeParameters;

struct ResourceLoadRequest;








#endif
