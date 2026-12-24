#ifndef ENGINE_CACHE_CACHE_ALLOCRESOURCEBLOCK_H
#define ENGINE_CACHE_CACHE_ALLOCRESOURCEBLOCK_H
#include "Engine/Cache/cache.h"
#include "Engine/Cache/cache.h"
#include "Cache/cache_allocresourceblock.h"
#include "Common/manager.h"
#include "Common/runtime_declarations.h"
#include "Common/sharedplayer.h"
#include "Common/resourcelockstate.h"
#include "Common/packed_callback_symbols.h"
#include "types.h"
#include <platform_sdk.h>
#include <Pr/os_internal_reg.h>
#include <Pr/os_internal_si.h>
#include "Scene/cache_allocateresourceat.h"
extern OSMesgQueue g_resourceHeapLockQueue;
struct CacheResourceNode;
extern struct CacheResourceNode *Cache_AllocatePinnedResourceBlock(s32 unusedFirst, s32 unusedSecond, s32 byteCount);
#endif
