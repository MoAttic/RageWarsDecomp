#ifndef SCHED_SKY_POSTSCREENMESSAGE_H
#define SCHED_SKY_POSTSCREENMESSAGE_H
#include "Common/sky_layers.h"
#include "Common/gameplay_camera.h"
#include "Common/virtual_pager.h"
#include "Common/small_records.h"
#include "World/collision_records.h"
typedef struct Block10 Block10;
typedef struct PagerState PagerState;
typedef struct BlockVirtualFreeVirtualRegion BlockVirtualFreeVirtualRegion;
typedef struct Rotor Rotor;
struct ResourcePageMapping;
/**
 * A sky layer record as the rotor update and the layer sorts use it.
 * @behavior Sky code advances the throttle, phase, scroll and depth of the wrapped layer.
 */
struct Rotor {
    /** The sky layer runtime record. @behavior MUST stay the first member. */
    SkyLayerRuntime layer;
};
/**
 * The current collision result as the reset code writes it, with the contact records at 0x9C to 0xC4.
 * @behavior Resetting MUST zero the hit instances and contact words and set the part index to -1.
 */
struct Reusable {
    /** First hit instance. @behavior A reset MUST zero it. */
    struct LevelActor *instance0;
    /** Model word of the first instance. @behavior A reset MUST NOT change it. */
    s32 instanceValue4;
    /** Contact point of the first instance. @behavior A reset MUST NOT change it. */
    CVector3 vec8;
    /** Part index of the first instance. @behavior A reset MUST set it to -1. */
    s32 value;
    /** Part record of the struck instance. @behavior A reset MUST NOT change it. */
    struct Block70 block18;
    /** Second hit instance. @behavior A reset MUST zero it. */
    struct LevelActor *instance88;
    /** Model word of the second instance. @behavior A reset MUST NOT change it. */
    s32 instanceValue8C;
    /** Contact point of the second instance. @behavior A reset MUST NOT change it. */
    CVector3 vec90;
    /** Flags of the first surface contact. @behavior A reset MUST zero them. */
    s32 contactFlags9C;
    /** Point of the first surface contact. @behavior Particle code reads it while the flags are set. */
    CVector3 vecA0;
    char padAC[0xB0 - 0xAC];
    /** Flags of the second surface contact. @behavior A reset MUST zero them. */
    s32 contactFlagsB0;
    /** Flags of the third surface contact. @behavior A reset MUST zero them. */
    s32 contactFlagsB4;
    /** Point of the third surface contact. @behavior Particle code reads it while the flags are set. */
    CVector3 vecB8;
    /** Model word of the last contact record. @behavior A reset MUST zero it. */
    s32 instanceValueC4;
};
typedef struct Reusable Reusable;
/**
 * Request to free a virtual region.
 * @behavior The pager reads the type, value and data of the request from this record.
 */
struct BlockVirtualFreeVirtualRegion {
    /** Request type. @behavior MUST be 2 for a release. */
    s16 type;
    /** Virtual start address of the region. @behavior MUST come from the region allocation. */
    s32 value;
    /** Completion queue. @behavior The pager MUST answer on it. */
    void *data;
};
/**
 * State of the resource pager.
 * @behavior The pager keeps its counters, queues, thread stacks, slots, channels, page list and regions in this record.
 */
struct PagerState {
    /** Pager statistics. @behavior MUST stay the first member. */
    struct PagerCounters counters;
    /** Event message of the pager. @behavior Its address MUST be posted on the hardware event. */
    s16 eventMessage;
    /** Queue of pager requests. @behavior The dispatcher MUST take its requests from it. */
    OSMesgQueue completion;
    /** Message buffer of the request queue. @behavior MUST hold 33 messages. */
    char list0Data[0xC0 - 0x3C];
    /** Page load worker thread record. @behavior MUST be started once, at initialization. */
    char queue[0x2F0 - 0xC0];
    /** Stack of the page load worker. @behavior MUST be filled before the thread is created. */
    char pool[0x4F0 - 0x2F0];
    /** Dispatcher thread record; its address also tops the worker stack. @behavior MUST be started once. */
    char queueData[0x720 - 0x4F0];
    /** Stack of the dispatcher thread. @behavior MUST be filled before the thread is created. */
    char pool2[0x920 - 0x720];
    /** Page mappings. @behavior Each MUST be linked into the page list at initialization. */
    SlotVirtualInitializePagerEuroExtended slots[24];
    /** Queue of free page load jobs. @behavior A fault MUST take a job from it. */
    OSMesgQueue jobs;
    /** Message buffer of the free job queue. @behavior MUST hold 8 messages. */
    char list1Data[0xAD8 - 0xAB8];
    /** Queue of jobs for the load worker. @behavior The worker MUST take its jobs from it. */
    OSMesgQueue pending;
    /** Message buffer of the pending queue. @behavior MUST hold 8 messages. */
    char list2Data[0xB10 - 0xAF0];
    /** Page load jobs. @behavior Each MUST be queued as free at initialization. */
    Channels channels[8];
    /** Head of the page list, appended by Virtual_AppendPageChainNode. @behavior Starts empty. */
    struct ResourcePageMapping *head;
    union {
        /** The tail as a word. @behavior Initialization MUST clear it. */
        s32 fBF4;
        /** Tail of the page list. @behavior New mappings MUST be linked after it. */
        struct ResourcePageMapping *tail;
    };
    /** Page table of the first region. @behavior Initialization MUST fill it with 0xFF. */
    u8 lookup[256];
    /** Status entries, one per mapping. @behavior Initialization MUST set them to all ones. */
    ControllerInitStatusBytes entries[24];
    /** First page region, over the ROM pages. @behavior Its page table MUST be lookup. */
    struct Region regions;
    /** Set when expansion memory is mapped. @behavior MUST be 1 after the mapping. */
    s16 fD70;
    /** Also set when expansion memory is mapped. @behavior MUST be cleared before the mapping test. */
    s16 fD72;
};
/** The resource pager. */
extern struct PagerState g_resourcePager;
/**
 * Pager operation request.
 * @behavior The pager reads the operation, source address, region and completion queue from this record.
 */
struct Block10 {
    /** Request type. @behavior MUST be 3 for a region assignment. */
    s16 operation;
    /** Cartridge source address. @behavior MUST give the region size in bytes to back. */
    s32 sourceAddress;
    /** Region record. @behavior MUST stay allocated while the region is in use. */
    void *region;
    /** Completion queue. @behavior The pager MUST answer on it. */
    void **completionQueue;
};
extern f32 Gsky_StepValueTowardTarget(s32 stepContext, f32 value, f32 target, f32 step);
extern CCameraText *Sky_PostScreenMessage(void *owner, void *pool, u8 *text, s32 kind, f32 size, s32 target);

void Sched_HandleRetrace(OSSched *sc);

void Sched_HandleRdpCompletion(OSSched *sc);

void Sched_HandleTaskCommands(void *scheduler);
#endif
