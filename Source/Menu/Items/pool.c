#include "Menu/scene_resource_preview_and_collision_views.h"
#include "Engine/Cache/list.h"
#include "Pool/pool.h"

/* Initialises the pool's active and free object lists, moves the pool's four entries onto the free
   list and clears the pool's effect mask. */
/**
 * Prepares the four entry pool of a scene.
 * @param pool scene that owns the entries.
 * @behavior Leaves all four entries on the free list, the active list empty and the effect mask cleared.
 */
void Pool_InitEntryPool(Scene *pool) {
    s32 i;
    struct SkyLayerRuntimeView *entry;

    List_InitializeIntrusive(&pool->activeObjects, 0, 4);
    List_InitializeIntrusive(&pool->freeObjects, 0, 4);
    for (i = 0, entry = pool->entries; i < 4; i++, entry++) {
        List_AppendIntrusive(&pool->freeObjects, entry);
    }
    pool->effectMask = 0;
}
