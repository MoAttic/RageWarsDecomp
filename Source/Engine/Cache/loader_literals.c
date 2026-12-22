#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* List, DMA and mutex checks from the earlier European builds. */

const struct {
    char sourcePath[48];
    char entry[8];
    char noTail[16];
    char empty[20];
    char noHead[16];
    char target[8];
    char newEntry[12];
    char previousLink[40];
    char nextLink[40];
} g_listChecks = {
    "C:/Projects/DM/n64/Source/Engine/Cache/list.cpp",
    "pEntry",
    "!pThis->pTail",
    "pThis->Size == 0",
    "!pThis->pHead",
    "pTarget",
    "pNewEntry",
    "CList__GetLast(pThis, pNext) == pEntry",
    "CList__GetNext(pThis, pLast) == pEntry",
};

const struct {
    char sourcePath[52];
    char addressAligned[28];
    char evenLength[16];
    char destinationAligned[24];
    char entry[8];
    char entryRange[88];
    char idle[24];
    char emptyQueue[36];
    char dmaResult[12];
    char completionMessage[52];
    char freeEntry[36];
    char allocatedEntry[32];
} g_loaderChecks = {
    "C:/Projects/DM/n64/Source/Engine/Cache/loader.cpp",
    "!(((u32) pAddress) & 0x1)",
    "!(Length & 0x1)",
    "!(((u32) pDest) & 0x7)",
    "pEntry",
    "(pEntry >= &pThis->Entries[0]) && (pEntry <= &pThis->Entries[LOADER_ENTRY_COUNT - 1])",
    "osPiGetStatus() == 0",
    "MQ_IS_EMPTY(&pThis->PiReplyQueue)",
    "dmaRet == 0",
    "dummyMessage == (OSMesg) LOADER_DMA_COMPLETE_MSG",
    "!(pEntry->dwFlags & LDR_ALLOCATED)",
    "pEntry->dwFlags & LDR_ALLOCATED",
};

const struct {
    char sourcePath[52];
    char held[20];
} g_mutexChecks = {
    "C:/Projects/DM/n64/Source/Engine/Cache/mutex.cpp",
    "pThis->Count > 0",
};

/* Fragments of UNLOCKequ and POWERUP straddle the diagnostic sections. */
const char g_listUnlockFragment[8] = "NLOCKequ";
const char g_mutexPowerFragment[4] = "OWER";
#endif

#if defined(VERSION_EU)
const u8 g_listPathPrefix[4] = { 4, '.', 'e', 'o' };
const char g_listSearchEntry[16] = "pSearchEntry" "\0" "FLA";
#endif
