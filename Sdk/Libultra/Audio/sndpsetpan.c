#include "Common/audio_voice_allocation.h"





void alSndpSetPan(ALSndPlayer *soundPlayer, ALPan pan) {
    SoundPlayerByteParameterEvent p;
    s32 acc;

    acc = (s32)soundPlayer->sndState;
    p.type = 2;
    p.value = pan;
    acc += soundPlayer->target * 0x30;
    p.eventTime = acc;
    alEvtqPostEvent(&soundPlayer->evtq, (s16 *)&p, 0);
}
