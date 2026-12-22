#include "Common/audio_voice_allocation.h"





void alSndpSetPan(ALSndPlayer *soundPlayer, ALPan pan) {
    SoundPlayerByteParameterEvent p;
    s32 acc;

    acc = ((SoundPlayerEventStateView *)soundPlayer)->eventTime;
    p.type = 2;
    p.value = pan;
    acc += ((SoundPlayerEventStateView *)soundPlayer)->frameSampleCount * 0x30;
    p.eventTime = acc;
    alEvtqPostEvent(&((SoundPlayerEventStateView *)soundPlayer)->events, (s16 *)&p, 0);
}
