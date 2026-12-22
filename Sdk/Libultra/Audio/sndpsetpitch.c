#include "Common/audio_voice_allocation.h"





void alSndpSetPitch(ALSndPlayer *soundPlayer, f32 pitchBits) {
    SoundPlayerWordParameterEvent p;
    s32 acc;

    acc = ((SoundPlayerEventStateView *)soundPlayer)->eventTime;
    p.type = 4;
    acc += ((SoundPlayerEventStateView *)soundPlayer)->frameSampleCount * 0x30;
    p.value = pitchBits;
    p.eventTime = acc;
    alEvtqPostEvent(&((SoundPlayerEventStateView *)soundPlayer)->events, (s16 *)&p, 0);
}
