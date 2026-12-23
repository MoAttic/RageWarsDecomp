#include "Common/weapon_marker_and_profile_views.h"
#include "Engine/map.h"

/* MAP.CPP */

/**
 * Rewinds the block allocator for the current lighting buffer.
 *
 * @behavior Restores the remaining block count to the total and points the next block at the base plus the total times the lighting buffer index, 64 bytes per block.
 * @param batch Allocator words: base address, total blocks, remaining blocks, next block address.
 */
void Map_ResetFramePool(void *batch) {
    s32 *p = (s32 *)batch;
    p[2] = p[1];
    p[3] = p[0] + ((p[1] * g_lightingBufferIndex) << 6);
}

/**
 * Reserves consecutive 64-byte blocks from the block allocator.
 *
 * @behavior Returns 0 when fewer than entryCount blocks remain. Otherwise it returns the address of the next block, advances the next block address by entryCount blocks and lowers the remaining count by entryCount.
 * @param map Block allocator.
 * @param entryCount Number of blocks to reserve.
 * @return Address of the first reserved block, or 0.
 */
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
