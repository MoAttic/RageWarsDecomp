#ifndef ENGINE_CACHE_MUTEX_H
#define ENGINE_CACHE_MUTEX_H
#include "types.h"
/**
 * Lock queue view for the resource heap mutex.
 *
 * @behavior Skips 0x18 bytes of queue header, then holds the single-message backing store pointer and the
 *    locked flag that Mutex_InitializeQueueLock initializes.
 */
struct MenuRules {
    char pad0[0x18];
    void *message; /* osCreateMesgQueue single-message backing store */
    s32 locked;
};
typedef struct MenuRules MenuRules;
void Mutex_InitializeQueueLock(struct MenuRules *menuRules);
#endif
