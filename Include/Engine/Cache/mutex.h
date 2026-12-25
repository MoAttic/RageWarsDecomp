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
    /** Queue on which waiters block (+0x0). */
    OSMesgQueue queue;
    /** Single message backing store of the queue (+0x18). */
    OSMesg message;
    /** Number of holders and waiters, zero when free (+0x1C). */
    s32 locked;
};
typedef struct MenuRules MenuRules;
void Mutex_InitializeQueueLock(struct MenuRules *menuRules);
#endif
