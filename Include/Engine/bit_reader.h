#ifndef ENGINE_BIT_READER_H
#define ENGINE_BIT_READER_H
#include "types.h"
#include "Common/world.h"
extern void AnimPool_InitializeBitReader(s32 *value, s32 word);
extern s32 AnimPool_ReadSignedBits(BitReader *reader, s32 bitCount);
extern s32 CBitReader_ReadBits(BitReader *reader, s32 bitCount);
#endif
