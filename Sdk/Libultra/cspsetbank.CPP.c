#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Common/audio_initialize.h"

/* cspsetbank.CPP */
/**
 * Posts an event that replaces the instrument bank of the player.
 * @behavior Queues AL_SEQP_BANK_EVT with no delay.
 * @param player the compact sequence player
 * @param bank the instrument bank to use
 */
void alCSPSetBank(ALCSPlayer *player, ALBank *bank) {
    ALEvent bankEvent;

    bankEvent.msg.spbank.bank = bank;
    bankEvent.type = AL_SEQP_BANK_EVT;
    alEvtqPostEvent(&player->evtq, &bankEvent, 0);
}

/**
 * Posts a MIDI controller event that sets the effect send of a channel.
 * @behavior Queues a control change for controller 0x5B with no delay.
 * @param player the compact sequence player
 * @param channel MIDI channel, 0 to 15
 * @param effectMix effect send amount
 */
void alCSPSetChlFXMix(ALCSPlayer *player, u8 channel, u8 effectMix) {
    ALEvent controlEvent;

    controlEvent.type = AL_SEQP_MIDI_EVT;
    controlEvent.msg.midi.status = (s8)(channel | 0xB0);
    controlEvent.msg.midi.byte2 = effectMix;
    controlEvent.msg.midi.ticks = 0;
    controlEvent.msg.midi.byte1 = 0x5B;
    alEvtqPostEvent(&player->evtq, &controlEvent, 0);
}
