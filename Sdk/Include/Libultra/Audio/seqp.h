#ifndef LIBULTRA_AUDIO_SEQP_H
#define LIBULTRA_AUDIO_SEQP_H
#include "types.h"
extern char __CSPVoiceHandler_Address;
extern void __CSPHandleNextSeqEvent(void *rawPlayer);
extern void __CSPPostNextSeqEvent(void *sequencePlayer);
/**
 * Resets every MIDI channel of a sequence player.
 * @behavior Each channel MUST lose its instrument and return to default mix settings.
 * @param playerObject the sequence player
 */
extern void __initChanState(void *playerObject);
extern s32 __voiceNeedsNoteKill(void *voice, s32 targetVoice, s32 releaseDeadline);
extern void __seqpStopOsc(void *seqPlayer, void *voiceState);
#endif
