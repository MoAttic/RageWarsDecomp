#include "Menu/scene_resource_preview_and_collision_views.h"
#include "Engine/Cache/list.h"
#include "Pool/pool.h"

/**
 * Initializes the scene effect pool of a camera with all four entries free.
 * @param pool Scene effect storage to initialize. MUST be valid.
 * @behavior Empties activeObjects and freeObjects, appends the four entries to freeObjects and clears effectMask.
 */
void Pool_InitEntryPool(Scene *pool) {
    s32 i;
    struct SkyLayerRuntime *entry;

    List_InitializeIntrusive(&pool->activeObjects, 0, 4);
    List_InitializeIntrusive(&pool->freeObjects, 0, 4);
    for (i = 0, entry = pool->entries; i < 4; i++, entry++) {
        List_AppendIntrusive(&pool->freeObjects, entry);
    }
    pool->effectMask = 0;
}
