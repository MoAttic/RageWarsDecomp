#ifndef COMMON_CTX_H
#define COMMON_CTX_H
#include "types.h"
#include "Common/runtime_declarations.h"
struct OsThreadQueueNode;
/**
 * @behavior Views an operating system thread record as a queue node, with its run queue word, priority, queue pointer, next link and state.
 */
struct OsThreadQueueNode {
    s32 runQueueNextWord;
    s32 priority;
    void *queue;
    struct OsThreadQueueNode *next;
    u16 state;
};





struct Ctx;
typedef struct Ctx Ctx;

struct Ctx;
/**
 * @behavior Pairs the message queue currently in use with the message word being passed through it.
 */
struct Ctx {
    OSMesgQueue *cur;
    s32 message;
};



struct OsThreadQueueNode;
typedef struct OsThreadQueueNode OsThreadQueueNode;


#endif
