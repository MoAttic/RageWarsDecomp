#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Cache diagnostics retained in the earlier European builds. Some paths begin with the end of a preceding symbol. */

const struct {
    char sourcePath[60];
    char self[8];
    char lockCount[20];
    char allocated[32];
    char lockState[56];
    char noDisplayList[36];
    char hasDisplayList[36];
    char entry[8];
    char entryAllocated[32];
    char persistent[40];
    char listAvailable[28];
    char listValid[24];
    char listIndex[16];
    char mutexHeld[36];
    char userFlags[36];
    char data[16];
    char entryRange[88];
    char entryFree[36];
    char entryAge[60];
    char inPositionList[40];
    char newAddress[12];
    char moveDown[32];
    char matchingFlags[36];
    char addressAligned[28];
    char lengthAligned[16];
    char decompressPending[48];
    char detached[40];
    char callback[16];
    char cacheLink[52];
    char referenceLink[64];
    char destination[12];
    char header[8];
    char cacheEntryRange[100];
    char pending[40];
    char memoryEntry[24];
    char listRange[32];
    char differentList[40];
    char idle[44];
    char unlocked[48];
    char slotFree[36];
    char slotAllocated[32];
    char linkedSlotIdle[56];
    char moveableFlags[128];
    char dumpPath[16];
    char fixed[16];
    char locked[16];
    char listLocked[16];
    char normal[16];
    char locationFormat[32];
    char sizeFormat[16];
    char size[12];
    char allocation[8];
    char memoryData[20];
    char memory[4];
} g_cacheChecks = {
    "PLAYER_IC:/Projects/DM/n64/Source/Engine/Cache/cache.cpp",
    "pThis",
    "pThis->nLocks >= 0",
    "pThis->dwFlags & MEM_ALLOCATED",
    "(pThis->nLocks == 0) ^ (pThis->dwFlags & MEM_LOCKED)",
    "g_Cache.CurrentDisplayList == -1",
    "g_Cache.CurrentDisplayList != -1",
    "pEntry",
    "pEntry->dwFlags & MEM_ALLOCATED",
    "pEntry->dwFlags & MEM_PERSISTANT_MASK",
    "!g_Cache.DListBlocking[dl]",
    "g_Cache.DListValid[dl]",
    "nDList != -1",
    "CMutex__IsMutexed(&g_Cache.Mutex)",
    "!(dwFlags & ~MEM_USER_FLAG_MASK)",
    "pEntry->pData",
    "(pEntry >= &g_Cache.MemEntries[0]) && (pEntry <= &g_Cache.MemEntries[EntryCount - 1])",
    "!(pEntry->dwFlags & MEM_ALLOCATED)",
    "(g_Cache.AgeCount - pEntry->Age) > MEM_AGE_DISCARD_FRAMES",
    "pPosEntry->dwFlags & MEM_IN_MEMPOS_LIST",
    "pNewAddress",
    "pNewAddress <= pPosEntry->pData",
    "pSearchEntry->dwMemFlags == dwFlags",
    "!(((u32)pAddress) & 0x1)",
    "!(Length & 0x1)",
    "pCacheEntry->dwFlags & CE_PENDING_DECOMPRESS",
    "!pCacheEntry->pMemEntry->pCacheEntry",
    "ProcessCallback",
    "pCacheEntry->pMemEntry->pCacheEntry != pCacheEntry",
    "pCacheEntry->pReferencedMemEntry->pCacheEntry != pCacheEntry",
    "ppisDest",
    "header",
    "(pCacheEntry >= &g_Cache.CacheEntries[0]) && (pCacheEntry <= &g_Cache.CacheEntries[EntryCount - 1])",
    "pCacheEntry->dwFlags & CE_PENDING_MASK",
    "pCacheEntry->pMemEntry",
    "(nDList == 0) || (nDList == 1)",
    "nDList != g_Cache.CurrentDisplayList",
    "!(pCacheEntry->dwFlags & CE_PENDING_MASK)",
    "!(pCacheEntry->pMemEntry->dwFlags & MEM_LOCKED)",
    "!(pEntry->dwFlags & CE_ALLOCATED)",
    "pEntry->dwFlags & CE_ALLOCATED",
    "!(pMemEntry->pCacheEntry->dwFlags & CE_PENDING_MASK)",
    "((pCacheEntry->pMemEntry->dwFlags & MEM_USER_FLAG_MASK) & ~MEM_USER_PRI_FLAG_MASK) == (MEM_MOVEABLE | MEM_PERSISTANT | MEM_TOP)",
    "c:\\cacheinfo",
    "FIXED:       ",
    "LOCKED:      ",
    "DLIST LOCKED:",
    "NORMAL:      ",
    "FILE %s, LINE %d, SIZE %d \r\n",
    "%s, size %d \r\n",
    "size >= 0",
    "alloc",
    "pMemEntry->pData",
    "mem",
};

const struct {
    char sourcePath[64];
    char self[8];
    char entry[8];
    char replyQueue[12];
    char callback[28];
} g_decompressorChecks = {
    "0_POWERUPequC:/Projects/DM/n64/Source/Engine/Cache/decmprsr.cpp",
    "pThis",
    "pEntry",
    "pReplyQueue",
    "pEntry->DecompressCallback",
};

const struct {
    char sourcePath[52];
    char alignment[20];
    char minLength[32];
    char addressAligned[44];
    char address[12];
    char previousUsed[20];
    char notUsedHead[28];
    char previousFreeLink[64];
    char nextFreeLink[64];
    char previousUsedLink[64];
    char nextUsedLink[64];
    char headerSize[36];
    char previousUsedNotFree[24];
} g_heapChecks = {
    "ECT_C:/Projects/DM/n64/Source/Engine/Cache/heap.cpp",
    "HEAP_ALIGNMENT >= 4",
    "Length >= sizeof(CHeapBlock)",
    "!(((u32) pAddress) & (HEAP_ALIGNMENT - 1))",
    "pAddress",
    "pBlock->pUsedLast",
    "pBlock != pThis->pUsedHead",
    "!pBlock->pFreeLast || (pBlock->pFreeLast->pFreeNext == pBlock)",
    "!pBlock->pFreeNext || (pBlock->pFreeNext->pFreeLast == pBlock)",
    "!pBlock->pUsedLast || (pBlock->pUsedLast->pUsedNext == pBlock)",
    "!pBlock->pUsedNext || (pBlock->pUsedNext->pUsedLast == pBlock)",
    "pBlock->Used >= HEAP_HEADER_SIZE",
    "!pUsedLast->pFreeLast",
};
#endif

#if defined(VERSION_EU)
const char g_decompressorMemoryEntry[12] = "pMemEntry" "\0" "G6";
const char g_decompressorReplyQueue[32] = "pEntry->pDecompressReplyQueue" "\0" "BJ";
#elif defined(VERSION_EU_X)
/* Only the middle word of pMemEntry lies in this section. */
const char g_decompressorEntryFragment[4] = "Entr";
#endif
