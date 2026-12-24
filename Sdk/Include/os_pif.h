#ifndef OS_PIF_H
#define OS_PIF_H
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
#include <Pr/os_internal_reg.h>
#include <Pr/os_internal_si.h>
/* The controller and pak PIF RAM blocks and the SI access queue that the libultra os/pfs code shares. */
typedef struct OSPifRam {
    u32 ramarray[15];
    u32 pifstatus;
} OSPifRam;

typedef struct __OSContRequesFormat {
    u8 dummy, txsize, rxsize, cmd, typeh, typel, status, dummy1;
} __OSContRequesFormat;
extern struct OSPifRam g_controllerStatusPifBuffer;
extern struct OSPifRam g_controllerQueryPifBuffer;
extern u8 g_controllerChannelCount[];
extern OSMesgQueue g_peripheralDmaAccessQueue;
extern OSMesg g_peripheralDmaAccessMessage;
extern s32 g_peripheralAccessQueueInitialized[];
#endif
