#ifndef COMMON_LOCALDECODERANGE_H
#define COMMON_LOCALDECODERANGE_H
#include "Engine/folded_constants.h"
#include "types.h"
#include "Common/anim.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Common/stream.h"







extern float g_motionTrackFrameScale;

struct LocalDecodeRange;

struct LocalDecodeRange;







struct TrackBitarrayExpandCurveSamples;


struct DecodeArray;

struct BitFieldSource;

struct BitFieldSource;


struct DecodeArray;



extern void Bitarray_ExpandCurveSamples(char **stream, f32 *out, s32 frames);






struct PolytrakWordAndTripleRecord;

struct Pack;
/**
 * Header of a packed resource.
 * @behavior Offsets MUST be measured from the start of the pack.
 */
struct Pack {
    s32 count; /* number of sections */
    s32 offsets[1]; /* offset of each section */
};



struct Anim;





struct MotionPackHeader;

struct Anim;

struct Pack;
typedef struct Pack Pack;


struct MotionPackHeader;

extern float g_motionRotationDecodeLimit;

struct TrackBitarrayExpandCurveSamples;





struct PolytrakWordAndTripleRecord;


/**
 * Playback state of a game animation.
 * @behavior The animation data MUST be resident before it is advanced.
 */
typedef struct CGameAnimateState_t {
    f32 time; /* current frame position */
    s16 current,next,frames; /* playing animation, requested animation and frame count */
    u8 active,blending; /* active and blend flags */
    u32 loopTo; /* loop target frame; 0xFFFF does not loop */
    void *resource; /* resident animation data */
} CGameAnimateState_t;
extern f32 Graphu64_InterpolateWrappedValue(f32,f32,f32);
extern s32 Gastate_GetAnimationEventCount(void *);
#endif
