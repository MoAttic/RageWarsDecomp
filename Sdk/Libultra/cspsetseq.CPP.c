#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Common/audio_initialize.h"

/* cspsetseq.CPP */
/**
 * Posts an event that attaches a compact sequence to the player.
 * @behavior Queues AL_SEQP_SEQ_EVT with no delay.
 * @param player the compact sequence player
 * @param sequence the sequence to play
 */
void alCSPSetSeq(ALCSPlayer *player, ALCSeq *sequence) {
    ALEvent setSeqEvent;

    setSeqEvent.msg.spseq.seq = sequence;
    setSeqEvent.type = AL_SEQP_SEQ_EVT;
    alEvtqPostEvent(&player->evtq, &setSeqEvent, 0);
}

/**
 * Posts an event that changes the player volume.
 * @behavior Queues AL_SEQP_VOL_EVT with no delay.
 * @param player the compact sequence player
 * @param volume the new sequence volume
 */
void alCSPSetVol(ALCSPlayer *player, s16 volume) {
    ALEvent volumeEvent;

    volumeEvent.msg.spvol.vol = volume;
    volumeEvent.type = AL_SEQP_VOL_EVT;
    alEvtqPostEvent(&player->evtq, &volumeEvent, 0);
}

/**
 * Posts an event that stops the player.
 * @behavior Queues AL_SEQP_STOPPING_EVT with no delay.
 * @param player the compact sequence player
 */
void alCSPStop(ALCSPlayer *player) {
    ALEvent stopEvent;

    stopEvent.type = AL_SEQP_STOPPING_EVT;
    alEvtqPostEvent(&player->evtq, &stopEvent, 0);
}
