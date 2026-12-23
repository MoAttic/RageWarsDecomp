#include "Resmgr/resmgr_string_memory.h"
#include "Scene/cache_allocateresourceat.h"
#include "Common/selectionscreenstate.h"

/**
 * Stores -1.0 into both outputs.
 * @param first receives -1.0.
 * @param second receives -1.0.
 * @behavior Marks both values as unset by writing minus one to each.
 */
void Stream_SetFloatPairToNegativeOne(float *first, float *second) {
    float value = -1.0f;
    *first = value;
    *second = value;
}

struct Record;

/**
 * Appends bytes to a stream buffer, allocating it at the first write.
 * @param streamBuffer buffer to extend.
 * @param sourceData bytes to copy.
 * @param byteCount number of bytes to copy.
 * @behavior Adds bytes to the end of a stream buffer, creating its storage on the first write.
 */
void StreamBufferAppend(StreamBuffer *streamBuffer, const void *sourceData, s32 byteCount) {
    if ((streamBuffer->data) == 0) {
        void *allocation = Cache_AllocateMemory(byteCount);
        streamBuffer->data = allocation;
        streamBuffer->writePosition = 0;
        streamBuffer->capacity = byteCount;
    }
    {
        s32 t_c = streamBuffer->writePosition;
        u8 *t_0 = streamBuffer->data;
        XPlus_CopyBytes(t_0 + t_c, sourceData, byteCount);
    }
    streamBuffer->writePosition = (streamBuffer->writePosition) + byteCount;
}

void Cache_DrainAndCompactResources(s32);

s32 Cache_WaitForResourceLoads(struct ResourceLoadWorker *resourceLoadWorker);

/**
 * Copies bytes from the stream buffer's read position and advances it.
 * @param readStream buffer to read.
 * @param destination receives the bytes.
 * @param byteCount number of bytes to copy.
 * @behavior Takes the next bytes from a stream buffer in order and moves its read position past them.
 */
void StreamBufferRead(StreamBuffer *readStream, void *destination, s32 byteCount)
{
  const u8 *sourceBytes;
  const u8 *readCursor;
  readCursor = readStream->data;
  readCursor = readCursor + readStream->readPosition;
  sourceBytes = readCursor;
  XPlus_CopyBytes(destination, sourceBytes, byteCount);
  readStream->readPosition = readStream->readPosition + byteCount;
}

/**
 * Allocates the stream buffer's storage when it has none.
 * @param streamBuffer buffer to prepare.
 * @param capacityBytes size of the storage in bytes.
 * @behavior Gives a stream buffer storage of the requested size, unless it already has some.
 */
void StreamBufferAllocate(StreamBuffer *streamBuffer, s32 capacityBytes) {
    if (streamBuffer->data == 0) {
        void *allocation = Cache_AllocateMemory(capacityBytes);
        streamBuffer->data = allocation;
        streamBuffer->writePosition = 0;
        streamBuffer->capacity = capacityBytes;
    }
}

/**
 * Frees the stream buffer's storage and clears its positions and capacity.
 * @param streamBuffer buffer to release.
 * @behavior Empties a stream buffer and releases its storage.
 */
void StreamBufferFree(StreamBuffer *streamBuffer) {
    void *bufferData;
    bufferData = streamBuffer->data;
    if (bufferData != 0) {
        Cache_FreeMemory(bufferData);
        streamBuffer->data = 0;
    }
    streamBuffer->writePosition = 0;
    streamBuffer->readPosition = 0;
    streamBuffer->capacity = 0;
}

/**
 * Waits for the pending resource loads and compacts the resource cache.
 * @behavior Blocks until all pending resource loads finish and the resource cache is tidy.
 */
void Stream_DrainResourceWork(void) {
    Cache_WaitForResourceLoads(&g_resourceCacheWorker);
    Cache_DrainAndCompactResources(0);
}

#if !(defined(VERSION_US_REV1))

#endif

#if defined(VERSION_EU_X)
char s_extSuffixText[4] =
    " EXT";
#endif

#if defined(VERSION_DE)
unsigned int k_MenuDrawscreenstackData[1] = {
    0x0029A164,
};
#endif

#if defined(VERSION_US_REV1)

#endif

#if defined(VERSION_EU)

#endif

#if defined(VERSION_US)

#endif

/* Retained data for this translation unit. */
#if defined(VERSION_EU)
const unsigned int g_controllerButtonDispatchTableEu[1] = {
    0x14C00009,
};
#endif
#if defined(VERSION_US)
const float g_controllerButtonDispatchTableUs[1] = {
    2.0f,
};
#endif
