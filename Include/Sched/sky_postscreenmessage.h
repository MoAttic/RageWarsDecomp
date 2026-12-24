#ifndef SCHED_SKY_POSTSCREENMESSAGE_H
#define SCHED_SKY_POSTSCREENMESSAGE_H
#include "Common/sky_layers.h"
#include "Common/gameplay_camera.h"
#include "Common/virtual_pager.h"
typedef struct AnimationInfo AnimationInfo;
typedef struct Block10 Block10;
typedef struct PagerState PagerState;
typedef struct BlockVirtualFreeVirtualRegion BlockVirtualFreeVirtualRegion;
typedef struct Rotor Rotor;
struct ResourcePageMapping;
/**
 * Rotor fields of a sky layer.
 * @behavior Sky code reads the descriptor, mask, angles, throttle, phase, speed and trim through this layout.
 */
struct Rotor {
    char pad0[0xC];
    struct CROMSkyLayer *descriptor;
    u16 mask;
    char pad12[0xA];
    f32 angleA;
    f32 angleB;
    char pad24[0x1E4];
    f32 throttle;
    f32 phase;
    f32 speed;
    f32 phaseScale;
    char pad218[4];
    f32 trim;
};
/**
 * Reusable object with its counters.
 * @behavior Sky code reads the collision counter and the reserved words through this layout.
 */
struct Reusable {
    s32 reservedWord;
    char pad4[0x10];
    s32 collisionCounter;
    char pad18[0x70];
    s32 reservedWord2;
    char pad8C[0x10];
    s32 reservedWord3;
    char padA0[0x10];
    s32 reservedWord4;
    s32 reservedWord5;
    char padB8[0xC];
    s32 reservedWord6;
};
typedef struct Reusable Reusable;
/**
 * Request to free a virtual region.
 * @behavior The pager reads the type, value and data of the request from this record.
 */
struct BlockVirtualFreeVirtualRegion {
    s16 type;
    s16 pad;
    s32 value;
    void *data;
};
/**
 * State of the resource pager.
 * @behavior The pager keeps its counters, queues, thread stacks, slots, channels, page list and regions in this record.
 */
struct PagerState {
    struct PagerCounters counters;
    s16 eventMessage;
    char pad22[2];
    OSMesgQueue completion; /* pager completion queue, 0x18 bytes at +0x24 (g_resourcePagerCompletionQueue) */
    char list0Data[0xC0 - 0x3C];
    char queue[0x2F0 - 0xC0]; /* thread 1 (osCreateThread) */
    char pool[0x4F0 - 0x2F0]; /* its stack */
    char queueData[0x720 - 0x4F0]; /* thread 2 (Vhandler_RunPagerDispatcher); its address is also thread 1's stack top */
    char pool2[0x920 - 0x720]; /* thread 2's stack */
    SlotVirtualInitializePagerEuroExtended slots[24];
    OSMesgQueue jobs;
    char list1Data[0xAD8 - 0xAB8];
    OSMesgQueue pending;
    char list2Data[0xB10 - 0xAF0];
    Channels channels[8];
    struct ResourcePageMapping *head; /* pager LRU list (head, tail), appended by Virtual_AppendPageChainNode; = g_pagerLruHead */
    union { s32 fBF4; struct ResourcePageMapping *tail; };
    u8 lookup[256];
    ControllerInitStatusBytes entries[24];
    struct Region regions; /* the first page region: ROM pages at source, slot map lookup */
    s16 fD70;
    s16 fD72;
    char padD74[4];
};
extern struct PagerState g_resourcePager;
/**
 * Pager operation request.
 * @behavior The pager reads the operation, source address, region and completion queue from this record.
 */
struct Block10 {
    s16 operation;
    s16 pad;
    s32 sourceAddress;
    void *region;
    void **completionQueue;
};
/**
 * Frame count and frames of an animation.
 * @behavior Animation code reads the frame count and the frames through this layout.
 */
struct AnimationInfo {
    s32 frameCount;
    char pad0[0x4 - 0x0 - sizeof(s32)];
    s32 reservedWord;
    char pad4[0x8 - 0x4 - sizeof(s32)];
    void * frames;
};
extern f32 Gsky_StepValueTowardTarget(s32 stepContext, f32 value, f32 target, f32 step);
extern CCameraText *Sky_PostScreenMessage(void *owner, void *pool, u8 *text, s32 kind, f32 size, s32 target);

void Sched_HandleRetrace(OSSched *sc);

void Sched_HandleRdpCompletion(OSSched *sc);

void Sched_HandleTaskCommands(void *scheduler);
#endif
