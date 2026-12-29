#ifndef COMMON_OS_TIMER_NODES_H
#define COMMON_OS_TIMER_NODES_H
#include "types.h"
#include "Common/os_timer_interrupt_internals.h"

struct TimerInterruptNode;

extern void __osTimerServicesInit(void);

struct ThreadNode;
/**
 * @behavior Holds one libultra thread queue node with next link, priority, owning queue, thread list link and thread state.
 */
struct ThreadNode {
    struct ThreadNode *next;
    s32 priority;
    struct ThreadNode **queue;
    s32 tlnext;
    u16 state;
};

struct ThreadNode;
typedef struct ThreadNode ThreadNode;

struct TimerInterruptNode;
#endif
