#ifndef ENGINE_RESOURCE_SORT_H
#define ENGINE_RESOURCE_SORT_H
#include "types.h"
extern void PpDecom_QuickSortRecords(char *base, u32 num, u32 width, s32 (*compare)(char *, char *), void (*swap)(char *, char *));
extern void PpDecom_SelectionSortRange(u32 firstRecord, u32 lastRecord, s32 width, s32 (*compareRecords)(u32, u32), void (*swapRecords)(u32, u32));
#endif
