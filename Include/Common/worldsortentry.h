#ifndef COMMON_WORLDSORTENTRY_H
#define COMMON_WORLDSORTENTRY_H
#include "Common/packed_callback_symbols.h"
#include "types.h"
#include "Pr/ultratypes.h"
#include "Pr/rcp.h"
#include "Pr/os_thread.h"
#include "Pr/os_message.h"
#include "Pr/os_exception.h"
#include "Pr/os_tlb.h"
#include "Pr/os_pi.h"
#include "Pr/os_vi.h"
#include "Pr/os_ai.h"
#include "Pr/os_time.h"
#include "Pr/os_cont.h"
#include "Pr/os_pfs.h"
#include "Pr/os_gbpak.h"
#include "Pr/os_voice.h"
#include "Pr/os_cache.h"
#include "Pr/os_debug.h"
#include "Pr/os_system.h"
#include "Pr/os_eeprom.h"
#include "Pr/os_flash.h"
#include "Pr/os_host.h"
#include "Pr/os_convert.h"
#include "Pr/os_rdp.h"
#include "Pr/os_motor.h"
#include "Pr/os_libc.h"
#include "Pr/region.h"
#include "Pr/rmon.h"
#include "Pr/sptask.h"
#include "Pr/mbi.h"
#include "Pr/libaudio.h"
#include "Pr/gu.h"
#include "Pr/ramrom.h"
#include "Pr/sp.h"
#include "Pr/ucode.h"
#include "Pr/ultraerror.h"
#include "Pr/ultralog.h"
#include <Pr/sched.h>
#include "Common/sharedplayer.h"
#include "Common/resident_event_handler.h"
/**
 * Sort entry pairing an item with its distance.
 *
 * @behavior World drawing orders its items by the distance.
 */
typedef struct WorldSortEntry {
    /** Item handle. @behavior MUST travel with its distance when entries are sorted. */
    s32 item;
    /** Distance from the camera. @behavior Sorting MUST compare it. */
    f32 distance;
} WorldSortEntry;

struct Def;
/**
 * Definition record of an actor, seen through its type, flags and id.
 *
 * @behavior Scene state code reads it to pick switches and pickups.
 */
struct Def {
    /** Definition type. @behavior 9 and 10 MUST honour the flag word. */
    s32 type;
    /** Flag word. @behavior Bit 0x200 MUST stop the state bit change for types 9 and 10. */
    s32 flags; /* 0x4 */
    /** Definition bytes 0x8 to 0x27. @readers none through this layout. @behavior Fields unnamed. */
    char pad8[0x20];
    /** Id at offset 0x28. @behavior 3030 MUST name the flag return pickup. */
    s16 id;
};
typedef struct Def Def;
struct Def;

struct Shared_World;



extern float g_schedulerVideoYScale;


struct Shared_World;





struct Panel;
/**
 * Scheduler state, laid out like the OSSched record of libultra.
 *
 * @behavior The scheduler thread keeps its messages, queues, thread and task lists here.
 */
struct Panel {
    /** Message posted on each retrace. @behavior Its type MUST mark the scheduler as active. */
    OSScMsg retraceMessage;
    /** Message posted before a reset. @behavior Its type MUST be 4. */
    OSScMsg prenmiMessage;
    /** Interrupt queue. @behavior Hardware events MUST be routed to it. */
    char row0[24];
    /** Message slots of the interrupt queue. @behavior MUST hold eight messages. */
    char row0Slots[32];
    /** Command queue. @behavior Clients MUST post tasks to it. */
    char row1[24];
    /** Message slots of the command queue. @behavior MUST hold eight messages. */
    char row1Slots[32];
    /** Scheduler thread storage. @behavior osCreateThread MUST receive it. */
    char elements[0x2E0 - 0xB0];
    /** Registered clients. @behavior Retrace MUST notify each one. */
    s32 clientList;
    /** First pending audio task. @behavior MAY be null. */
    s32 audioListHead;
    /** First pending graphics task. @behavior MAY be null. */
    s32 gfxListHead;
    /** Last pending audio task. @behavior MUST be null when the head is null. */
    s32 audioListTail;
    /** Last pending graphics task. @behavior MUST be null when the head is null. */
    s32 gfxListTail;
    /** Task on the signal processor. @behavior MAY be null. */
    s32 curRSPTask;
    /** Task on the display processor. @behavior MAY be null. */
    s32 curRDPTask;
    /** Retraces counted. @behavior MUST advance on each retrace. */
    s32 frameCount;
    /** Set when an audio task is due. @behavior The scheduler MUST clear it once the task starts. */
    s32 doAudio;
};


extern int g_schedulerRdpBufferSetFlag;



struct LevelActor;
struct Shared_World;

extern float g_sceneImageVectorTolerance;







struct OSScClientWork;
/**
 * Scheduler client list node.
 *
 * @behavior The scheduler posts retrace messages to the queue of every client.
 */
struct OSScClientWork {
    /** Next client. @behavior MUST be null at the end. */
    struct OSScClientWork *next;
    /** Message queue of the client. @behavior The scheduler MUST post to it. */
    OSMesgQueue *queue;
};












struct IntPair;


extern int g_schedulerShutdownPending;




struct OSScClientWork;



struct ImageSet;
/**
 * Image set descriptor.
 *
 * @behavior Gives the grid and size of the images of a set.
 */
struct ImageSet {
    /** Images per row. @behavior MUST NOT be zero. */
    u16 columns;
    /** Rows of images. @behavior MUST NOT be zero. */
    u16 rows;
    /** Width of each image. @behavior Drawing MUST use it. */
    u16 width;
    /** Height of each image. @behavior Drawing MUST use it. */
    u16 height;
};

struct ImageSet;
typedef struct ImageSet ImageSet;


struct OSScClientWork;
typedef struct OSScClientWork OSScClientWork;

















struct Panel;
typedef struct Panel Panel;









extern f32 g_schedulerAudioDuration;
extern s32 g_schedulerRetraceCount;
#endif
