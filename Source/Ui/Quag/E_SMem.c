#include "Common/runtime_declarations.h"
#include "Scene/cache_allocateresourceat.h"
#include "Resmgr/frame_heap_marks.h"

/* Sets one heap usage stat {current, lowest, highest}: current = value clamped to +-1e8, then widens the range. */
#define FRAMEHEAP_SET_STAT(stat, value) (stat)[0] = (value); if ((stat)[0] < -100000000.0f) (stat)[0] = -100000000.0f; if ((stat)[0] > 100000000.0f) (stat)[0] = 100000000.0f; if ((stat)[0] < (stat)[1]) (stat)[1] = (stat)[0]; if ((stat)[2] < (stat)[0]) (stat)[2] = (stat)[0];
/**
 * Points the frame heap at the current buffer, with the low cursor at its start and the high cursor at its end, and resets the mark depth and usage statistics.
 * @behavior Leaves the frame heap empty, so every later allocation starts at the ends of the current buffer.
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
 * Takes a block from the low end of the frame heap, rounded up to 8 bytes, and updates the clamped usage and free byte statistics.
 * @param byteCount number of bytes wanted.
 * @return the address of the block.
 * @behavior Hands out the next block from the low end of the frame heap, which stays valid until the heap is reset or restored to an earlier mark.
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
 * Pops the last low end mark, moving the low cursor back to it and returning the released bytes to the usage and free byte statistics.
 * @behavior Releases every low end block taken since the latest mark, then drops that mark.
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
 * Takes a block from the high end of the frame heap, rounded up to 8 bytes, and updates the clamped usage and free byte statistics.
 * @param byteCount number of bytes wanted.
 * @return the address of the block.
 * @behavior Hands out the next block from the high end of the frame heap, which stays valid until the heap is reset.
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
 * Allocates the two frame heap buffers of the given size rounded up to 8 bytes and resets the heap on the first one.
 * @param heapBytes size of each buffer in bytes.
 * @behavior Creates the pair of frame heap buffers at the requested size and leaves the first one ready for allocation.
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
 * Frees the two frame heap buffers when they are allocated.
 * @behavior Gives both frame heap buffers back to the allocator. Calling it with no buffers allocated does nothing.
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
 * Switches to the other frame heap buffer and resets it.
 * @behavior Alternates between the two frame heap buffers and clears the one now in use, so each frame allocates from fresh space.
 */
void ESmem_SwapFrameHeap(void) {
    void ESmem_ResetFrameHeap(void);
    g_frameHeapBufferIndex = 1 - g_frameHeapBufferIndex;
    ESmem_ResetFrameHeap();
}

/**
 * Pushes the current low cursor as a new mark.
 * @behavior Records the present low end position so a later restore can release everything allocated after it.
 */
void ESmem_PushFrameHeapMark(void) {
    g_frameHeapLowMarks[++g_frameHeapMarkDepth] = g_frameHeapLowCursor;
}

/**
 * Propagates each statistics array's boundary sample into its two wrap-around slots.
 * @behavior Makes the free byte, low usage and high usage statistics read the same value across their wrap-around slots.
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
