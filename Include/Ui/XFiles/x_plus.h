#ifndef UI_X_FILES_X_PLUS_H
#define UI_X_FILES_X_PLUS_H
#include "Common/messagesemaphore.h"
#include "Ai/ai_functions.h"
extern void XPlus_PartitionSortRange(char *base, char *max);

extern void XPlus_SplitPath(u8 *path, u8 *drive, u8 *dir, u8 *name, u8 *ext);
extern void * XPlus_FillMemory(void *destination, int fillValue, u32 byteCount);

extern char *XPlus_MoveMemory(char *dst, const char *src, s32 n);
extern f64 XPlus_ParseDecimalDouble(u8 *);
extern s32 XPlus_CompareStringsBounded(u8 *a, u8 *b, s32 count);
extern u8 *XPlus_LowercaseString(u8 *string);
extern s32 XPlus_ParseDecimalInteger(u8 *s);
extern void XPlus_InitializeSemaphore(void *messageSemaphore);
extern void XPlus_AcquireSemaphore(s32);
extern void XPlus_ReleaseSemaphore(s32 *);
void XPlus_SortArray(char *base, s32 n, s32 size, s32 (*compare)(char *a, char *b));
s32 XPlus_StringLength(const char *string);
u8 *XPlus_CopyString(u8 *destination, u8 *source);
u8 *XPlus_UppercaseString(u8 *string);
#endif
