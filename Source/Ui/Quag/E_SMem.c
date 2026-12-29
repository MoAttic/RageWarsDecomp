#include "Common/runtime_declarations.h"
#include "Scene/cache_allocateresourceat.h"
#include "Common/record.h"
#include "Ui/Quag/E_SMem.h"

/* Sets one heap usage stat {current, lowest, highest}: current = value clamped to +-1e8, then widens the range. */
#define FRAMEHEAP_SET_STAT(stat, value) (stat)[0] = (value); if ((stat)[0] < -100000000.0f) (stat)[0] = -100000000.0f; if ((stat)[0] > 100000000.0f) (stat)[0] = 100000000.0f; if ((stat)[0] < (stat)[1]) (stat)[1] = (stat)[0]; if ((stat)[2] < (stat)[0]) (stat)[2] = (stat)[0];
/**
 * Empties the current frame heap buffer.
 * @behavior Puts the low cursor at the buffer start and the high cursor at its end, records the start as mark 0, zeroes the mark depth and sets the statistics to the buffer size free and nothing used, widening their recorded minimum and maximum.
 */
void ESmem_ResetFrameHeap(void) {
    f32 size;
    size = (f32)g_frameHeapBufferBytes;
    g_frameHeapLowCursor = g_frameHeapBuffers[g_frameHeapBufferIndex];
    g_frameHeapHighCursor = g_frameHeapBuffers[g_frameHeapBufferIndex] + g_frameHeapBufferBytes;
    g_frameHeapLowMarks[0] = g_frameHeapLowCursor;
    g_frameHeapMarkDepth = 0;
    FRAMEHEAP_SET_STAT(g_frameHeapFreeByteStats, size);
    FRAMEHEAP_SET_STAT(g_frameHeapLowUsageStats, 0.0f);
    FRAMEHEAP_SET_STAT(g_frameHeapHighUsageStats, 0.0f);
}

/**
 * Allocates from the low end of the frame heap.
 * @behavior Rounds the size up to 8 bytes, advances g_frameHeapLowCursor and updates the low usage and free byte statistics, clamped to plus or minus 1e8, with their minimum and maximum.
 * @param byteCount bytes wanted; MUST NOT be negative.
 * @return the block address, valid until a reset, buffer swap or restore of an earlier mark.
 * @hazard No check against the high cursor; an oversized request overlaps other allocations or leaves the buffer.
 */
s32 ESmem_AllocateFrameHeapLow(s32 byteCount) {
    s32 amount;
    s32 result;
    f32 value;

    amount = (byteCount + 7) & -8;
    value = g_frameHeapLowUsageStats[0] + (f32)amount;
    result = g_frameHeapLowCursor;
    g_frameHeapLowCursor = result + amount;
    g_frameHeapLowUsageStats[0] = value;
    if (value < g_frameHeapLowAllocationStatLowerLimit) {
        g_frameHeapLowUsageStats[0] = g_frameHeapLowAllocationStatLowerLimit;
    }
    if (g_frameHeapLowUsageStats[0] > *(&g_frameHeapLowAllocationStatLowerLimit + 1)) {
        g_frameHeapLowUsageStats[0] = *(&g_frameHeapLowAllocationStatLowerLimit + 1);
    }
    if (g_frameHeapLowUsageStats[0] < g_frameHeapLowUsageStats[1]) {
        g_frameHeapLowUsageStats[1] = g_frameHeapLowUsageStats[0];
    }
    if (g_frameHeapLowUsageStats[2] < g_frameHeapLowUsageStats[0]) {
        g_frameHeapLowUsageStats[2] = g_frameHeapLowUsageStats[0];
    }

    g_frameHeapFreeByteStats[0] += (f32)-amount;
    value = g_frameHeapFreeByteStats[0];
    if (value < g_frameHeapLowAllocationStatLowerLimit) {
        g_frameHeapFreeByteStats[0] = g_frameHeapLowAllocationStatLowerLimit;
    }
    if (*(&g_frameHeapLowAllocationStatLowerLimit + 1) < g_frameHeapFreeByteStats[0]) {
        g_frameHeapFreeByteStats[0] = *(&g_frameHeapLowAllocationStatLowerLimit + 1);
    }
    if (g_frameHeapFreeByteStats[0] < g_frameHeapFreeByteStats[1]) {
        g_frameHeapFreeByteStats[1] = g_frameHeapFreeByteStats[0];
    }
    if (g_frameHeapFreeByteStats[2] < g_frameHeapFreeByteStats[0]) {
        g_frameHeapFreeByteStats[2] = g_frameHeapFreeByteStats[0];
    }
    return result;
}

