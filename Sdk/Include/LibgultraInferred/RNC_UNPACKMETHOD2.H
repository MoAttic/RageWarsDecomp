#ifndef LIBGULTRA_INFERRED_RNC_UNPACKMETHOD2_H
#define LIBGULTRA_INFERRED_RNC_UNPACKMETHOD2_H
#include "Common/packedmeshmaterial.h"
struct RncCompressedResourceHeaderView;
s32 Rnc_UnpackMethod2(struct RncCompressedResourceHeaderView *packedHeader, void *output, s32 packedByteCount, s32 decodedByteCount);
#endif
