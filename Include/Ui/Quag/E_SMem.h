#ifndef UI_QUAG_E_SMEM_H
#define UI_QUAG_E_SMEM_H
#include "Pr/ultratypes.h"
#include "types.h"

/* Arena allocator, also used as a pointer-returning API by Image_EmitMatrix. */
extern s32 ESmem_AllocateFrameHeapHigh(s32 byteCount);
extern void ESmem_FreeFrameHeaps(void);
extern void ESmem_InitializeFrameHeaps(s32 heapBytes);
extern void ESmem_PushFrameHeapMark(void);
extern void ESmem_ResetFrameHeapUsageRanges(void);
extern void ESmem_SwapFrameHeap(void);
void ESmem_ResetFrameHeap(void);
s32 ESmem_AllocateFrameHeapLow(s32 byteCount);
void ESmem_RestoreFrameHeapMark(void);

#endif
