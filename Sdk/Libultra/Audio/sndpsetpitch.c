#include "Common/audio_voice_allocation.h"





void alSndpSetPitch(ALSndPlayer *soundPlayer, f32 pitchBits) {
    SoundPlayerWordParameterEvent p;
    s32 acc;

    acc = (s32)soundPlayer->sndState;
    p.type = 4;
    acc += soundPlayer->target * 0x30;
    p.value = pitchBits;
    p.eventTime = acc;
    alEvtqPostEvent(&soundPlayer->evtq, (s16 *)&p, 0);
}
