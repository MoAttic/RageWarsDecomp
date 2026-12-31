#ifndef FRONTEND_RESULTS_LAYOUTS_H
#define FRONTEND_RESULTS_LAYOUTS_H
#include "types.h"

/**
 * The leading fields of a trial's level data preset, up to the character the preview shows.
 * @behavior Lets the results screen read which character a trial uses.
 */
typedef struct PreviewRecord {
    char unread0[2];       /* @unread +0x0 */
    /** Level the trial plays on. @behavior MUST select the level of the trial. */
    u16 levelId; /* +0x2 */
    /** Character the trial uses. @behavior The preview MUST show this character. */
    u8 character; /* +0x4 */
} PreviewRecord;
#endif
