#ifndef ENGINE_CACHE_MUTEX_H
#define ENGINE_CACHE_MUTEX_H
#include "types.h"
#include "Pr/os_message.h"
/**
 * Recursive lock made of a message queue, its single message slot and a depth count.
 *
 * @behavior A task that raises the depth above one blocks on the queue until the holder posts to it.
 */
struct MenuRules {
    OSMesgQueue queue; /* queue on which waiters block */
    OSMesg message; /* single message backing store of the queue */
    s32 locked; /* number of holders and waiters, zero when free */
};
typedef struct MenuRules MenuRules;
void Mutex_InitializeQueueLock(struct MenuRules *menuRules);
#endif
