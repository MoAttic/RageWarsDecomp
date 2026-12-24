#ifndef COMMON_LOCALDECODERANGE_H
#define COMMON_LOCALDECODERANGE_H
#include "Engine/folded_constants.h"
#include "types.h"
/**
 * Playback state of one animation track.
 * @behavior The resource MUST be resident before the frame fields are sampled.
 */
struct Anim {
    s32 time; /* current frame position, float bits */
    s16 current; /* playing animation */
    s16 next; /* requested animation */
    u16 frames; /* frames in the animation */
    u8 blending; /* cycle completed flag */
    u8 active; /* nonzero while playing */
    s32 length; /* loop target frame */
    void *resource; /* resident resource handle */
};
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
typedef struct Anim Anim;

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