/**
 * Releases the low-end allocations made since the latest mark and pops it.
 * @behavior Sets the low cursor to the current mark, decrements the mark depth and updates the low usage and free byte statistics. At depth 0 it rewinds to the buffer start.
 * @invariant Each call SHOULD pair with an earlier ESmem_PushFrameHeapMark.
 * @bug The statistics move the wrong way: the released bytes are added to low usage and subtracted from free bytes. The cursor itself is restored correctly.
 * @hazard A call at depth 0 leaves the depth at -1, so the next restore reads before the mark array.
 */
void ESmem_RestoreFrameHeapMark(void) {
    s32 index;
    s32 value;
    s32 amount;
    f32 fvalue;

    index = g_frameHeapMarkDepth;
    value = g_frameHeapLowMarks[index];
    amount = value - g_frameHeapLowCursor;
    fvalue = g_frameHeapLowUsageStats[0] + (f32)-amount;
    g_frameHeapMarkDepth = index - 1;
    g_frameHeapLowCursor = value;
    g_frameHeapLowUsageStats[0] = fvalue;
    if (fvalue < g_frameHeapRestoreStatLowerLimit) {
        g_frameHeapLowUsageStats[0] = g_frameHeapRestoreStatLowerLimit;
    }
    if (g_frameHeapLowUsageStats[0] > *(&g_frameHeapRestoreStatLowerLimit + 1)) {
        g_frameHeapLowUsageStats[0] = *(&g_frameHeapRestoreStatLowerLimit + 1);
    }
    if (g_frameHeapLowUsageStats[0] < g_frameHeapLowUsageStats[1]) {
        g_frameHeapLowUsageStats[1] = g_frameHeapLowUsageStats[0];
    }
    if (g_frameHeapLowUsageStats[2] < g_frameHeapLowUsageStats[0]) {
        g_frameHeapLowUsageStats[2] = g_frameHeapLowUsageStats[0];
    }

    g_frameHeapFreeByteStats[0] += (f32)amount;
    if (g_frameHeapFreeByteStats[0] < g_frameHeapRestoreStatLowerLimit) {
        g_frameHeapFreeByteStats[0] = g_frameHeapRestoreStatLowerLimit;
    }
    if (*(&g_frameHeapRestoreStatLowerLimit + 1) < g_frameHeapFreeByteStats[0]) {
        g_frameHeapFreeByteStats[0] = *(&g_frameHeapRestoreStatLowerLimit + 1);
    }
    if (g_frameHeapFreeByteStats[0] < g_frameHeapFreeByteStats[1]) {
        g_frameHeapFreeByteStats[1] = g_frameHeapFreeByteStats[0];
    }
    if (g_frameHeapFreeByteStats[2] < g_frameHeapFreeByteStats[0]) {
        g_frameHeapFreeByteStats[2] = g_frameHeapFreeByteStats[0];
    }
}

/**
 * Allocates from the high end of the frame heap.
 * @behavior Rounds the size up to 8 bytes, lowers g_frameHeapHighCursor and updates the high usage and free byte statistics, clamped to plus or minus 1e8, with their minimum and maximum.
 * @param byteCount bytes wanted; MUST NOT be negative.
 * @return the block address, valid until a reset or buffer swap.
 * @hazard No check against the low cursor; an oversized request overlaps other allocations or leaves the buffer.
 */
s32 ESmem_AllocateFrameHeapHigh(s32 byteCount) {
    s32 amount;
    s32 result;

    amount = (byteCount + 7) & -8;
    g_frameHeapHighUsageStats[0] += (f32)amount;
    result = g_frameHeapHighCursor - amount;
    g_frameHeapHighCursor = result;
    if (g_frameHeapHighUsageStats[0] < g_frameHeapHighAllocationStatLowerLimit) {
        g_frameHeapHighUsageStats[0] = g_frameHeapHighAllocationStatLowerLimit;
    }
    if (g_frameHeapHighUsageStats[0] > *(&g_frameHeapHighAllocationStatLowerLimit + 1)) {
        g_frameHeapHighUsageStats[0] = *(&g_frameHeapHighAllocationStatLowerLimit + 1);
    }
    if (g_frameHeapHighUsageStats[0] < g_frameHeapHighUsageStats[1]) {
        g_frameHeapHighUsageStats[1] = g_frameHeapHighUsageStats[0];
    }
    if (g_frameHeapHighUsageStats[2] < g_frameHeapHighUsageStats[0]) {
        g_frameHeapHighUsageStats[2] = g_frameHeapHighUsageStats[0];
    }

    g_frameHeapFreeByteStats[0] += (f32)-amount;
    if (g_frameHeapFreeByteStats[0] < g_frameHeapHighAllocationStatLowerLimit) {
        g_frameHeapFreeByteStats[0] = g_frameHeapHighAllocationStatLowerLimit;
    }
    if (*(&g_frameHeapHighAllocationStatLowerLimit + 1) < g_frameHeapFreeByteStats[0]) {
        g_frameHeapFreeByteStats[0] = *(&g_frameHeapHighAllocationStatLowerLimit + 1);
    }
    if (g_frameHeapFreeByteStats[0] < g_frameHeapFreeByteStats[1]) {
        g_frameHeapFreeByteStats[1] = g_frameHeapFreeByteStats[0];
    }
    if (g_frameHeapFreeByteStats[2] < g_frameHeapFreeByteStats[0]) {
        g_frameHeapFreeByteStats[2] = g_frameHeapFreeByteStats[0];
    }
    return result;
}

