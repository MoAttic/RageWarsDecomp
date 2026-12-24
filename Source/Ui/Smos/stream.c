#include "Resmgr/resmgr_string_memory.h"
#include "Scene/cache_allocateresourceat.h"
#include "Common/selectionscreenstate.h"
#include "Resmgr/stream.h"

/**
 * Sets two floats to -1.0.
 * @behavior Writes only the two outputs.
 * @param first receives -1.0.
 * @param second receives -1.0.
 */
void Stream_SetFloatPairToNegativeOne(float *first, float *second) {
    float value = -1.0f;
    *first = value;
    *second = value;
}

struct Record;

/**
 * Appends bytes at the write position of a stream buffer, creating its storage on first use.
 * @behavior A buffer without storage gets exactly byteCount bytes from the resource heap, with write position 0.
 *     Copies the bytes and advances the write position.
 * @param streamBuffer buffer to extend.
 * @param sourceData bytes to copy.
 * @param byteCount number of bytes. The total appended MUST NOT exceed the capacity.
 * @hazard Neither the capacity nor the allocation is checked, and the storage never grows; a first call that sizes
 *     the buffer too small makes the next append write past it.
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

s32 Cache_WaitForResourceLoads(struct ResourceLoadWorker *resourceLoadWorker);

/**
 * Copies the next bytes of a stream buffer and advances its read position.
 * @behavior Reads from data + readPosition.
 * @param readStream buffer to read; it MUST have storage.
 * @param destination receives byteCount bytes.
 * @param byteCount number of bytes to copy.
 * @hazard The read position is not checked against the written length or the capacity.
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
 * Gives a stream buffer storage of a fixed size when it has none.
 * @behavior Allocates from the resource heap, sets the capacity and clears the write position. A buffer that
 *     already has storage is left as it is. The read position is not written.
 * @param streamBuffer buffer to prepare.
 * @param capacityBytes storage size in bytes.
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
 * Releases a stream buffer's storage and resets it.
 * @behavior Frees the storage if there is any, then clears the data pointer, both positions and the capacity.
 * @param streamBuffer buffer to release.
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
 * Waits for pending resource loads and compacts the resource heap.
 * @behavior Blocks on g_resourceCacheWorker until its queue is drained, then calls Cache_DrainAndCompactResources.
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
