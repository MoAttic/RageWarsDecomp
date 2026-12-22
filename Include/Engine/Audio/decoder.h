#ifndef ENGINE_AUDIO_DECODER_H
#define ENGINE_AUDIO_DECODER_H
#include "types.h"
#include "Common/audio_loaddecodedsamples.h"
#include "Engine/Audio/audio.h"
#include "Pr/abi.h"
extern Acmd *Audio_LoadDecodedSamples(ALLoadFilter48_2 *filter, s16 *outp, s32 byteCount, s32 sampleOffset, Acmd *p);
extern u16 Audio_ReadPackedSamples(u16 *out, u16 width, u16 count, s16 signExtend, DecodeState *stream);
extern s32 Audio_DecodeHuffmanSamples(DecodeBlock *blocks, u16 *samples, s16 sampleCount, s16 *blocksDone, DecodeState *stream);
extern s16 Audio_DecodeFrame(DecodeState *stream);
extern void Audio_InitTransformTables(void);
extern FftTables *Audio_InitFftTables(s32 n);
extern s32 Audio_DequantizeTransformCoefficients(f32 *out, s16 *in);
extern void Audio_ComplexFft(f32 *data, s32 count, s32 sign, f32 *cosines, f32 *sines, s32 *reverse);
extern void Audio_DecodeTransformBlock(s16 *out, s16 *input);
extern u32 Audio_DecodeFrameOk(void *stream);
extern void Audio_InitBitReverseOrder(s32 *permutation, s32 elementCount);
extern void Audio_ReorderTransformSamples(float *output, float *input);
extern void Audio_RotateComplexSamples(float *samples, float *rotationReal, float *rotationImaginary);
extern void Audio_TransformFft(f32 *data, FftTables *tables, s32 sign);
extern s16 Audio_QuantizeSampleS16(f32 sample);
extern u32 Audio_InitDecodeStream(s32 *source, u32 divisor, s32 *first);
extern void *Audio_NextDecodedSampleBlock(void);
extern unsigned int Audio_GetDecodeFramesRemaining(void);
extern void Audio_ClearDecodeFramesRemaining(void);
#if defined(VERSION_DE)
extern u8 g_alternateGraphicsMicrocodeText[4496];
extern u8 g_audioMicrocodeText[3616];
extern u8 g_graphicsMicrocodeData[1056];
extern u8 g_alternateGraphicsMicrocodeData[1008];
extern u8 g_audioMicrocodeData[704];
#endif
#if defined(VERSION_US_REV1)
extern u16 g_audioTransformBandEnds[16];
extern float g_audioTransformBandSteps[64];
#endif
#endif
