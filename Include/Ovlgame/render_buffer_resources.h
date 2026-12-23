#ifndef OVLGAME_RENDER_BUFFER_RESOURCES_H
#define OVLGAME_RENDER_BUFFER_RESOURCES_H
#include "types.h"
struct CacheResourceNode;
/**
 * The render buffer record (g_renderResourceRecord): the resource handles behind the render globals.
 * @behavior The render code finds the display lists, FIFO, frame buffers, depth buffer and audio heap by their resource handles in this record.
 */
struct RenderBufferResources {
    s32 ready;
    struct CacheResourceNode *displayLists;
    struct CacheResourceNode *fifo;
    struct CacheResourceNode *frameBuffers[3];
    struct CacheResourceNode *zBuffer;
    struct CacheResourceNode *audioHeap;
};
#endif
