#ifndef COMMON_OSVISCALE_H
#define COMMON_OSVISCALE_H
#include <Pr/abi.h>
#include "types.h"

struct __OSViScale;
/**
 * @behavior Holds one axis of the video interface scale as a float factor, an offset and the packed scale register value.
 */
struct __OSViScale {
    f32 factor;
    u16 offset;
    u32 scale;
};

/**
 * @behavior Holds the libultra video interface context with state, retrace count, frame buffer, mode, control, message queue and X and Y scales.
 */
typedef struct __OSViContext {
    u16 state;
    u16 retraceCount;
    void *framep;
    OSViMode *modep;
    u32 control;
    OSMesgQueue *msgq;
    OSMesg msg;
    struct __OSViScale x;
    struct __OSViScale y;
} __OSViContext;

extern float g_videoScaleSignedConversionLimit;

struct VideoDeviceManager;
/**
 * @behavior Holds a libultra device manager with its active flag, thread, command, event and access queues and the DMA and extended DMA handlers.
 */
struct VideoDeviceManager {
    u32 active;
    OSThread *thread;
    OSMesgQueue *cmdQueue;
    OSMesgQueue *evtQueue;
    OSMesgQueue *acsQueue;
    s32 (*dma)(s32, u32, void *, u32);
    s32 (*edma)(void *, s32, u32, void *, u32);
};

extern double g_videoScaleUnsignedBias;

typedef OSViMode Modep;

struct __OSViScale;
typedef struct __OSViScale __OSViScale;

struct VideoDeviceManager;
typedef struct VideoDeviceManager VideoDeviceManager;

#endif
