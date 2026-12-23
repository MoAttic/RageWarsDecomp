#include "Common/cartridgereadworker.h"

/* MUTEX.CPP */

#include "Engine/Cache/mutex_layouts.h"
#include "Engine/Cache/mutex.h"

/**
 * Waits for a mutex-like object to be released.
 *
 * @behavior Returns at once when the nesting depth is zero. Otherwise it raises the depth with interrupts disabled and blocks on the object's message queue when the depth passes one. It then lowers the depth the same way and posts a message when the depth is not back at zero.
 * @param obj Object holding the nesting depth and its message queue.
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
        osRecvMesg(obj, 0, 1);
    } else {
        __osRestoreInt(mask);
    }
    mask2 = __osDisableInt();
    if (--obj->depth != 0) {
        __osRestoreInt(mask2);
        osSendMesg(obj, 0, 1);
        return;
    }
    __osRestoreInt(mask2);
}

/**
 * Prepares the lock of a menu rules block.
 *
 * @behavior Clears the locked flag and creates the block's one-slot message queue.
 * @param menuRules Rules block holding the lock flag and message queue.
 */
void Mutex_InitializeQueueLock(MenuRules *menuRules) {
    menuRules->locked = 0;
    osCreateMesgQueue(menuRules, &menuRules->message, 1);
}
