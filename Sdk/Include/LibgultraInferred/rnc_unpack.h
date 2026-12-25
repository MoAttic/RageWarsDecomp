#ifndef LIBGULTRA_INFERRED_RNC_UNPACK_H
#define LIBGULTRA_INFERRED_RNC_UNPACK_H
#include "Common/packedmeshmaterial.h"
struct RncHeader;
#include "types.h"
/* RNC method 1 unpacker; src is the packed data after the 18-byte header. */
void Rnc_UnpackMethod1(const void *src, void *dst, s32 packedSize, s32 unpackedSize);
s32 Rnc_UnpackMethod2(struct RncHeader *packedHeader, void *output, s32 packedByteCount, s32 decodedByteCount);
#endif
