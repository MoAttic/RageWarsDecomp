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
 * @behavior Sort entry pairing an item with its distance, used to order world draw items.
 */
typedef struct WorldSortEntry { s32 item; f32 distance; } WorldSortEntry;

struct Def;
/**
 * @behavior Partial view of a definition record exposing its type, flags at offset 0x4 and id at 0x28.
 */
struct Def {
    s32 type;
    s32 flags; /* 0x4 */
    char pad8[0x20];
    s16 id;
};
typedef struct Def Def;
struct Def;

struct Shared_World;



extern float g_schedulerVideoYScale;


struct Shared_World;





struct Panel;
/**
 * @behavior Scheduler panel with active flag, mode, two label rows with slots, an element block and scheduler client and task list state.
 */
struct Panel {
    s16 active;
    char pad2[0x20 - 2];
    s16 mode;
    char pad22[0x40 - 0x22];
    char row0[24];
    char row0Slots[32];
    char row1[24];
    char row1Slots[32];
    char elements[0x2E0 - 0xB0];
    s32 clientList;
    s32 audioListHead;
    s32 gfxListHead;
    s32 audioListTail;
    s32 gfxListTail;
    s32 curRSPTask;
    s32 curRDPTask;
    s32 frameCount;
    s32 doAudio;
};


extern int g_schedulerRdpBufferSetFlag;



struct LevelActor;
struct Shared_World;

extern float g_sceneImageVectorTolerance;







struct OSScClientWork;
/**
 * @behavior Scheduler client list node with a next link and the message queue that receives the client messages.
 */
struct OSScClientWork {
    struct OSScClientWork *next;
    OSMesgQueue *queue;
};












struct IntPair;


extern int g_schedulerShutdownPending;




struct OSScClientWork;



struct ImageSet;
/**
 * @behavior Image set descriptor with the column and row counts and the width and height of each image.
 */
struct ImageSet {
    u16 columns;
    u16 rows;
    u16 width;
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
