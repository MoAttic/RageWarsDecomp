#ifndef ENGINE_CACHE_CACHE_INITIALIZERESOURCECACHE_H
#define ENGINE_CACHE_CACHE_INITIALIZERESOURCECACHE_H
#include "Audio/hashtable.h"
#include "types.h"
#include "Engine/defs.h"
#include "../../../Sdk/Include/thread_queue.h"
#include "Common/manager.h"
#include "Common/effectrender.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/runtime_declarations.h"
#include "types.h"
#include "Engine/Cache/list.h"
#include "Common/packed_callback_symbols.h"
#include "types.h"
#include "Engine/Cache/cache.h"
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
#include "Engine/Cache/list.h"
#include "Engine/Cache/list.h"
#include "Common/heap_arena.h"
#include "Ui/XFiles/x_plus.h"
struct Manager;
struct CMemEntry;
extern OSMesgQueue g_resourceHeapLockQueue;
extern struct CMemEntry **g_resourceFreeNodeStack;
extern struct CMemEntry *g_resourceAllocationCandidate;
extern s32 g_Cache_RunResourceCompletionWorkerPackedAddress;
extern s32 addrLow_Cache_RunResourceCompletionWorker;
extern s32 g_resourceCompletionWorkerPriority;
extern s32 g_resourceCompletionWorkerStack;
extern struct Manager g_resourceRequestManager;
extern struct ResMgr g_resourceCacheManager;
#endif
