#ifndef AUDIO_SEQUENCE_TIMING_RECORDS_H
#define AUDIO_SEQUENCE_TIMING_RECORDS_H
#include "types.h"

/**
 * Sequence field that holds the ticks per quarter note.
 * @behavior Sequence timing reads the ticks per quarter note through this layout.
 */
struct SequenceTicksPerQuarterView {
    char pad18[0x18];
    s16 ticksPerQuarter;
};
typedef struct SequenceTicksPerQuarterView SequenceTicksPerQuarterView;

#endif
