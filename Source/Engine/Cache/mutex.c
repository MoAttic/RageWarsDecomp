#include "Common/cartridgereadworker.h"

/* MUTEX.CPP */

#include "Engine/Cache/mutex_layouts.h"
#include "Engine/Cache/mutex.h"

/**
 * Blocks the caller until the current holder of a held lock releases it, then passes the lock on.
 *
 * @behavior Returns at once when the nesting depth is zero. Otherwise it increments the depth with interrupts disabled and, unless the depth is then exactly one, blocks on the object's message queue. It then decrements the depth under the same protection and, when the depth is still nonzero, sends a message to wake the next waiter.
 * @param obj Lock object holding the nesting depth and the message queue; its queue MUST already be created.
 * @note The function MAY block the calling thread, so it MUST NOT be called from an interrupt handler.
 */
void Mutex_WaitUntilReleased(Object *obj) {
    s32 mask;
    s32 mask2;

    if (obj->depth == 0) {
        return;
    }
    mask = __osDisableInt();
    if (++obj->depth != 1) {
        __osRestoreInt(mask);
        osRecvMesg(&obj->queue, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    mask2 = __osDisableInt();
    if (--obj->depth != 0) {
        __osRestoreInt(mask2);
        osSendMesg(&obj->queue, 0, 1);
        return;
    }
    __osRestoreInt(mask2);
}

/**
 * Initializes the lock held in a menu rules block.
 *
 * @behavior Clears the block's locked word and creates its one-slot message queue.
 * @param menuRules Rules block holding the lock word, message queue and message slot; MUST NOT be null.
 */
void Mutex_InitializeQueueLock(MenuRules *menuRules) {
    menuRules->locked = 0;
    osCreateMesgQueue(&menuRules->queue, &menuRules->message, 1);
}
