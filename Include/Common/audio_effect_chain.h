#ifndef COMMON_AUDIO_EFFECT_CHAIN_H
#define COMMON_AUDIO_EFFECT_CHAIN_H
#include "Common/audio_callbacks.h"
#include "types.h"
#include "Common/small_records.h"
#include "Common/resident_event_handler.h"
struct ALDelay28;
struct ALResampler_s28;
extern float g_matrixFixedToFloatScale;

struct ALDelay28;
typedef struct ALDelay28 ALDelay28;

struct CallbackStateC;



struct ALResampler_s28;
/**
 * @behavior Resampler filter of 0x28 bytes. Holds its filter, state pointer, ratio, unity pitch, delta and a first run flag.
 */
struct ALResampler_s28 {
    ALFilter_s14 filter;
    void *state;
    f32 ratio;
    s32 upitch;
    f32 delta;
    s32 first;
};

struct ALFilter_s14_2;
typedef struct ALFilter_s14_2 ALFilter_s14_2;

struct ALFilter_s14_2;
/**
 * @behavior Base audio filter node of 0x14 bytes. Holds the source filter, command handler, parameter setter, input and output pointers and the filter type.
 */
struct ALFilter_s14_2 {
    struct ALFilter_s14_2 *source;
    ALCmdHandler handler;
    void *setParam;
    s16 inp;
    s16 outp;
    s32 type;
};

struct ALResampler_s;
/**
 * @behavior Resampler filter with a control update queue. Holds its filter, state, ratio, unity pitch, delta, first run flag, control list and tail, and motion value.
 */
struct ALResampler_s {
    ALFilter_s14_2 filter;
    void *state;
    f32 ratio;
    s32 upitch;
    f32 delta;
    s32 first;
    void *ctrlList;
    void *ctrlTail;
    s32 motion;
};



struct ALResampler_s28;
typedef struct ALResampler_s28 ALResampler_s28;

struct ALDelay28;
/**
 * @behavior One delay line of the effect chain. Holds input and output offsets, feed forward and feedback coefficients, gain, modulation resampler values and the low pass pointer.
 */
struct ALDelay28 {
    u32 input;
    u32 output;
    s16 ffcoef;
    s16 fbcoef;
    s16 gain;
    f32 rsinc;
    f32 rsval;
    s32 rsdelta;
    f32 rsgain;
    void *lp;
    struct ALResampler_s28 *rs;
};


struct ALResampler_s;
typedef struct ALResampler_s ALResampler_s;

struct AudioReverbParameterStateView;
typedef struct AudioReverbParameterStateView AudioReverbParameterStateView;

struct ALFx;
typedef struct ALFx ALFx;





extern float g_audioResamplerInverseFixedPointUnit;

extern float g_matrixIdentityUnitValue;


extern float g_matrixFloatIdentityUnitValue;

extern float g_matrixFloatToFixedScale;

struct AudioReverbParameterStateView;


struct CallbackStateC;
typedef struct CallbackStateC CallbackStateC;

struct ALFx;
/**
 * @behavior Effects filter such as reverb. Holds its filter, the delay buffer base and input, the buffer length, the delay array, section count and parameter handle.
 */
struct ALFx {
    ALFilter_s14 filter;
    s16 *base;
    s16 *input;
    u32 length;
    struct ALDelay28 *delay;
    u8 section_count;
    void *paramHdl;
};

extern float g_audioResamplerMaximumRatio;

/**
 * @behavior Untyped base audio filter node. Holds the source filter, command handler, parameter setter, input and output pointers and the filter type.
 */
typedef struct ALFilter_u1 {
    struct ALFilter_u1 *source;
    ALCmdHandler handler;
    void *setParam;
    s16 inp;
    s16 outp;
    s32 type;
} ALFilter_u1;
extern char g_audioSaveAssertConditionText[];
extern const unsigned char g_audioSaveText[];
#endif