/**
 * Allocates the two frame heap buffers and readies the first.
 * @behavior Rounds the size up to 8 bytes, allocates two buffers of that size, selects buffer 0, resets it and sets g_frameHeapsAllocated.
 * @param heapBytes size of each buffer in bytes.
 * @note A second call without ESmem_FreeFrameHeaps leaks the earlier buffers.
 */
void ESmem_InitializeFrameHeaps(s32 heapBytes) {
    s32 size;

    size = (heapBytes + 7) & ~7;
    g_frameHeapBuffers[0] = Cache_AllocateMemory(size);
    g_frameHeapBuffers[1] = Cache_AllocateMemory(size);
    g_frameHeapBufferBytes = size;
    g_frameHeapBufferIndex = 0;
    ESmem_ResetFrameHeap();
    g_frameHeapsAllocated = 1;
}

/**
 * Frees both frame heap buffers.
 * @behavior When allocated, frees the buffers, zeroes their pointers and clears g_frameHeapsAllocated; otherwise does nothing.
 * @hazard The allocation cursors keep pointing into the freed memory.
 */
void ESmem_FreeFrameHeaps(void) {
    if (g_frameHeapsAllocated != 0) {
        Cache_FreeMemory(g_frameHeapBuffers[0]);
        Cache_FreeMemory(g_frameHeapBuffers[1]);
        g_frameHeapBuffers[0] = 0;
        g_frameHeapBuffers[1] = 0;
        g_frameHeapsAllocated = 0;
    }
}

/**
 * Switches to the other frame heap buffer and empties it.
 * @behavior Toggles g_frameHeapBufferIndex and calls ESmem_ResetFrameHeap. Blocks in the previous buffer stay intact until the next swap.
 */
void ESmem_SwapFrameHeap(void) {
    void ESmem_ResetFrameHeap(void);
    g_frameHeapBufferIndex = 1 - g_frameHeapBufferIndex;
    ESmem_ResetFrameHeap();
}

/**
 * Records the low cursor so later low-end allocations can be released together.
 * @behavior Increments the mark depth and stores the cursor in g_frameHeapLowMarks.
 * @hazard The array holds 16 entries including mark 0 and the depth is not checked; more than 15 nested marks overrun it.
 */
void ESmem_PushFrameHeapMark(void) {
    g_frameHeapLowMarks[++g_frameHeapMarkDepth] = g_frameHeapLowCursor;
}

/**
 * Restarts the minimum and maximum tracking of the frame heap statistics.
 * @behavior For the free byte, low usage and high usage statistics, copies the current value into both the minimum and maximum slots.
 */
void ESmem_ResetFrameHeapUsageRanges(void) {
    float *p0 = &g_frameHeapFreeByteStats[1];
    float *p1 = &g_frameHeapLowUsageStats[1];
    float *p2 = &g_frameHeapHighUsageStats[1];
    float a = p0[-1];
    float b = p1[-1];
    float c = p2[-1];
    p0[0] = a;
    p0[1] = a;
    p1[0] = b;
    p1[1] = b;
    p2[0] = c;
    p2[1] = c;
}

#if !(defined(VERSION_US_REV1))
const float g_frameHeapLowAllocationStatLowerLimit_StorageWords[2] = {
    -100000000.0f, 100000000.0f,
};
#endif

#if defined(VERSION_US_REV1)
const float g_ESmem_AllocateFrameHeapLowConstants[2] = {
    -100000000.0f, 100000000.0f,
};
#endif

#if !(defined(VERSION_US_REV1))
const float g_frameHeapRestoreStatLowerLimit_StorageWords[2] = {
    -100000000.0f, 100000000.0f,
};
#endif

#if defined(VERSION_US_REV1)
const float g_ESmem_RestoreFrameHeapMarkConstants[2] = {
    -100000000.0f, 100000000.0f,
};
#endif

#if !(defined(VERSION_US_REV1))
const float g_frameHeapHighAllocationStatLowerLimit_StorageWords[2] = {
    -100000000.0f, 100000000.0f,
};
#endif

#if defined(VERSION_US_REV1)
const float g_ESmem_AllocateFrameHeapHighConstants[2] = {
    -100000000.0f, 100000000.0f,
};
#endif
