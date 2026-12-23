#ifndef COMMON_STRUCT_FADE_METER_RECORD_H
#define COMMON_STRUCT_FADE_METER_RECORD_H
#include "types.h"

/**
 * @behavior Fade meter record with three cleared reset words, a caller-supplied value word stored verbatim and an initialized flag.
 */
struct FadeMeterRecord {
    s32 resetState[3]; /* +0x00..0x08: cleared at initialization */
    s32 value;         /* +0x0C: caller-supplied word */
    s32 initialized;   /* +0x10: set to one at initialization */
};
#endif
