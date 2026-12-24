#ifndef ENGINE_PPDECOM_H
#define ENGINE_PPDECOM_H
#include "types.h"
#include "Common/packedmeshmaterial.h"

extern void CResource_UnpackRequest(s32 argument, s32 request);
extern s32 Ppdecom_UnpackResource(void **handle, s32 retainUncompressed);
#endif
