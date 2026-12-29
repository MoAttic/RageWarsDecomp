#ifndef COMMON_AUDIO_LOADDECODEDSAMPLES_H
#define COMMON_AUDIO_LOADDECODEDSAMPLES_H
#include <Pr/abi.h>
#include "Common/audio_callbacks.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
struct DecodeBlock;
struct DecodeNode;
struct DecodePhrase;
struct DecodeState;
struct DecodeTable;
struct ALLoadFilter48_2;
extern float g_audioTransformSums[];


extern float g_audioSampleMaximum;




struct ALLoadFilter48_2;
typedef struct ALLoadFilter48_2 ALLoadFilter48_2;



extern float g_audioTransformCoefficientStep;

extern float g_audioTransformCosines[];


extern float g_audioTransformSines[];










struct CacheResourceNode;



struct ALLoadFilter48_2;
/**
 * @behavior Sample loading filter of 0x48 bytes. Holds its filter, state, loop, wave table, DMA callback and state, and sample position counters.
 */
struct ALLoadFilter48_2 {
    ALFilter_s14 filter;
    void *state;
    void *lstate;
    ALRawLoop loop;
    struct ALWaveTable_s *table;
    s32 bookSize;
    ALDMAproc dma;
    void *dmaState;
    s32 sample;
    s32 lastsam;
    s32 first;
    s32 memin;
};

extern float g_audioTransformDifferences[];

extern float g_audioSampleNegativeRoundingBias;

extern float g_audioSampleMinimum;

extern float g_audioTransformPrimaryScale;


extern float g_audioTransformOutputGain;

extern float g_audioTransformTertiaryScale;

extern float g_audioSamplePositiveRoundingBias;


/**
 * @behavior Frame of transformed audio data. Holds sixteen band scales and 256 transform coefficients.
 */
typedef struct TransformAudioFrame {
    s16 bandScales[16];
    u8 padBeforeCoefficients[0xA0 - 0x20]; /* @unread */
    s16 coefficients[256];
} TransformAudioFrame;

/**
 * @behavior State of the sample decoder. Holds the source and cursor pointers, counters and a packed transport frame that is also read as a transform frame.
 */
typedef struct DecodeState {
    s32 first;
    s32 third;
    void *source;
    s32 second;
    s32 count;
    void *cursor;
    u16 frame[336]; /* Packed decoder transport, also consumed as TransformAudioFrame. */
} DecodeState;
extern struct DecodeState g_audioSampleDecodeState;
extern u16 gPackedBitsLeft;
extern u16 gPackedBitMasks[17];
extern u16 gPackedSignBits[18];
extern u16 gPackedWord;
extern unsigned short g_audioDecodeBitBuffer;
extern unsigned short g_audioDecodeBitsLeft;
extern s16 g_audioDecodeFrameHeaderRead;
extern s16 g_audioTransformTablesInitialized;

/**
 * @behavior Dictionary tree node shared by the block and phrase streams. Holds two 16 bit child values.
 */
typedef struct DecodeNode {
    u16 first;
    u16 second;
} DecodeNode;

/**
 * @behavior Decoded dictionary sample. Holds a tag and a value as 16 bit fields.
 */
typedef struct DecodeSample {
    u16 tag;
    u16 value;
} DecodeSample;

/**
 * @behavior Dictionary phrase of the decoder. Holds up to 64 decoded samples and their count at offset 0x1A0.
 */
typedef struct DecodePhrase {
    u8 pad0[0xA0];
    DecodeSample samples[64];
    s32 count;                     /* 0x1A0 */
    u8 pad1A4[0x14];
} DecodePhrase;

/**
 * @behavior Decode table for one block kind. Holds symbol range, escape and zero run settings, the code width, the phrase array and the tree pointer.
 */
typedef struct DecodeTable {
    s32 minimum;
    s32 maximum;
    s32 escape;
    u16 widthPadding;
    u16 width;
    s32 zeroRunSymbol;
    s32 symbolCount;
    s32 zeroRunLength;
    struct DecodePhrase *phrases;          /* 0x1C */
    struct DecodeNode *tree;               /* 0x20 */
} DecodeTable;
/* The four decode tables the decode block records point at. */
extern struct DecodeTable g_audioDecodeTables[4];

/**
 * @behavior Record describing one block of the decoder. Holds the kind, start, length, offset and the decode table pointer.
 */
typedef struct DecodeBlock {
    s32 kind;
    s32 start;
    s32 length;
    s32 offset;
    struct DecodeTable *table;
} DecodeBlock;
extern struct DecodeBlock g_audioDecodeBlock[]; /* Audio_DecodeFrame block list, ends at kind 0 */
extern u16 g_audioDecodeScaleTable[16];        /* Audio_DecodeFrame per-coefficient history */
#include "Engine/Audio/decoder.h"
#endif
