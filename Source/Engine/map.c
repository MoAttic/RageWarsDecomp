#include "Common/weapon_marker_and_profile_views.h"
#include "Engine/map.h"

/* MAP.CPP */

void Map_ResetFramePool(void *batch) {
    s32 *p = (s32 *)batch;
    p[2] = p[1];
    p[3] = p[0] + ((p[1] * g_lightingBufferIndex) << 6);
}

s32 Map_ReserveEntries(struct MapBlockAllocatorView *map, s32 entryCount) {
    s32 firstReservedEntry;
    firstReservedEntry = 0;
    if ((((struct MapBlockAllocatorView *) ((s8 *) map))->remainingBlocks) >= entryCount) {
        firstReservedEntry = (((struct MapBlockAllocatorView *) ((s8 *) map))->nextBlockAddress);
        (((struct MapBlockAllocatorView *) ((s8 *) map))->nextBlockAddress) = (s32) (firstReservedEntry + (entryCount << 6));
        (((struct MapBlockAllocatorView *) ((s8 *) map))->remainingBlocks) = (s32) ((((struct MapBlockAllocatorView *) ((s8 *) map))->remainingBlocks) - entryCount);
    }
    return firstReservedEntry;
}
