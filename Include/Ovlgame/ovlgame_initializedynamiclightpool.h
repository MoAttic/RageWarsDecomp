#ifndef OVLGAME_OVLGAME_INITIALIZEDYNAMICLIGHTPOOL_H
#define OVLGAME_OVLGAME_INITIALIZEDYNAMICLIGHTPOOL_H
#include "types.h"
#include "Common/objb.h"
/**
 * The dynamic-light pool: the active list, the free list holding all eight records, and the records.
 * @behavior The dynamic lights are kept in an active list, a free list and eight light records.
 */
struct CGameDynamicLight_t {
    IntrusiveList m_ActiveList;
    IntrusiveList m_FreeList;
    struct CDLight_t m_DLights[8];
};
extern void Ovlgame_InitializeDynamicLightPool(struct CGameDynamicLight_t*lightPool);
#endif
