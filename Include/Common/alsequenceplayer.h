#ifndef COMMON_ALSEQUENCEPLAYER_H
#define COMMON_ALSEQUENCEPLAYER_H
#include "Common/packed_callback_symbols.h"
#include "Common/packed_callback_symbols.h"
#ifndef COMMON_SEQUENCE_PLAYER_EVENT_HELPERS_H
#define COMMON_SEQUENCE_PLAYER_EVENT_HELPERS_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Ui/Tsmos/Screens/pakinterfacescreen.h"
#include "Common/albank_s.h"
#include "Common/sequence_timing.h"


/* alSeqNextEvent */
extern void Seqplayer_HandleSequenceMidiEvent(ALSeqPlayer *, ALEvent *);           /* __handleMIDIMsg */
#include "Libultra/Audio/seqp_events.h"
/* alSeqGetTicks */
/* alSeqSetLoc */
/* alEvtqPostEvent */
                /* __assert */

/**
 * Posts the next sequence reference event of a sequence player: reads the next delta, wraps the sequence back to the loop start when the loop end is reached, and queues the event delayed by delta ticks scaled by microseconds per tick.
 * @param seqp Sequence player to advance.
 */
static inline void postNextSeqEvent(ALSeqPlayer *seqp)
{
    ALEvent evt;
    s32 deltaTicks;
    struct ALSeq_s *seq = seqp->target;

    if ((seqp->state != 1) || (seq == 0))
        return;

    if (!__alSeqNextDelta(seq, &deltaTicks))
        return;

    if (seqp->loopCount) {
        if (alSeqGetTicks(seq) + deltaTicks >= seqp->loopEnd->curTicks) {
            alSeqSetLoc(seq, seqp->loopStart);
            if (seqp->loopCount != -1)
                seqp->loopCount--;
        }
    }

    evt.type = 0;   /* AL_SEQ_REF_EVT */
    alEvtqPostEvent(&seqp->evtq, &evt, deltaTicks * seqp->uspt);
}


#endif
#endif
